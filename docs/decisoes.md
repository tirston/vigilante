# Decisões

O que foi decidido, por quê, e quando vale a pena rever. Decisão nova entra no fim, com o próximo número. Decisão que mudou não é apagada: ganha uma nota "substituída por D-0XX".

---

## D-001 — É um hobby: simples primeiro
**Data:** 22/11/2026

**Decisão:** o projeto é um hobby. Cada passo usa a solução mais simples que funciona, com as peças que já estão em mãos.

**Por quê:** o que mata projeto de robô é tentar fazer tudo de uma vez. Um carrinho que anda mal hoje ensina mais do que um projeto perfeito no papel.

**Rever quando:** nunca. É o princípio do projeto.

---

## D-002 — Eletrônica toda embarcada no carrinho
**Data:** novembro de 2026

**Decisão:** o computador vai dentro do carrinho. A alternativa descartada era deixar um computador fixo na casa, comandando o controle remoto original.

**Por quê:** embarcado, o carrinho não depende do alcance do rádio original e pode usar câmera e sensores próprios.

---

## D-003 — Radxa Zero 3E como computador de bordo
**Data:** novembro de 2026

**Decisão:** usar uma Radxa Zero 3E (1 GB) no lugar de um Raspberry Pi.

**Por quê:** o Raspberry Pi Zero 2 W estava em torno de R$ 800 no Brasil e difícil de achar. A Radxa saiu por cerca de R$ 380 com frete e impostos, tem o mesmo formato, conector de câmera e GPIO.

**Custo da escolha:** menos tutoriais e menos suporte pronto do que um Raspberry Pi; não tem Wi-Fi embutido (por isso o adaptador USB).

---

## D-004 — Dois cérebros: ESP32 nos reflexos, Radxa nas decisões
**Data:** 30/11/2026

**Decisão:** o ESP32 aciona motores, lê sensores e garante a parada de segurança. A Radxa cuida de câmera, rede e decisões, e manda comandos de texto para o ESP32.

**Por quê:** Linux demora para ligar e pode travar; um microcontrolador não. Separar também permite começar só com o ESP32 e acrescentar a Radxa depois, sem refazer nada.

---

## D-005 — Começar só com o ESP32
**Data:** 30/11/2026

**Decisão:** as Fases 1 e 2 usam só o ESP32. A Radxa e a câmera entram a partir da Fase 3.

**Por quê:** é o caminho mais curto até ver o carrinho andando com a nossa eletrônica. A parte de Linux (driver de Wi-Fi, câmera) é a mais incerta e fica para quando a base estiver sólida.

---

## D-006 — Tração com DRV8833; o ESC de 30 A fica na reserva
**Data:** 30/11/2026

**Decisão:** o motor de tração é acionado por um DRV8833 com os dois canais em paralelo, alimentado pela bateria original (14500, 3,7 V).

**Por quê:** ESCs brushed desse tipo costumam ser feitos para baterias de 2 células ou mais, e a bateria original tem uma só. O DRV8833 funciona de 2,7 a 10,8 V e, em paralelo, entrega cerca de 3 A.

**Risco:** se o motor de tração travado puxar muito mais que 3 A, a ponte vai se proteger e desligar. Medir na Fase 0.

**Rever quando:** a faixa de tensão do ESC for conferida na etiqueta; ou quando a bateria for trocada por uma maior.

---

## D-007 — Direção com o motor original: esquerda, centro, direita
**Data:** 30/11/2026

**Decisão:** manter o motor DC original da direção, sem servo.

**Por quê:** já está montado e funciona. Direção proporcional exigiria adaptar um servo ao mecanismo.

**Rever quando:** a navegação autônoma (Fase 6) precisar de curvas mais finas.

---

## D-008 — Duas fontes de energia separadas
**Data:** 22/11/2026

**Decisão:** a bateria original alimenta só os motores. Um power bank de 5 V alimenta só a eletrônica. Os negativos ficam ligados juntos.

**Por quê:** motor arrancando derruba a tensão e gera ruído; isso reinicia microcontrolador e corrompe cartão de memória. Com fontes separadas o problema não existe.

---

## D-009 — PlatformIO + Arduino no ESP32
**Data:** 30/11/2026

**Decisão:** firmware em C++ com o framework Arduino, compilado pelo PlatformIO.

**Por quê:** um comando compila e grava, funciona igual em qualquer computador e as configurações ficam dentro do repositório.

---

## D-010 — Comandos em texto simples
**Data:** 30/11/2026

**Decisão:** o ESP32 recebe comandos de texto, uma linha por comando (`M 60 0`, `P`, `?`), pela serial e pela página web.

