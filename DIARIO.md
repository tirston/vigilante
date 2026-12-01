# Diário de bordo

O que aconteceu no projeto, sessão por sessão. **Entrada mais recente primeiro.**

Este arquivo é a fonte principal das publicações sobre o Vigilante. Regras:

- Uma entrada por sessão de trabalho, mesmo que curta ("tentei X, não deu").
- Só fatos: o que foi feito, o que foi medido, o que quebrou. Planos vão em "Próximo passo".
- Erros e surpresas entram também. São a parte mais interessante.
- Sempre preencher **IA que ajudou** com o nome e a versão do modelo. Se não houve IA, escrever "nenhuma".

Modelo de entrada:

```markdown
## AAAA-MM-DD — Título curto

**Fase:** N — nome

**IA que ajudou:** nome e versão do modelo — o que ele fez (ou "nenhuma")

**O que foi feito**
- ...

**O que aprendi / o que deu errado**
- ...

**Próximo passo**
- ...

**Mídia:** midia/AAAA-MM-DD_descricao.jpg
```

---

## 2026-11-30 (noite) — Dois DRV8833 em paralelo: mais forte, mas ainda fraco

**Fase:** 1 — Obedece ao celular (em andamento)

**IA que ajudou:** Claude Opus 5.5 — passou o esquema de montagem com dois DRV8833 em paralelo, o roteiro de testes de curto com multímetro, diagnosticou o reset do ESP32, subiu `DIRECAO_FORCA_SEGURAR` para 255 (simulação: 28 checagens, 0 falhas), escreveu o comparativo de pontes H e esta documentação.

**O que foi feito**
- Achado o segundo DRV8833. Montagem nova: nº1 na tração e nº2 na direção, **os dois com os canais em paralelo** (pontes IN1↔IN3, IN2↔IN4, OUT1↔OUT3, OUT2↔OUT4 soldadas no lado das marcações). Tabelas em [docs/ligacoes.md](docs/ligacoes.md).
- Antes de ligar a bateria: roteiro de continuidade com multímetro (curtos que não podem existir e pontes que têm que existir). Tudo certo. OUT2↔OUT3 no nº1 apita com o motor encaixado, porque passa pelo enrolamento do motor: normal.
- `DIRECAO_FORCA_SEGURAR` de 150 para 255, porque a direção virava pouco.
- Escrito [docs/pontes-h.md](docs/pontes-h.md): o L298N que o autor usava antigamente, o DRV8833 de hoje e por que o paralelo funciona.

**Testado em hardware:** continuidade das pontes, teste `T` com rodas no ar (umas 10 vezes) e carrinho no chão pelo celular. **Não testado:** com a bateria carregada (estava abaixo de 3,83 V), parada de segurança desligando o Wi-Fi com o carrinho andando, corrente, temperatura depois de uso longo, autonomia.

**O que aprendi / o que deu errado**
- **A tração ficou bem mais forte** com os dois canais em paralelo, mesmo com a bateria sem carga. No chão anda um pouco melhor, **mas ainda está fraco**.
- No primeiro `T` com o paralelo, **o ESP32 reiniciou** duas vezes no passo "frente" (`POWERON_RESET`). Depois não repetiu. Provável ruído do motor de tração na arrancada, que agora puxa mais corrente: ele não tem capacitor nos terminais, o de direção tem. Sem capacitor à mão hoje.
- A direção virou mais, mas **ainda menos do que virando na mão**, e **a esquerda vira menos que a direita**.
- Durante o teste, a tração ficou mais forte e a direção virando mais, **mas o carrinho perdeu força a certa altura**. Suspeita: bateria se esgotando (já começou pela metade, em 3,83 V, e só tem 500 mAh). Ela está carregando.

