# Radxa Zero 3E

Aqui vai o código e a configuração do computador de bordo. **Só a partir da Fase 3.** Por enquanto esta pasta guarda o que já se sabe.

## O que já se sabe

- **Alimentação:** 5 V pela porta USB-C de OTG. A Radxa recomenda fonte de 5 V/2 A ou mais.
- **Wi-Fi:** não tem embutido. O adaptador TP-Link Archer T3U Nano (chip RTL8812BU) vai na porta USB 3.0, pelo cabo USB-C→USB-A. Driver: `rtw88_8822bu` (kernel 6.2 ou mais novo) ou `88x2bu` via DKMS.
- **Câmera:** conector CSI de 22 pinos (0,5 mm). A OV5647 aparece na documentação da Radxa como suportada, com o nome "Raspberry Pi Camera V1.3".
- **GPIO:** 3,3 V. Pinos 8 e 10 são o console de depuração (1.500.000 baud).

Fonte: [documentação da Radxa Zero 3](https://docs.radxa.com/en/zero/zero3).

## Plano da Fase 3

1. Gravar o sistema oficial da Radxa no microSD.
2. Primeiro boot com monitor ou pelo console serial; habilitar SSH.
3. Fazer o Wi-Fi USB funcionar.
4. Ligar a serial com o ESP32 (opções em [docs/ligacoes.md](../docs/ligacoes.md)).
5. Programa mínimo em Python que envia `M` e `P` para o ESP32.

Dúvidas em aberto: [docs/pendencias.md](../docs/pendencias.md).
