// Vigilante — simulação da lógica do firmware no computador (sem ESP32, sem carrinho).
// Compila o mesmo src/main.cpp contra um Arduino de mentira (pasta stubs/) com relógio
// controlado, manda comandos e confere o que sairia nos pinos dos motores.
// Rodar:  ./rodar.sh
#include "Arduino.h"
uint32_t sim_millis = 0xFFFFF000u;  // comeca perto do estouro do millis() de proposito
std::map<int, int> sim_pwm, sim_dig;
SimSerial Serial;
#include "WiFi.h"
SimWiFi WiFi;
static int falhas = 0, checagens = 0;
static bool invariante_ok = true;
void sim_tick() {
  sim_millis++;
  // Invariante: nunca os dois lados da mesma ponte ligados juntos; duty sempre 0..255
  if (sim_pwm[25] > 0 && sim_pwm[26] > 0) invariante_ok = false;
  if (sim_pwm[32] > 0 && sim_pwm[33] > 0) invariante_ok = false;
  for (int p : {25, 26, 32, 33}) if (sim_pwm[p] < 0 || sim_pwm[p] > 255) invariante_ok = false;
}
#include "main.cpp"
#define CHECA(cond, msg) do { checagens++; if (!(cond)) { falhas++; printf("FALHOU: %s  [T=%d/%d D=%d/%d]\n", msg, sim_pwm[25], sim_pwm[26], sim_pwm[32], sim_pwm[33]); } else printf("ok: %s\n", msg); } while (0)
static void roda(uint32_t ms) { for (uint32_t i = 0; i < ms; i++) { loop(); sim_tick(); } }
static bool tudoZero() { return !sim_pwm[25] && !sim_pwm[26] && !sim_pwm[32] && !sim_pwm[33]; }

int main() {
  setup();
  roda(50);
  CHECA(tudoZero(), "liga com motores desligados");
  CHECA(Serial.out.find("Vigilante pronto") != std::string::npos, "mensagem de pronto na serial");

  // Rampa e forca total
  Serial.feed("M 100 0\n"); roda(5);
  CHECA(sim_pwm[25] > 0 && sim_pwm[25] < 255 && sim_pwm[26] == 0, "arrancada comeca com rampa (nao vai direto a 255)");
  roda(150);
  CHECA(sim_pwm[25] == 255 && sim_pwm[26] == 0, "chega a 100% para frente");

  // Failsafe
  roda(260);
  CHECA(tudoZero() && parado, "failsafe: para sozinho ~0,4 s depois do ultimo comando");

  // Comando repetido mantem andando
  bool sempre = true;
  for (int i = 0; i < 14; i++) { Serial.feed("M 60 0\n"); roda(150); if (i > 1 && sim_pwm[25] == 0) sempre = false; }
  CHECA(sempre && !parado, "comando repetido a cada 150 ms mantem o carrinho andando por 2 s");
  Serial.feed("P\n"); roda(2);
  CHECA(tudoZero() && parado, "P para na hora");

  // Re
  Serial.feed("M -50 0\n"); roda(100);
  CHECA(sim_pwm[26] > 0 && sim_pwm[25] == 0, "re aciona o outro lado da ponte");
  int dutyRe = sim_pwm[26];
  CHECA(dutyRe >= PWM_MINIMO && dutyRe < 255, "50% fica entre PWM_MINIMO e 255");
  roda(500);
  CHECA(tudoZero(), "failsafe tambem vale na re");

  // Inversao direta frente -> re passa pela rampa, sem os dois lados ligados
  Serial.feed("M 100 0\n"); roda(150); Serial.feed("M -100 0\n"); roda(250);
  CHECA(sim_pwm[26] == 255 && sim_pwm[25] == 0, "inverte de frente para re");
  roda(500);

  // Direcao: pulso forte e depois segura
  Serial.feed("M 0 1\n"); roda(20);
  CHECA(sim_pwm[32] == 255 && sim_pwm[33] == 0, "direita: tranco inicial com forca total");
  Serial.feed("M 0 1\n"); roda(200);
  CHECA(sim_pwm[32] == DIRECAO_FORCA_SEGURAR, "direita: depois segura com forca reduzida");
  Serial.feed("M 0 -1\n"); roda(20);
  CHECA(sim_pwm[33] == 255 && sim_pwm[32] == 0, "esquerda aciona o outro lado");
  roda(500);
  CHECA(tudoZero(), "failsafe solta a direcao");

  // Limites e lixo
  Serial.feed("M 500 9\n"); roda(200);
  CHECA(sim_pwm[25] == 255 && sim_pwm[32] > 0 && alvoTracao == 100 && alvoDirecao == 1, "valores fora da faixa sao limitados");
  roda(500);
  Serial.out.clear();
  Serial.feed("X\nM abc\n\r\n"); roda(10);
  CHECA(tudoZero() && Serial.out.find("ERRO") != std::string::npos, "comando invalido responde ERRO e nao mexe motor");
  Serial.feed("M 40 0 lixo comprido demais para caber no buffer de linha do firmware\n"); roda(10);
  roda(500);
  CHECA(tudoZero(), "linha comprida demais nao trava nem deixa motor ligado");

  // Web
  servidor.req("/cmd", {{"t", "60"}, {"d", "-1"}}); roda(100);
  CHECA(sim_pwm[25] > 0 && sim_pwm[33] > 0 && servidor.resposta == "ok", "/cmd pela web aciona tracao e direcao");
  servidor.req("/status", {});
  CHECA(servidor.resposta.find("\"tracao\":60") != std::string::npos && servidor.resposta.find("\"parado\":false") != std::string::npos, "/status devolve JSON coerente");
  roda(500);
  CHECA(tudoZero(), "failsafe vale para a web");
  servidor.req("/cmd", {}); roda(5);
  CHECA(tudoZero(), "/cmd sem parametros = parado");
  servidor.req("/", {});
  CHECA(servidor.resposta.find("<title>Vigilante</title>") != std::string::npos, "/ devolve a pagina");

  // Teste de bancada
  Serial.out.clear();
  Serial.feed("T\n"); roda(5);
  CHECA(Serial.out.find("TESTE fim") != std::string::npos && tudoZero(), "T roda a sequencia e termina com tudo desligado");
  Serial.feed("M 30 0\n"); roda(100);
  CHECA(sim_pwm[25] > 0, "volta a obedecer depois do teste");
  roda(500);

  // Status
  Serial.out.clear(); Serial.feed("?\n"); roda(3);
  CHECA(Serial.out.find("S tracao=0 direcao=0 parado=1") != std::string::npos, "? mostra o estado");

  CHECA(invariante_ok, "invariante: nunca os dois lados da mesma ponte ligados; duty sempre 0..255");
  CHECA(sim_millis < 0xFFFFF000u, "simulacao atravessou o estouro do millis()");
  printf("\n%d checagens, %d falhas\n", checagens, falhas);
  return falhas ? 1 : 0;
}