**Próximo passo**
- Repetir os testes com a bateria cheia (medir a tensão antes).
- Capacitor de 100 nF nos terminais do motor de tração (talvez da placa original).
- Se continuar fraco com a bateria cheia: avaliar ESC de 30 A + LiPo 2S (D-017).
- Faltam para fechar a Fase 1: volta na sala, parada de segurança com o Wi-Fi desligado e o carrinho andando, medições.

**Mídia:**
- [midia/2026-11-30_bateria-imr14500.jpg](midia/2026-11-30_bateria-imr14500.jpg) — a bateria original: IMR14500, 3,7 V, 500 mAh, conector SM de 2 pinos.

---

## 2026-11-30 — Primeira vez andando pelo celular (e fraco no tapete)

**Fase:** 1 — Obedece ao celular (em andamento)

**IA que ajudou:** Claude Opus 5.5 — guiou a montagem fio a fio pelo celular, conferiu fotos e medições, ajustou o `PWM_MINIMO` no firmware (simulação: 28 checagens, 0 falhas) e escreveu esta documentação.

**O que foi feito**
- Power bank i2GO (manual: saída 5 V / 2,1 A) liga o ESP32 direto pelo USB-C. Wi-Fi e página funcionando, sem desligar sozinho em 2 minutos.
- DRV8833: barras de pinos soldadas em casa. Multímetro mostrou que o pino EEP não tem resistor para o VCC: ligado no 3V3 do ESP32.
- Só um DRV8833 à mão na hora: montagem provisória com um canal para cada motor (tração em OUT1/OUT2, direção em OUT3/OUT4). Tabela em [docs/ligacoes.md](docs/ligacoes.md).
- Fios dos motores dessoldados da placa original e emendados em jumpers. Bateria: − em Y para o GND do DRV8833 e do ESP32; + num jumper até o VCC.
- Sem chave liga/desliga por enquanto: o conector da bateria faz esse papel.
- Polaridade conferida com multímetro depois de ligar: +3,8 V entre VCC e GND do módulo. LED verde do DRV8833 aceso.
- Teste `T` pela serial, rodas no ar: frente, ré, esquerda e direita certas de primeira. Nada a inverter no `config.h`.
- Pelo celular, rodas no ar: a tração só saía do lugar com cerca de 70% no slider. `PWM_MINIMO` passou de 90 para 200 e regravado: o 30% passou a arrancar.
- Parada de segurança: `M 60 0` pela serial dá um tranco de 0,4 s e para sozinho. Pelo celular, segurando "frente" e bloqueando a tela, a roda parou rápido nas 3 tentativas.
- No chão: o carrinho andou comandado pelo celular, mas fraco. **No tapete não conseguiu andar.**

**Testado em hardware:** tudo acima. **Não testado:** desligar o Wi-Fi do celular com o carrinho andando (difícil sozinho; o bloqueio de tela foi usado no lugar), a volta completa na sala, corrente do motor e autonomia.

**O que aprendi / o que deu errado**
- Com a placa original, a mesma bateria andava bem no tapete. Então o gargalo provável não é a bateria, é a perda dentro do DRV8833 com um canal só (D-017).
- A bateria foi ligada antes da conferência de polaridade combinada. Deu certo, mas a regra continua: medir antes.
- O motor parado com pouca força e a direção segurando no batente "apitam": é o PWM de 1 kHz do `analogWrite`. Não esquenta.
- O DRV8833 ficou frio a pouco morno, sem desligar.
- Um `git pull` falhou porque havia uma alteração local no `platformio.ini` (o mesmo `upload_speed` já corrigido no repositório). E com o ESP32 no power bank o upload tentou a porta errada (`/dev/ttyS0`): gravar com `--upload-port /dev/ttyUSB0`.
- Bateria de 9 V foi descartada como solução: não entrega corrente de arrancada e é mais que o dobro da tensão do motor.

