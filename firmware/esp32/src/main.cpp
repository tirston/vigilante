// Vigilante — firmware do ESP32
// Fase 1: o carrinho obedece ao celular.
//
// O ESP32 cria um Wi-Fi, serve uma página de controle e aciona os dois motores
// (tração e direção) por duas pontes H DRV8833. Regra de ouro: sem comando novo
// por FAILSAFE_MS, tudo para.
//
// Os mesmos comandos também entram pela serial (115200 baud), uma linha cada:
//   M <tracao> <direcao>   tracao: -100..100 (%)   direcao: -1 esq, 0 centro, 1 dir
//   P                      para tudo
//   T                      teste de bancada (RODAS NO AR!)
//   ?                      mostra o estado
// É esse protocolo que a Radxa vai usar na Fase 3 (ver docs/arquitetura.md).

#include <Arduino.h>
#include <WebServer.h>
#include <WiFi.h>

#include "config.h"
#include "pagina.h"
#include "pinos.h"

static WebServer servidor(80);

// O que foi pedido (pelo celular ou pela serial)
static int alvoTracao = 0;   // -100..100 (%)
static int alvoDirecao = 0;  // -1 esquerda, 0 centro, 1 direita
static uint32_t ultimoComandoMs = 0;
static bool parado = true;   // true = ninguém mandando (failsafe)

// O que está de fato aplicado nos motores
static int tracaoAplicada = 0;  // segue alvoTracao com rampa
static uint32_t ultimaRampaMs = 0;
static uint32_t direcaoDesdeMs = 0;
static int dutyTracaoEscrito = 0;
static int dutyDirecaoEscrito = 0;

// ---------------------------------------------------------------- motores

// duty: -255..255. Positivo gira para um lado, negativo para o outro, 0 solta o motor.
static void escreverPonte(uint8_t pinoA, uint8_t pinoB, int duty) {
  duty = constrain(duty, -255, 255);
  analogWrite(pinoA, duty > 0 ? duty : 0);
  analogWrite(pinoB, duty < 0 ? -duty : 0);
}

static int dutyDaTracao(int porcento) {
  if (porcento == 0) return 0;
  int duty = map(abs(porcento), 1, 100, PWM_MINIMO, 255);
  if (INVERTER_TRACAO) duty = -duty;
  return porcento > 0 ? duty : -duty;
}

static int dutyDaDirecao(int direcao, int forca) {
  int duty = direcao * forca;
  return INVERTER_DIRECAO ? -duty : duty;
}

static void atualizarTracao() {
  uint32_t agora = millis();
  if (alvoTracao == 0) {
    tracaoAplicada = 0;  // parar é sempre imediato
  } else if (agora - ultimaRampaMs >= RAMPA_INTERVALO_MS) {
    ultimaRampaMs = agora;
    if (tracaoAplicada < alvoTracao) tracaoAplicada = min(tracaoAplicada + RAMPA_PASSO, alvoTracao);
    if (tracaoAplicada > alvoTracao) tracaoAplicada = max(tracaoAplicada - RAMPA_PASSO, alvoTracao);
  }
  int duty = dutyDaTracao(tracaoAplicada);
  if (duty != dutyTracaoEscrito) {
    escreverPonte(PINO_TRACAO_A, PINO_TRACAO_B, duty);
    dutyTracaoEscrito = duty;
  }
}

static void atualizarDirecao() {
  // Força total só no começo (chegar no batente); depois segura com menos força.
  bool noPulso = millis() - direcaoDesdeMs < DIRECAO_PULSO_MS;
  int duty = dutyDaDirecao(alvoDirecao, noPulso ? 255 : DIRECAO_FORCA_SEGURAR);
  if (duty != dutyDirecaoEscrito) {
    escreverPonte(PINO_DIRECAO_A, PINO_DIRECAO_B, duty);
    dutyDirecaoEscrito = duty;
  }
}

// --------------------------------------------------------------- comandos

static void aplicarComando(int tracao, int direcao) {
  tracao = constrain(tracao, -100, 100);
  direcao = constrain(direcao, -1, 1);
  if (direcao != alvoDirecao) direcaoDesdeMs = millis();
  alvoTracao = tracao;
  alvoDirecao = direcao;
  ultimoComandoMs = millis();
  parado = false;
}

static void pararTudo() {
  alvoTracao = 0;
  alvoDirecao = 0;
  parado = true;
}

