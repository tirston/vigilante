# Pontes H: ontem, hoje e amanhã

Por que o carrinho ficou fraco com um canal do DRV8833, por que colocar dois canais em paralelo deve resolver e o que vem depois.

Os números abaixo são **valores típicos de datasheet**, para comparar. Não foram medidos neste carrinho, exceto onde está escrito "medido".

## O que é uma ponte H

São quatro chaves eletrônicas em volta do motor, no formato da letra H. Fechando um par de chaves, a corrente passa num sentido e o motor gira para frente. Fechando o outro par, ela passa ao contrário e o motor gira para trás. Ligando e desligando essas chaves muito rápido (PWM), controla-se a velocidade.

O problema: **toda chave real perde um pouco de tensão**. Num carrinho de 3,7 V, cada décimo de volt que fica na ponte é força que não chega no motor.

## Antigamente: L298N

> O autor lembra de ter usado o "LM35" na época. O LM35 é um sensor de temperatura; o driver de motor clássico daquela época era o **L298N** (ou o seu irmão menor, o L293D). **A confirmar pelo autor.**

- Usa **transistores bipolares**. Eles perdem uma tensão quase fixa: **cerca de 2 a 3 V** somando os dois transistores do caminho, a 1 A.
- Foi feito para tensões maiores: o motor precisa de **pelo menos uns 5 V** na alimentação.
- Esquenta bastante e vem com dissipador grande.
- Era o padrão dos kits de robótica com Arduino: robusto, barato e fácil de achar.

**Neste carrinho não funcionaria:** com 3,7 V da bateria e 2 a 3 V perdidos na ponte, sobraria pouco mais de 1 V para o motor.

## Hoje: DRV8833

- Usa **transistores MOSFET**. Em vez de uma queda fixa, eles se comportam como um resistor bem pequeno: cerca de **0,36 Ω** somando os dois do caminho.
- Funciona a partir de **2,7 V** (até 10,8 V): feito para uma célula de lítio.
- Cada canal aguenta cerca de **1,5 A** contínuos (2 A de pico).
- Módulo do tamanho de uma unha, sem dissipador.

A perda depende da corrente (V = R × I). Com o motor puxando 2 A na arrancada:

| | Perda na ponte (a 2 A) | Sobra para o motor (bateria a 3,8 V) |
|---|---|---|
| L298N | ~2 a 3 V | ~1 a 1,8 V |
| DRV8833, um canal | ~0,7 V | ~3,1 V |
| DRV8833, dois canais em paralelo | ~0,36 V | ~3,4 V |

**Medido em 30/11/2026:** com um canal só, o carrinho andou pelo celular mas não conseguiu andar no tapete. Com a placa original e a mesma bateria, andava.

## Por que colocar em paralelo dá certo

O DRV8833 tem duas pontes H dentro. Para a tração, as duas são ligadas juntas: as entradas unidas (IN1 com IN3, IN2 com IN4) e as saídas unidas (OUT1 com OUT3, OUT2 com OUT4). O fabricante prevê esse uso no datasheet ("modo paralelo", até cerca de 3 A).

- **Dois caminhos para a corrente:** é como abrir uma segunda pista na estrada. A resistência cai pela metade e a perda também.
- **O dobro de corrente disponível:** cada canal carrega metade, então o conjunto aguenta cerca de 3 A.
- **Eles dividem a carga sozinhos.** No MOSFET, quanto mais quente, maior a resistência. Se um canal começa a puxar mais corrente, esquenta, fica mais "difícil" e empurra corrente para o outro. É um equilíbrio natural. (Com transistores bipolares, como os do L298N, acontece o contrário: o mais quente puxa ainda mais, e o paralelo exige mais cuidado.)
- **As entradas recebem o mesmo sinal ao mesmo tempo**, porque saem do mesmo pino do ESP32. Os dois canais ligam e desligam juntos.

Cuidado ao montar: no módulo, os pinos que vão juntos não são vizinhos. As pontes de fio ficam do lado das marcações, e precisam ser conferidas com multímetro antes de ligar a bateria.

## Amanhã (talvez): ESC de 30 A + bateria 2S

- O ESC é um controlador de motor pronto, com MOSFETs bem mais robustos (resistência de **milésimos de ohm**). A perda fica praticamente zero.
- Pede bateria de duas células (**2S, 7,4 V**). O motor original foi feito para 3,7 V, então o firmware teria que limitar a potência máxima para não queimá-lo.
- É comandado por um sinal de servo, como os de aeromodelo, em vez de dois pinos.
- Só entra se o paralelo não der conta (decisão D-017 em [decisoes.md](decisoes.md)).

## Resumo

| | Época | Tipo de chave | Tensão mínima | Corrente | Perda | Serve aqui? |
|---|---|---|---|---|---|---|
| L298N | Kits Arduino clássicos | Bipolar | ~5 V | 2 A/canal | ~2–3 V (fixa) | Não |
| DRV8833 (1 canal) | Hoje | MOSFET | 2,7 V | 1,5 A | ~0,36 Ω | Fraco no tapete (medido) |
| DRV8833 (paralelo) | Hoje | MOSFET | 2,7 V | ~3 A | ~0,18 Ω | A testar |
| ESC 30 A + 2S | Talvez | MOSFET de potência | 2S (~4,8 V+) | 30 A | ~0 | Plano B |
