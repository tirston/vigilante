# Pendências

Dúvidas e riscos que só se resolvem na bancada. Quando resolver, marque o item e escreva a resposta ao lado (e no diário).

## Para a Fase 0 (só olhando e medindo)

- [x] **Fios do carrinho.** Resolvido em 30/11/2026: tração = vermelho e preto finos (capa preta); direção = amarelo e azul; bateria = vermelho e preto grossos; lanternas = vermelho e preto com conector branco. Tabela em [ligacoes.md](ligacoes.md).
- [x] **Polaridade da bateria.** Confirmada com multímetro em 30/11/2026: vermelho grosso = +, preto grosso = −. Leitura de 3,83 V (bateria parcialmente carregada; medir de novo depois de carga completa).
- [x] **Polaridade das lanternas.** Pela marcação da placa original: vermelho = L+, preto = L−.
- [ ] **Lanternas:** em que tensão e corrente acendem? Descobrir antes de ligar em uma ponte H ou em um pino.
- [x] **Chave liga/desliga:** resolvido provisoriamente em 30/11/2026: o conector da bateria faz o papel de chave (D-014). Comprar uma chave mini para o fio +.
- [ ] **Corrente do motor de tração**, com a roda livre e travada. A ponte H em paralelo entrega cerca de 3 A. Se o motor travado pedir muito mais, a ponte se protege e desliga.
- [x] **ESC de 30 A: faixa de tensão.** Conferido em 30/11/2026: o ESC não traz a tensão impressa (só "RC 20A 30A para 1/18 1/24 1/28 Mini Z Drift"; transistor 20N03). ESCs vendidos com essa mesma descrição informam 4,8–8,4 V (LiPo 2S), acima dos 3,7–4,2 V da bateria de 1 célula. D-006 mantida. Faixa exata deste ESC não confirmada.
- [x] **Cabo da câmera: 15 ou 22 pinos?** Conferido em 30/11/2026: veio só o de 15 pinos. A câmera serve; falta comprar o cabo 15→22 pinos ("cabo câmera Raspberry Pi Zero", 15 pinos 1,0 mm → 22 pinos 0,5 mm). Só faz falta na Fase 4.
- [ ] **Comprar o cabo da câmera 15→22 pinos** (ou uma câmera OV5647 "para Pi Zero" que já venha com cabo de 22 pinos, 0,5 mm: em 30/11/2026 o cabo sozinho custava quase o preço de uma câmera). Antes da Fase 4.
- [x] **Saída do power bank:** manual diz saída 5 V / 2,1 A (entrada 5 V / 2 A, 5000 mAh / 18,5 Wh). Atende a recomendação de 5 V/2 A da Radxa, sem folga.

## Para a Fase 1

- [ ] **Carga completa da bateria:** medir a tensão logo depois de carregar (esperado perto de 4,2 V). Bateria: IMR14500, 3,7 V, 500 mAh, 1,85 Wh, conector SM de 2 pinos, sem placa de proteção visível. Em carga em 30/11/2026, à noite.

- [x] **O power bank liga o ESP32 direto?** Sim, testado em 30/11/2026: ligou pelo USB-C/USB-C, o Wi-Fi apareceu, a página funcionou e o power bank não desligou sozinho em 2 minutos.
- [ ] **O DRV8833 aguenta o motor de tração na prática?** Com um canal só (30/11/2026): ficou frio a pouco morno, não desligou, mas **não teve força para andar no tapete**. Com os dois canais em paralelo (30/11/2026, noite): força bem maior nas rodas no ar e anda um pouco melhor no chão, **mas ainda fraco**. Bateria estava sem carga completa: testar de novo com ela cheia.
- [x] **Pino EEP/SLP do DRV8833:** medido em 30/11/2026: não há resistor entre EEP e VCC. Precisa ligar em 3,3 V (D-015). Funcionou assim.
- [ ] **Motor de direção:** com `DIRECAO_FORCA_SEGURAR` = 150, não esquentou, mas **virava bem pouco** (com a placa original, as curvas eram bem mais fechadas). Subido para 255 e direção com os dois canais em paralelo (D-018): melhorou, mas **ainda vira menos que na mão** e **a esquerda vira menos que a direita**. Conferir com a bateria cheia; ver se a diferença entre os lados é mecânica (mola, folga, ajuste de centro). Apita enquanto segura (ver PWM de 1 kHz abaixo).
- [ ] **Autonomia** com a bateria original de 500 mAh. Cronometrar.
- [ ] **Parada de segurança com o Wi-Fi do celular desligado, carrinho no chão.** Já testado (30/11/2026): `M 60 0` pela serial (tranco de 0,4 s e para) e bloqueio da tela do celular segurando "frente" (parou rápido, 3 vezes). Falta desligar o Wi-Fi de verdade com o carrinho andando (precisa de duas pessoas, ou uma dirige e a outra desliga).
- [ ] **Apito do PWM:** o `analogWrite` usa 1 kHz, audível. Motor parado ou direção no batente "cantam". Não esquenta. Subir para ~20 kHz tira o apito, mas pode mudar o `PWM_MINIMO`. Deixar para depois do paralelo.
- [ ] **Corrente do motor de tração** com roda livre e travada: ainda não medida.
- [ ] **ESP32 reiniciou na arrancada da tração.** No primeiro `T` com a tração em paralelo, o ESP32 reiniciou (`POWERON_RESET`) duas vezes no passo "frente", alimentado pelo USB do desktop. Nos cerca de 10 testes seguintes, não repetiu. Suspeitas: ruído do motor de tração (ele não tem capacitor nos terminais; o de direção tem um "104") e corrente do motor passando pelo GND do ESP32. Por decisão do autor, sem capacitor por enquanto (D-019). Se voltar a acontecer: capacitor cerâmico de 100 nF nos terminais do motor de tração (talvez reaproveitado da placa original) e, se precisar, um eletrolítico de 100–470 µF entre VCC e GND perto das pontes.
- [ ] **Comprar:** bateria 14500 reserva com conector SM de 2 pinos **(comprada em 30/11/2026; conferir a polaridade ao receber)**. Não comprados por enquanto: chave mini, DRV8833 de reserva, capacitores.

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
