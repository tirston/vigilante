# Componentes

Tudo o que está em mãos (as últimas peças chegaram em 30/11/2026), para que serve cada coisa e em que fase entra.

## Cérebro (entra na Fase 3)

| Peça | Para quê | Observações |
|---|---|---|
| Radxa Zero 3E (RK3566, 1 GB) | Linux a bordo: câmera, rede, decisões | Não tem Wi-Fi próprio (o "E" é de Ethernet). Alimentação só em 5 V, pela USB-C de OTG; a Radxa recomenda fonte de 5 V/2 A ou mais. GPIO em 3,3 V. |
| microSD WD Purple QD101 32 GB | Sistema da Radxa | Cartão de alta durabilidade |
| TP-Link Archer T3U Nano | Wi-Fi da Radxa | Chip RTL8812BU. Driver `rtw88_8822bu` (kernel 6.2 ou mais novo) ou `88x2bu` via DKMS |
| Cabo USB-C macho → USB-A fêmea, 1 m | Liga o Wi-Fi USB na porta USB 3.0 da Radxa | |

## Controle de baixo nível (a partir da Fase 0)

| Peça | Para quê | Observações |
|---|---|---|
| ESP32 devkit 38 pinos, USB-C, CP2102 | Motores, sensores e parada de segurança | Um ESP32 vai no carrinho; os outros dois ficam para bancada e reserva |
| ESP32-32D HW-394, 30 pinos | idem | |
| ESP32-32D, USB-C | idem | |
| Adaptador de bornes 38 pinos (largo) | Fiação com parafuso, sem solda | |
| Adaptador de bornes MRD068A, 30 pinos | idem | |

## Sensores

| Peça | Para quê | Fase | Observações |
|---|---|---|---|
| HC-SR04P (ultrassom) | Não bater | 2 | Funciona em 3,3 V, liga direto no ESP32 |
| 2× BMI160 (IMU de 6 eixos, I2C) | Inclinação, capotagem, giro | 2 | Um em uso, um reserva |
| GY-9250 / MPU-9250 (9 eixos) | Reserva; bússola no futuro | — | Testar `WHO_AM_I` (esperado `0x71`) |
| Câmera OV5647, 160°, visão noturna | Os olhos | 4 | A Zero 3E tem conector CSI de **22 pinos (0,5 mm)**. O cabo "padrão Raspberry Pi" é de 15 pinos: nesse caso precisa do cabo 15→22 (o do Pi Zero / Pi 5). Conferir qual veio. |

## Acionamento

| Peça | Para quê | Fase | Observações |
|---|---|---|---|
| 2× DRV8833 (ponte H dupla) | Uma para tração (dois canais em paralelo), outra para direção | 1 | 1,5 A por canal, 2,7 a 10,8 V |
| ESC brushed 30 A | Reserva | — | Provavelmente pede mais tensão do que a bateria original entrega. Ver decisão D-006 em [decisoes.md](decisoes.md). |
| Motor de tração original | Anda | 1 | Motor DC com escovas |
| Motor de direção original | Vira | 1 | Motor DC (não é servo): esquerda / centro / direita |

## Energia

| Peça | Alimenta | Observações |
|---|---|---|
| Li-ion 14500, 1S, 3,7 V, 500 mAh (original do carrinho) | Só os motores | 1,85 Wh. Autonomia curta. |
| Power bank i2GO Pocket C 5000 mAh | Só a eletrônica (ESP32, Radxa, Wi-Fi, câmera) | Conector USB-C embutido, 92 g, cerca de 77 × 35 × 25 mm. Corrente de saída a conferir na etiqueta. |

## Mecânica e cabos

| Peça | Para quê |
|---|---|
| Chassi Oike 1:16 | Base. A placa receptora original sai (guardar). |
| Placa de fibra de carbono 125 × 75 × 2 mm | Bandeja para fixar a eletrônica |
| Jumpers dupont macho/fêmea | Ligações |

## Onde comprar

- **AliExpress (China):** de onde veio boa parte das peças deste projeto, incluindo o carrinho, a Radxa Zero 3E e a câmera. Costuma ter mais variedade; a entrega demora e pode haver imposto de importação.
- **Mercado Livre (Brasil):** também se acha muita coisa por lá (ESP32, pontes H, sensores, jumpers), com entrega mais rápida.

Para quem quiser repetir o projeto: nenhuma peça é rara. Vale pesquisar nos dois.

## O que provavelmente ainda vai faltar

Nada disso é necessário para começar. São coisas que podem aparecer no caminho:

- Cabo de câmera 15→22 pinos, se o que veio for de 15 (Fase 4).
- Dois resistores de 100 kΩ para medir a bateria (Fase 2).
- Fita dupla face forte, abraçadeiras ou velcro para fixar tudo.
- Um hub USB pequeno, se a serial entre Radxa e ESP32 for por USB (Fase 3).