**Por quê:** dá para testar digitando à mão. Eficiência não é problema nessa escala.

---

## D-011 — Parada de segurança sempre ligada
**Data:** 30/11/2026

**Decisão:** sem comando novo por 0,4 s, o ESP32 para os motores. Vale em todas as fases.

**Por quê:** um carrinho autônomo que perde o controle e continua andando é o pior defeito possível.

---

## D-012 — Tudo documentado em português, com diário de bordo
**Data:** 30/11/2026

**Decisão:** a documentação é em português. Toda sessão de trabalho vira uma entrada no `DIARIO.md` e um commit.

**Por quê:** a evolução do projeto é publicada por um bot que lê este repositório. O que não está escrito aqui, ele não tem como contar.

---

## D-013 — Sempre registrar qual IA ajudou
**Data:** 30/11/2026

**Decisão:** toda mudança feita com ajuda de IA registra o modelo usado: no campo "IA que ajudou" da entrada do diário e na mensagem do commit.

**Por quê:** transparência, e porque comparar o que cada modelo consegue fazer faz parte da graça do projeto.

**Primeiro registro:** a estrutura do repositório, a documentação e o firmware inicial foram escritos com o Claude Fable 5.2.

---

## D-014 — O conector da bateria é a chave liga/desliga
**Data:** 30/11/2026

**Decisão:** por enquanto não há chave. A bateria dos motores liga e desliga pelo próprio conector dela. Uma chave (gangorra mini KCD11 ou alavanca mini) entra no fio + quando for comprada.

**Por quê:** a chave original (SW1) saiu junto com a placa original. Puxar o conector corta a energia na hora, sem peça nova. Ligar tudo direto, sem nenhum jeito de cortar, foi descartado: sem corte rápido não dá para reagir se algo esquentar, e a célula de lítio descarregaria até estragar.

---

## D-015 — EEP do DRV8833 ligado no 3V3 do ESP32
**Data:** 30/11/2026

**Decisão:** o pino EEP (sleep) de cada DRV8833 vai no 3V3 do ESP32.

**Por quê:** medido com multímetro no módulo usado (SKU GR-S0147-0): entre EEP e VCC não há resistor (o valor só sobe devagar, como capacitor carregando). Sem nada ligado, o EEP fica solto e a ponte dorme.

---

## D-016 — PWM_MINIMO = 200
**Data:** 30/11/2026

**Decisão:** `PWM_MINIMO` passou de 90 para 200 (de 255).

**Por quê:** com um canal do DRV8833, a roda de tração no ar só saía do lugar a partir de cerca de 70% no slider (duty de ~205). Abaixo disso o motor só chiava. Com 200, o 30% do slider já arranca.

---

## D-017 — Tração fraca: primeiro o paralelo, depois (talvez) ESC + 2S
**Data:** 30/11/2026

**Decisão:** montar a tração com os dois canais do DRV8833 em paralelo, como planejado. Só se continuar fraca, avaliar o ESC de 30 A com bateria LiPo 2S (7,4 V) e limite de potência no firmware.

**Por quê:** com um canal só, o carrinho andou pelo celular mas não conseguiu andar no tapete. Com a placa original, a mesma bateria andava bem no tapete, então o gargalo provável é a perda dentro do driver, não a bateria. O paralelo divide essa perda pela metade e custa só um módulo. Bateria de 9 V foi descartada: não entrega a corrente de arrancada e é mais que o dobro da tensão do motor.

---

## D-018 — Direção também com os dois canais em paralelo
**Data:** 30/11/2026

**Decisão:** o DRV8833 nº2 (direção) também usa os dois canais em paralelo, com as mesmas 4 pontes do nº1 (IN1↔IN3, IN2↔IN4, OUT1↔OUT3, OUT2↔OUT4). `DIRECAO_FORCA_SEGURAR` foi para 255 (força total enquanto vira).

**Por quê:** com um canal e força de segurar 150, a roda virava bem menos do que com a placa original. Virada na mão, ela vai bem mais longe: falta força ao motor para vencer a mola. Os canais livres do nº2 estavam sobrando (o farol fica para depois).

---

## D-019 — Sem capacitor no motor de tração, por enquanto
**Data:** 30/11/2026

**Decisão:** o autor decidiu não colocar capacitor no motor de tração agora.

**Por quê:** o reset do ESP32 aconteceu só nos primeiros testes e não se repetiu em cerca de 10 testes seguintes. Se voltar a acontecer, o capacitor de 100 nF nos terminais do motor é a primeira coisa a tentar.