**Próximo passo**
- Achado o segundo DRV8833: montar a tração com os dois canais em paralelo (tabelas de [docs/ligacoes.md](docs/ligacoes.md)) e testar no tapete.
- Carregar a bateria até o fim e medir (estava em 3,83 V).
- Se continuar fraco: avaliar ESC de 30 A + LiPo 2S (D-017).
- Comprar uma chave mini para o + da bateria e DRV8833 de reserva.

**Mídia:**
- [midia/2026-11-30_drv8833-marcacoes.jpg](midia/2026-11-30_drv8833-marcacoes.jpg) — o módulo DRV8833 e suas marcações.
- [midia/2026-11-30_esp32-no-power-bank.jpg](midia/2026-11-30_esp32-no-power-bank.jpg) — ESP32 alimentado direto pelo power bank.
- [midia/2026-11-30_fase1-fiacao-esp32-drv8833.jpg](midia/2026-11-30_fase1-fiacao-esp32-drv8833.jpg) — jumpers entre ESP32 e DRV8833.
- [midia/2026-11-30_fase1-motores-emendados.jpg](midia/2026-11-30_fase1-motores-emendados.jpg) — fios dos motores emendados em jumpers.
- [midia/2026-11-30_fase1-bateria-ligada-drv8833.jpg](midia/2026-11-30_fase1-bateria-ligada-drv8833.jpg) — bateria ligada, LED verde do DRV8833 aceso.
- [midia/2026-11-30_fase1-bancada.jpg](midia/2026-11-30_fase1-bancada.jpg) — a bancada da Fase 1.

---

## 2026-11-30 — De onde vêm as peças

**Fase:** 1 — Obedece ao celular (ainda não iniciada na bancada)

**IA que ajudou:** Claude Fable 5.2 — registrou a informação do autor na documentação e no guia do bot.

**O que foi feito**
- Registrado onde as peças foram compradas: boa parte veio da China, pelo AliExpress. No Mercado Livre também se acha muita coisa. Seção "Onde comprar" em [docs/componentes.md](docs/componentes.md).
- O guia do bot ([docs/para-o-bot.md](docs/para-o-bot.md)) ganhou respostas para as perguntas "onde comprou?" e "dá para fazer igual?".

**O que aprendi / o que deu errado**
- Nada novo na bancada: entrada só de documentação.

**Próximo passo**
- Fase 1: ligar ESP32 e pontes H aos motores e dirigir com as rodas no ar.

**Mídia:** nenhuma.

---

## 2026-11-30 — ESP32 gravado, página abrindo no celular: Fase 0 concluída

**Fase:** 0 — Bancada

**IA que ajudou:** Claude Opus 5.5 — guiou a instalação do PlatformIO e a gravação passo a passo, diagnosticou o cabo só de carga e a falha de gravação, ajustou a velocidade de gravação e escreveu esta documentação.

**O que foi feito**
- PlatformIO Core 6.2.0 instalado em um desktop com Ubuntu.
- Firmware compilado de primeira, sem mudar o código: RAM 15,4%, Flash 77,4%.
- Gravado em um ESP32 devkit de 38 pinos (USB-C, CP2102), solto, sem nada ligado nos pinos.
- Na serial apareceu `Vigilante pronto. Wi-Fi "Vigilante" -> http://192.168.4.1`.
- O celular entrou no Wi-Fi Vigilante e abriu a página de controle. Segurando "frente", o estado mudou de "parado" para "andando". A página só mostra "andando" quando o ESP32 responde, então o comando chegou à placa.
- Multímetro na bateria: vermelho grosso = +, confirmado. Leitura de 3,83 V (parcialmente carregada).
- ESC de 30 A: não tem a tensão impressa. Anúncios do mesmo modelo dizem 4,8–8,4 V (2S). A decisão de usar o DRV8833 na tração continua.
- Cabo da câmera: veio só o de 15 pinos. A câmera serve; falta o cabo 15→22 pinos para a Radxa (só na Fase 4).
- Passo a passo completo, com os comandos e as saídas reais, em [docs/gravacao-linux.md](docs/gravacao-linux.md).

