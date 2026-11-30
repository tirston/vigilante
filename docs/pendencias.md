# Pendências

Dúvidas e riscos que só se resolvem na bancada. Quando resolver, marque o item e escreva a resposta ao lado (e no diário).

## Para a Fase 0 (só olhando e medindo)

- [x] **Fios do carrinho.** Resolvido em 30/11/2026: tração = vermelho e preto finos (capa preta); direção = amarelo e azul; bateria = vermelho e preto grossos; lanternas = vermelho e preto com conector branco. Tabela em [ligacoes.md](ligacoes.md).
- [x] **Polaridade da bateria.** Confirmada com multímetro em 30/11/2026: vermelho grosso = +, preto grosso = −. Leitura de 3,83 V (bateria parcialmente carregada; medir de novo depois de carga completa).
- [x] **Polaridade das lanternas.** Pela marcação da placa original: vermelho = L+, preto = L−.
- [ ] **Lanternas:** em que tensão e corrente acendem? Descobrir antes de ligar em uma ponte H ou em um pino.
- [ ] **Chave liga/desliga:** a original (SW1) é soldada na placa que vai sair. Reaproveitar ou arranjar outra para o + da bateria.
- [ ] **Corrente do motor de tração**, com a roda livre e travada. A ponte H em paralelo entrega cerca de 3 A. Se o motor travado pedir muito mais, a ponte se protege e desliga.
- [x] **ESC de 30 A: faixa de tensão.** Conferido em 30/11/2026: o ESC não traz a tensão impressa (só "RC 20A 30A para 1/18 1/24 1/28 Mini Z Drift"; transistor 20N03). ESCs vendidos com essa mesma descrição informam 4,8–8,4 V (LiPo 2S), acima dos 3,7–4,2 V da bateria de 1 célula. D-006 mantida. Faixa exata deste ESC não confirmada.
- [x] **Cabo da câmera: 15 ou 22 pinos?** Conferido em 30/11/2026: veio só o de 15 pinos. A câmera serve; falta comprar o cabo 15→22 pinos ("cabo câmera Raspberry Pi Zero", 15 pinos 1,0 mm → 22 pinos 0,5 mm). Só faz falta na Fase 4.
- [ ] **Comprar o cabo da câmera 15→22 pinos** (ou uma câmera OV5647 "para Pi Zero" que já venha com cabo de 22 pinos, 0,5 mm: em 30/11/2026 o cabo sozinho custava quase o preço de uma câmera). Antes da Fase 4.
- [ ] **Saída do power bank:** quantos amperes diz a etiqueta? A Radxa recomenda fonte de 5 V/2 A ou mais.

## Para a Fase 1

- [ ] **Carga completa da bateria:** medir a tensão logo depois de carregar (esperado perto de 4,2 V).

- [ ] **O power bank liga o ESP32 direto?** Dois riscos: (1) placas ESP32 baratas com USB-C às vezes não têm os resistores que avisam a fonte USB-C para ligar a energia; (2) power bank costuma desligar sozinho quando o consumo é muito baixo, e o ESP32 consome pouco. Plano B: alimentar o ESP32 por um cabo USB-A→USB-C.
- [ ] **O DRV8833 aguenta o motor de tração na prática?** Observar se esquenta ou se desliga nas arrancadas.
- [ ] **Pino EEP/SLP do DRV8833:** o módulo já vem habilitado ou precisa ligar em 3,3 V?
- [ ] **Motor de direção:** a força de "segurar" (`DIRECAO_FORCA_SEGURAR`) mantém a roda virada sem esquentar?
- [ ] **Autonomia** com a bateria original de 500 mAh. Cronometrar.

## Para a Fase 3

- [ ] **Driver do Wi-Fi USB** (RTL8812BU) no sistema da Radxa: já vem no kernel ou precisa instalar via DKMS?
- [ ] **Por onde passa a serial** entre Radxa e ESP32: pinos ou USB com hub. Ver [ligacoes.md](ligacoes.md).
- [ ] **O power bank segura** Radxa + Wi-Fi + câmera + ESP32 sem reiniciar?
- [ ] **Fixação do power bank.** O conector USB-C dele é rígido e embutido: não pode ficar pendurado na porta da Radxa com o carrinho pulando.

## Para a Fase 4

- [ ] **Câmera OV5647 na Radxa.** Ela aparece na lista de câmeras suportadas (como "Raspberry Pi Camera V1.3"), mas há relatos no fórum da Radxa de câmera que só funciona em certas versões de kernel, e de um lote de Zero 3W com o conector da câmera montado invertido.
- [ ] **MPU-9250:** conferir se o `WHO_AM_I` responde `0x71`.

## Para a Fase 5

- [ ] **O carrinho anda no terreno do lote?** Rodas de 1:16 em grama e terra solta.
- [ ] **Alcance do Wi-Fi** no terreno.

## Do repositório

- [ ] **Licença:** ainda não definida.
- [x] **Fotos:** já há fotos em [midia/](../midia/).