static void imprimirEstado() {
  Serial.printf("S tracao=%d direcao=%d parado=%d celulares=%d\n", alvoTracao, alvoDirecao,
                parado ? 1 : 0, WiFi.softAPgetStationNum());
}

static void passoDoTeste(const char *nome, int tracao, int direcao) {
  Serial.printf("TESTE %s\n", nome);
  escreverPonte(PINO_TRACAO_A, PINO_TRACAO_B, dutyDaTracao(tracao));
  escreverPonte(PINO_DIRECAO_A, PINO_DIRECAO_B, dutyDaDirecao(direcao, 255));
  delay(800);
  escreverPonte(PINO_TRACAO_A, PINO_TRACAO_B, 0);
  escreverPonte(PINO_DIRECAO_A, PINO_DIRECAO_B, 0);
  delay(500);
}

// Mexe um motor de cada vez para conferir a fiação. Faça com as rodas no ar.
static void testeDeBancada() {
  pararTudo();
  Serial.println("TESTE inicio (rodas no ar!)");
  passoDoTeste("frente", 50, 0);
  passoDoTeste("re", -50, 0);
  passoDoTeste("esquerda", 0, -1);
  passoDoTeste("direita", 0, 1);
  tracaoAplicada = 0;
  dutyTracaoEscrito = 0;
  dutyDirecaoEscrito = 0;
  Serial.println("TESTE fim");
}

static void tratarLinha(const char *linha) {
  int tracao = 0, direcao = 0;
  switch (toupper(linha[0])) {
    case 'M':
      if (sscanf(linha + 1, "%d %d", &tracao, &direcao) == 2) {
        aplicarComando(tracao, direcao);
        Serial.println("OK");
      } else {
        Serial.println("ERRO use: M <tracao -100..100> <direcao -1|0|1>");
      }
      break;
    case 'P':
      pararTudo();
      Serial.println("OK");
      break;
    case 'T':
      testeDeBancada();
      break;
    case '?':
      imprimirEstado();
      break;
    default:
      Serial.println("ERRO comandos: M, P, T, ?");
  }
}

static void lerSerial() {
  static char linha[32];
  static uint8_t tamanho = 0;
  while (Serial.available()) {
    char c = Serial.read();
    if (c == '\n' || c == '\r') {
      linha[tamanho] = '\0';
      if (tamanho > 0) tratarLinha(linha);
      tamanho = 0;
    } else if (tamanho < sizeof(linha) - 1) {
      linha[tamanho++] = c;
    }
  }
}

// ------------------------------------------------------------------- web

static void rotaPagina() { servidor.send_P(200, "text/html", PAGINA_HTML); }

static void rotaComando() {
  aplicarComando(servidor.arg("t").toInt(), servidor.arg("d").toInt());
  servidor.send(200, "text/plain", "ok");
}

static void rotaEstado() {
  char json[96];
  snprintf(json, sizeof(json), "{\"tracao\":%d,\"direcao\":%d,\"parado\":%s,\"ligado_s\":%lu}",
           alvoTracao, alvoDirecao, parado ? "true" : "false", (unsigned long)(millis() / 1000));
  servidor.send(200, "application/json", json);
}

// ------------------------------------------------------------ setup / loop

void setup() {
  Serial.begin(115200);
  pinMode(PINO_LED, OUTPUT);

  // Motores desligados antes de qualquer outra coisa.
  escreverPonte(PINO_TRACAO_A, PINO_TRACAO_B, 0);
  escreverPonte(PINO_DIRECAO_A, PINO_DIRECAO_B, 0);

  WiFi.mode(WIFI_AP);
  WiFi.softAP(WIFI_NOME, WIFI_SENHA);

  servidor.on("/", rotaPagina);
  servidor.on("/cmd", rotaComando);
  servidor.on("/status", rotaEstado);
  servidor.begin();

  Serial.printf("\nVigilante pronto. Wi-Fi \"%s\" -> http://%s\n", WIFI_NOME,
                WiFi.softAPIP().toString().c_str());
}

void loop() {
  servidor.handleClient();
  lerSerial();

  // Failsafe: quem manda (celular ou Radxa) sumiu -> para.
  if (!parado && millis() - ultimoComandoMs > FAILSAFE_MS) pararTudo();

  atualizarTracao();
  atualizarDirecao();

  // LED: aceso = recebendo comandos; piscando devagar = esperando.
  digitalWrite(PINO_LED, parado ? (millis() / 500) % 2 : HIGH);
}