**Testado em hardware:** gravação, mensagem na serial, página no celular e resposta ao comando, tudo com o ESP32 solto. **Não testado:** nada com os motores ligados.

**O que aprendi / o que deu errado**
- O primeiro cabo USB-C era só de carga: o LED da placa acendia, mas o Linux não via nada (nenhuma linha nova no `dmesg`). Trocando o cabo, apareceu `cp210x converter now attached to ttyUSB0`.
- A primeira gravação falhou com `No more data to read from the serial port`. Baixar a velocidade de gravação de 460800 para 115200 resolveu, sem precisar apertar o botão BOOT. Gravar leva cerca de 1 minuto.
- Ao reiniciar pelo botão EN, a serial mostra várias linhas `rst:ets` antes do boot normal. Não atrapalhou.
- O firmware não imprime na serial os comandos que chegam pelo Wi-Fi, só os digitados no monitor.

**Ficou para a Fase 1:** corrente do motor de tração, lanternas, chave liga/desliga, saída do power bank, tensão com a bateria cheia.

**Próximo passo**
- Comprar o cabo da câmera 15→22 pinos.
- Fase 1: ligar ESP32 e pontes H aos motores e dirigir com as rodas no ar.

**Mídia:**
- [midia/2026-11-30_pagina-no-celular-esp32-real.png](midia/2026-11-30_pagina-no-celular-esp32-real.png) — a página de controle servida pelo ESP32 de verdade, aberta no celular.
- [midia/2026-11-30_pagina-andando-esp32-real.png](midia/2026-11-30_pagina-andando-esp32-real.png) — segurando "frente": o ESP32 respondeu e o estado virou "andando".

---

## 2026-11-30 — Carrinho aberto, fios identificados

**Fase:** 0 — Bancada

**IA que ajudou:** Claude Fable 5.2 — registrou na documentação a identificação dos fios feita pelo autor.

**O que foi feito**
- Carrinho aberto, com a placa original ainda no lugar.
- Fios identificados: motor de direção = amarelo e azul; bateria = vermelho e preto grossos; motor de tração = vermelho e preto finos, que seguem dentro de uma capa preta; lanternas = vermelho e preto com conector branco, que estava solto da placa.
- Placa original retirada do chassi (ainda com os fios soldados) e fotografada. É uma RS-2012J de 2,4 GHz, com data 2024.01.15 impressa.
- As marcações da placa confirmam os fios: F/B na tração, L (amarelo) e R (azul) na direção, V+ no vermelho grosso e V− no preto grosso, L+ no vermelho das lanternas (L− no preto).
- Tabela de fiação real preenchida em [docs/ligacoes.md](docs/ligacoes.md).

**O que aprendi / o que deu errado**
- Há dois pares vermelho e preto além do das lanternas: o que diferencia bateria de tração é a espessura do fio.
- O motor de direção tem um capacitor soldado nos terminais.
- A chave liga/desliga do carrinho é soldada na placa original. Tirando a placa, a chave vai junto: vai ser preciso reaproveitar essa ou colocar outra.

**Próximo passo**
- Conferir com multímetro a polaridade da bateria (a placa indica vermelho = +).
- Resolver a chave liga/desliga.
- Gravar o firmware em um ESP32 solto e abrir a página de controle no celular.

**Mídia:**
- [midia/2026-11-30_placa-original-e-fios.jpg](midia/2026-11-30_placa-original-e-fios.jpg) — a placa original e os fios, ainda no chassi.
- [midia/2026-11-30_placa-original-solda.jpg](midia/2026-11-30_placa-original-solda.jpg) — a placa de perto, com as marcações V+, F, B e R.
- [midia/2026-11-30_placa-original-fora-do-chassi.jpg](midia/2026-11-30_placa-original-fora-do-chassi.jpg) — a placa fora do chassi e o motor de direção (verde) com os fios amarelo e azul.

---

## 2026-11-30 — As peças chegaram e o projeto ganhou estrutura

