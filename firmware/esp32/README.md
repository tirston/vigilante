# Firmware do ESP32

Fase 1: o carrinho obedece ao celular.

O ESP32 cria um Wi-Fi, serve uma página de controle e aciona os dois motores. Sem comando por 0,4 s, para tudo.

**Situação (30/11/2026):** compilado e gravado em um ESP32 solto (devkit 38 pinos, CP2102), sem nada ligado nos pinos. A página abriu no celular e respondeu aos comandos. Ainda não testado com os motores. Passo a passo em [docs/gravacao-linux.md](../../docs/gravacao-linux.md).

## Gravar

1. Instale o [PlatformIO](https://platformio.org/install): a extensão do VS Code ou `pip install platformio`.
2. Ligue o ESP32 no computador pelo USB.
3. Nesta pasta:
   ```bash
   pio run -t upload      # compila e grava
   pio device monitor     # abre a serial (115200)
   ```
4. Deve aparecer: `Vigilante pronto. Wi-Fi "Vigilante" -> http://192.168.4.1`

Se a gravação não começar, segure o botão **BOOT** da placa enquanto aparece `Connecting...`. A velocidade de gravação está em 115200: em 460800 a gravação caía com `No more data to read from the serial port`.

No Linux, se a placa não aparecer como `/dev/ttyUSB0`, troque o cabo: cabo USB só de carga acende o LED mas não passa dados.

## Usar

- **Pelo celular:** entre no Wi-Fi `Vigilante` (senha `vigilante123`) e abra `http://192.168.4.1`. O celular vai avisar que a rede não tem internet: mantenha conectado. Se a página não abrir, desligue os dados móveis.
- **Pela serial:** digite os comandos abaixo no monitor e aperte Enter.

| Comando | O que faz |
|---|---|
| `T` | Teste de bancada: frente, ré, esquerda, direita. **Rodas no ar.** |
| `M 60 0` | Tração a 60% para frente, direção no centro. Para em 0,4 s se não repetir. |
| `M -50 1` | Ré a 50%, virando para a direita |
| `P` | Para tudo |
| `?` | Mostra o estado |

## Ajustar

Tudo o que se ajusta na bancada está em [`include/config.h`](include/config.h):

| Ajuste | Para quê |
|---|---|
| `INVERTER_TRACAO`, `INVERTER_DIRECAO` | Motor girando ao contrário? Troque para `1`, sem mexer em fio |
| `PWM_MINIMO` | Força mínima em que o motor de tração começa a girar |
| `DIRECAO_FORCA_SEGURAR` | Força para manter a roda virada depois do tranco inicial |
| `FAILSAFE_MS` | Tempo sem comando até parar |
| `WIFI_NOME`, `WIFI_SENHA` | Para trocar sem publicar no GitHub, crie `include/segredos.h` com esses dois `#define` |

Os pinos estão em [`include/pinos.h`](include/pinos.h) e precisam bater com [docs/ligacoes.md](../../docs/ligacoes.md).

## Testar sem hardware

A pasta [`simulacao/`](simulacao/) roda o mesmo `main.cpp` no computador, com um ESP32 de mentira, e confere a lógica: parada de segurança, rampa, ré, direção, comandos inválidos.

```bash
./simulacao/rodar.sh    # precisa só de g++
```

Rode sempre depois de mexer no firmware. Passar na simulação não substitui o teste no carrinho.

## Arquivos

| Arquivo | O que tem |
|---|---|
| `src/main.cpp` | Motores, comandos, parada de segurança, servidor web |
| `include/pagina.h` | A página de controle (HTML que o ESP32 serve) |
| `include/config.h` | Ajustes |
| `include/pinos.h` | Mapa de pinos |
| `platformio.ini` | Configuração da placa |
| `simulacao/` | Teste da lógica no computador (não vai para o ESP32) |
