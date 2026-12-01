# Ligações

Pinagem e fiação. Este arquivo e `firmware/esp32/include/pinos.h` precisam dizer sempre a mesma coisa.

**Situação (30/11/2026, noite):** montados **dois** DRV8833, **ambos com os dois canais em paralelo** (D-017, D-018). Conferido com multímetro (continuidade das pontes e ausência de curto). Testado com as rodas no ar e no chão. A montagem com um DRV8833 só ficou registrada mais abaixo, como histórico.

## Cinco regras antes de ligar qualquer fio

1. **GND de tudo junto:** bateria dos motores, power bank, ESP32, pontes H e Radxa.
2. **Nada acima de 3,3 V em pino de sinal.** ESP32 e Radxa são 3,3 V.
3. **Bateria nunca no pino 3V3 do ESP32.** Carregada ela chega a 4,2 V.
4. **Motor só em saída de ponte H** (OUT). Nunca direto no ESP32.
5. **Primeiro teste sempre com as rodas no ar** e uma chave liga/desliga na bateria dos motores.

## ESP32

Os pinos escolhidos existem nas três placas (30 e 38 pinos) e evitam os pinos problemáticos do ESP32 (0, 2, 5, 12 e 15 interferem no boot; 34 a 39 são só entrada). As exceções são conscientes: o 2 só acende o LED da própria placa e o 34 só mede tensão.

| Função | GPIO | Liga em | Fase |
|---|---|---|---|
| Tração A | 25 | DRV8833 nº1: IN1 + IN3 | 1 |
| Tração B | 26 | DRV8833 nº1: IN2 + IN4 | 1 |
| Direção A | 32 | DRV8833 nº2: IN1 | 1 |
| Direção B | 33 | DRV8833 nº2: IN2 | 1 |
| LED de estado | 2 | LED da própria placa | 1 |
| Ultrassom TRIG | 18 | HC-SR04P | 2 |
| Ultrassom ECHO | 19 | HC-SR04P | 2 |
| I2C SDA | 21 | BMI160 | 2 |
| I2C SCL | 22 | BMI160 | 2 |
| Tensão da bateria | 34 | Meio de um divisor 100 kΩ + 100 kΩ entre o + da bateria e o GND | 2 |
| Serial RX | 16 | TX da Radxa | 3 |
| Serial TX | 17 | RX da Radxa | 3 |

## DRV8833 nº1 — tração (dois canais em paralelo)

Os dois canais da ponte trabalham juntos para dobrar a corrente disponível (cerca de 3 A).

| Pino do módulo | Liga em |
|---|---|
| VM (ou VCC) | + da bateria 14500, passando pela chave liga/desliga |
| GND | − da bateria **e** GND do ESP32 |
| IN1 e IN3 (unidos) | GPIO 25 |
| IN2 e IN4 (unidos) | GPIO 26 |
| OUT1 e OUT3 (unidos) | Fio A do motor de tração |
| OUT2 e OUT4 (unidos) | Fio B do motor de tração |
| EEP | 3V3 do ESP32 (D-015) |

## DRV8833 nº2 — direção (dois canais em paralelo)

Mesmas pontes do nº1. Os canais livres que estavam reservados para o farol passaram a ajudar a direção (D-018).

| Pino do módulo | Liga em |
|---|---|
| VM (ou VCC) | + da bateria 14500 (o mesmo ponto do nº1) |
| GND | GND comum |
| IN1 e IN3 (unidos) | GPIO 32 |
| IN2 e IN4 (unidos) | GPIO 33 |
| OUT1 e OUT3 (unidos) | Amarelo do motor de direção |
| OUT2 e OUT4 (unidos) | Azul do motor de direção |
| EEP | 3V3 do ESP32 |

**Emendas em Y (montagem de 30/11/2026):** + da bateria → VCC do nº1 e do nº2; − da bateria → GND do nº1, do nº2 e do ESP32; 3V3 do ESP32 → EEP do nº1 e do nº2.

Se um motor girar ao contrário, não precisa trocar fio: mude `INVERTER_TRACAO` ou `INVERTER_DIRECAO` em `firmware/esp32/include/config.h`.

Se um motor não reagir, confira o pino EEP/SLP: em alguns módulos ele precisa estar em 3,3 V para a ponte acordar.

## Histórico: montagem provisória (30/11/2026, tarde) — um DRV8833 só

Usada enquanto só havia um módulo. Funcionou pelo celular, mas sem força para andar no tapete.

| DRV8833 | Liga em |
|---|---|
| GND | GND do ESP32 e − da bateria (emenda em Y no fio preto grosso) |
| VCC | + da bateria (jumper marrom; o conector da bateria é a chave) |
| EEP | 3V3 do ESP32 |
| IN1 / IN2 | GPIO 25 / 26 (tração) |
| IN3 / IN4 | GPIO 32 / 33 (direção) |
| OUT1 / OUT2 | motor de tração (vermelho fino / preto fino, emendados em jumpers) |
| OUT3 / OUT4 | motor de direção (amarelo / azul, emendados em jumpers) |
| ULT | livre |