**Fase:** 0 — Bancada

**IA que ajudou:** Claude Fable 5.2 — estruturou o repositório, escreveu a documentação, o firmware inicial e a simulação, a partir das peças e das decisões do autor.

**O que foi feito**
- Chegaram todas as peças que faltavam. Lista completa em [docs/componentes.md](docs/componentes.md).
- Projeto batizado de **Vigilante**.
- Criado este repositório com a documentação: arquitetura, lista de peças, pinagem, fases, decisões e pendências.
- Escrito o primeiro firmware do ESP32 (Fase 1): o ESP32 cria um Wi-Fi, serve uma página de controle para o celular e aciona os dois motores, parando sozinho se ficar 0,4 s sem comando.
- A lógica do firmware foi conferida em uma simulação no computador (28 checagens, todas passando: parada de segurança, rampa, ré, direção, comandos inválidos) e a página de controle foi aberta em um navegador com tela de celular. **Ainda não foi compilado para o ESP32 de verdade nem testado no carrinho.**
- Definida a regra de transparência: toda mudança registra qual modelo de IA ajudou.
- Preparado o bot de relações públicas: um guia de publicação ([docs/para-o-bot.md](docs/para-o-bot.md)) e o prompt que dá a ele essa função ([docs/prompt-do-bot.md](docs/prompt-do-bot.md)). O bot ainda não foi configurado.
- Definido o caminho: começar só com o ESP32 dirigindo o carrinho pelo celular. A Radxa e a câmera entram depois.

**O que aprendi / o que deu errado**
- O ESC de 30 A provavelmente não serve para a bateria original do carrinho (uma única célula de 3,7 V). Esse tipo de ESC costuma pedir tensão maior. A tração vai começar com a ponte H DRV8833, que funciona a partir de 2,7 V. O ESC fica na reserva.
- A Radxa Zero 3E usa conector de câmera de 22 pinos. O cabo "padrão Raspberry Pi" é de 15 pinos. Falta conferir qual cabo veio com a câmera.
- A direção do carrinho é um motor comum, não um servo: só esquerda, centro e direita. Decisão: manter assim e evoluir depois.

**Próximo passo**
- Fotografar o carrinho e a placa original antes de mexer.
- Desmontar e identificar os fios: motor de tração, motor de direção, bateria, chave e farol.
- Gravar o firmware em um ESP32 solto e abrir a página de controle no celular.

**Mídia:** [midia/2026-11-30_pagina-de-controle-simulada.png](midia/2026-11-30_pagina-de-controle-simulada.png) — a página de controle, capturada em um navegador simulando celular (não é foto do carrinho). Ainda sem fotos reais.

---

## Novembro de 2026 — Antes do repositório

Resumo do que aconteceu antes de existir este diário.

- **A compra:** comprado no AliExpress um buggy off-road de controle remoto Oike, escala 1:16. A ideia: colocar uma câmera e fazer o carrinho andar sozinho, podendo também ser controlado pelo celular.
- **Escolha do computador de bordo:** o plano era um Raspberry Pi, mas o Pi Zero 2 W estava caro no Brasil (cerca de R$ 800) e difícil de achar. Depois de cogitar até um celular Android como computador embarcado, a escolha foi uma **Radxa Zero 3E** de 1 GB, por cerca de R$ 380 com frete e impostos.
- **Decisão de arquitetura:** embarcar toda a eletrônica no próprio carrinho, em vez de deixar um computador fixo comandando o controle remoto original.
- **22/11:** o carrinho chegou. É menor do que o esperado, mas a carcaça é boa e cabe a eletrônica. A bateria original é uma pilha recarregável 14500 de 3,7 V e 500 mAh. O conector solto na placa original é o do farol, que acende pelo controle.
- **22/11:** definidos a câmera (OV5647, lente de 160°, com visão noturna) e um power bank para alimentar a eletrônica separada dos motores.
