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