Com essa ordem, frente, ré, esquerda e direita saíram certas: `INVERTER_TRACAO` e `INVERTER_DIRECAO` ficaram em 0. Tensão medida entre VCC e GND do módulo com a bateria ligada: +3,8 V.

Montagem com jumpers soldados nas pontas dos fios do carrinho e isolados com fita, tudo solto em cima do chassi. Fotos: [midia/2026-11-30_fase1-fiacao-esp32-drv8833.jpg](../midia/2026-11-30_fase1-fiacao-esp32-drv8833.jpg), [midia/2026-11-30_fase1-motores-emendados.jpg](../midia/2026-11-30_fase1-motores-emendados.jpg), [midia/2026-11-30_fase1-bateria-ligada-drv8833.jpg](../midia/2026-11-30_fase1-bateria-ligada-drv8833.jpg).

**Ordem dos pinos do módulo (SKU GR-S0147-0):** de um lado IN4, IN3, GND, VCC, IN2, IN1; do outro EEP, OUT1, OUT2, OUT3, OUT4, ULT. Os pares que vão em paralelo (IN1/IN3, IN2/IN4, OUT1/OUT3, OUT2/OUT4) **não são vizinhos**: unir com pontes de fio no lado das marcações. Foto: [midia/2026-11-30_drv8833-marcacoes.jpg](../midia/2026-11-30_drv8833-marcacoes.jpg).

## Energia

```
Bateria 14500 (3,7 V) ──[chave]──┬── VM do DRV8833 nº1 ── motor de tração
                                 └── VM do DRV8833 nº2 ── motor de direção

Fases 1 e 2:   Power bank (5 V) ── USB-C ── ESP32

Fase 3 em diante:
               Power bank (5 V) ── USB-C ── Radxa ── pino 5 V ── VIN do ESP32

GND de tudo ligado junto.
```

## Fase 2 — sensores

| Sensor | Pino do sensor | Liga em |
|---|---|---|
| HC-SR04P | VCC | 3V3 do ESP32 |
| | GND | GND |
| | TRIG | GPIO 18 |
| | ECHO | GPIO 19 |
| BMI160 | VIN / 3V3 | 3V3 do ESP32 |
| | GND | GND |
| | SDA | GPIO 21 |
| | SCL | GPIO 22 |

## Fase 3 — Radxa ↔ ESP32 (a definir)

O que já se sabe da Radxa Zero 3E:

- Alimentação: 5 V pela USB-C de OTG (a "USB-C 1"). O Wi-Fi USB vai na outra porta, a USB 3.0.
- Os pinos 2 e 4 do conector de 40 pinos são 5 V: daí sai a alimentação do ESP32 (pino VIN).
- GPIO em 3,3 V, igual ao ESP32: a serial liga direto, sem conversor de nível.
- Os pinos 8 (TX) e 10 (RX) são o console de depuração do sistema, a 1.500.000 baud.
- Os pinos 3, 5, 27 e 28 têm resistores de pull-up extras: não servem como GPIO comum.

O que falta decidir na Fase 3: por onde passa a serial.

| Opção | Vantagem | Desvantagem |
|---|---|---|
| Serial pelos pinos (3 fios: TX, RX, GND) | Sem peça extra | Precisa habilitar outra UART na Radxa ou desativar o console nos pinos 8/10 |
| ESP32 ligado por USB na Radxa | Aparece pronto como porta serial e ainda permite regravar o ESP32 a distância | Precisa de um hub USB (a única porta USB livre é a do Wi-Fi) |

## Registro da fiação real

Identificados em 30/11/2026, com o carrinho aberto e a placa original ainda no lugar. Foto: [midia/2026-11-30_placa-original-e-fios.jpg](../midia/2026-11-30_placa-original-e-fios.jpg).

| Fio | Cor | Marcação na placa original | Vai para |
|---|---|---|---|
| Motor de tração | Vermelho fino | F | OUT do DRV8833 nº1 |
| Motor de tração | Preto fino | B | OUT do DRV8833 nº1 |
| Motor de direção | Amarelo | L | OUT1 (+OUT3) do DRV8833 nº2 |
| Motor de direção | Azul | R | OUT2 (+OUT4) do DRV8833 nº2 |
| Bateria + | Vermelho grosso | V+ | Chave, depois VM das duas pontes H |
| Bateria − | Preto grosso | V− | GND comum |
| Lanternas + | Vermelho (conector branco) | L+ | Livre (os canais do nº2 agora são da direção) |
| Lanternas − | Preto (conector branco) | L− | Livre |

Os fios finos da tração seguem dentro de uma capa preta. A polaridade da bateria vem da marcação impressa na placa (V+ no vermelho, V− no preto); ainda não foi medida com multímetro. Nos motores a polaridade não importa: se girar ao contrário, inverte-se no `config.h`.

A placa original é uma **RS-2012J, 2,4 GHz** (data impressa 2024.01.15). Tem pontos de solda marcados F/B (frente/ré), L/R (esquerda/direita), V+/V−, L+/L− (lanternas) e ANT (antena).

**Atenção:** a chave liga/desliga do carrinho (SW1) é soldada nessa placa. Quando a placa sair, a chave sai junto: a nova montagem precisa de outra chave no fio + da bateria, ou de reaproveitar essa.
