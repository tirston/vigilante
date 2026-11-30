# Roadmap

Sete fases pequenas. Cada uma termina em algo que **funciona e dá para mostrar**. Só passa para a próxima quando o "pronto quando" for verdade.

Situação atual: **Fase 1** (Fase 0 concluída em 30/11/2026).

---

## Fase 0 — Bancada

**Objetivo:** conhecer o carrinho por dentro e provar que o ESP32 grava.

**Precisa de:** carrinho, um ESP32, cabo USB, computador, multímetro (se tiver).

1. Fotografar o carrinho inteiro e a placa original antes de mexer.
2. Desmontar e identificar os fios: motor de tração, motor de direção, bateria, chave, farol. Anotar as cores em [ligacoes.md](ligacoes.md).
3. Medir a tensão da bateria carregada (esperado: perto de 4,2 V).
4. Se o multímetro tiver escala de 10 A: medir a corrente do motor de tração com a roda livre e com a roda travada.
5. Instalar o PlatformIO e gravar o firmware em um ESP32 solto, sem nada ligado.
6. Entrar no Wi-Fi "Vigilante" pelo celular e abrir `http://192.168.4.1`.
7. Conferir os itens de [pendencias.md](pendencias.md) que dá para resolver só olhando (cabo da câmera, etiqueta do ESC).

**Pronto quando:** os fios estão identificados e anotados, e a página de controle abre no celular.

**Concluída em 30/11/2026.** Itens que não bloqueavam e passaram para a Fase 1: corrente do motor de tração, lanternas, chave liga/desliga, saída do power bank, tensão com a bateria cheia. Passo a passo da gravação em [gravacao-linux.md](gravacao-linux.md).

**Dá uma publicação:** o carrinho aberto, antes e depois; a página de controle no celular.

---

## Fase 1 — Obedece ao celular

**Objetivo:** dirigir o carrinho pelo celular usando a nossa eletrônica no lugar da placa original.

**Precisa de:** ESP32 + adaptador de bornes, 2× DRV8833, jumpers, power bank, placa de fibra de carbono.

1. Retirar a placa original (guardar).
2. Fixar o ESP32 (no adaptador de bornes) e as duas pontes H na placa de fibra de carbono.
3. Fazer a fiação de [ligacoes.md](ligacoes.md).
4. Com as rodas no ar, mandar `T` pelo monitor serial: frente, ré, esquerda, direita. Se algo sair invertido, ajustar em `config.h`.
5. Alimentar o ESP32 pelo power bank e dirigir pelo celular.
6. Testar a parada de segurança: com o carrinho andando, desligar o Wi-Fi do celular. Ele tem que parar em menos de 1 segundo.

**Pronto quando:** dá uma volta na sala comandado pelo celular e para sozinho quando o sinal some.

**Dá uma publicação:** primeiro vídeo do carrinho andando pelo celular.

---

## Fase 2 — Reflexos

**Objetivo:** o carrinho se protege sozinho.

**Precisa de:** HC-SR04P, um BMI160, dois resistores de 100 kΩ.

1. Ultrassom na frente: obstáculo a menos de 25 cm corta a tração para frente (a ré continua liberada).
2. Modo passeio: anda; achou obstáculo, dá ré, vira e segue.
3. Medir a bateria dos motores e avisar na página quando estiver fraca.
4. IMU: detectar capotagem ou inclinação exagerada e desligar os motores.

**Pronto quando:** anda 2 minutos sozinho em um cômodo sem bater.

**Dá uma publicação:** vídeo do carrinho desviando sozinho.

---

## Fase 3 — Cérebro a bordo

**Objetivo:** a Radxa entra no carrinho e passa a mandar no ESP32.

**Precisa de:** Radxa Zero 3E, microSD, Wi-Fi USB, cabo USB-C→USB-A.

1. Gravar o sistema no microSD, primeiro boot, acesso por SSH.
2. Fazer o Wi-Fi USB funcionar.
3. Alimentar a Radxa pelo power bank e o ESP32 pelos 5 V da Radxa.
4. Ligar a serial entre Radxa e ESP32 (opções em [ligacoes.md](ligacoes.md)).
5. Um programa mínimo em Python que envia comandos `M` e `P`.

**Pronto quando:** um comando digitado por SSH mexe o carrinho, e encerrar o programa faz o carrinho parar sozinho.

**Dá uma publicação:** o carrinho agora carrega um computador com Linux.

---

## Fase 4 — Olhos

**Objetivo:** ver o que o carrinho vê.

**Precisa de:** câmera OV5647 e o cabo certo (22 pinos do lado da Radxa).

1. Câmera funcionando no Linux.
2. Vídeo ao vivo no celular.
3. Página de controle servida pela Radxa, com o vídeo junto.
4. Medir o atraso do vídeo e o consumo total (quanto tempo o power bank dura).

**Pronto quando:** dá para dirigir olhando só para o vídeo, sem ver o carrinho.

**Dá uma publicação:** vídeo em primeira pessoa, do ponto de vista do carrinho.

---

## Fase 5 — A distância

**Objetivo:** pilotar pela internet, com o carrinho no lote.

1. Carrinho no Wi-Fi do local.
2. Acesso remoto seguro (VPN tipo Tailscale ou túnel), sem abrir portas no roteador.
3. Medir o alcance do Wi-Fi no terreno e a autonomia real.
4. Um lugar fixo para o carrinho ficar e ser recarregado.

**Pronto quando:** dá para dirigir o carrinho estando em outra cidade.

**Dá uma publicação:** pilotando o carrinho a quilômetros de distância.

---

## Fase 6 — Decide sozinho

**Objetivo:** o Vigilante faz jus ao nome.

1. Ronda programada: sai, percorre um trajeto e volta.
2. Detectar movimento ou pessoa na imagem.
3. Mandar foto e alerta (Telegram, por exemplo).
4. Voltar sozinho para a base.

**Pronto quando:** faz uma ronda completa sem ninguém pilotar.

**Dá uma publicação:** a primeira ronda autônoma.

---

## Ideias para depois

- Controle de PS5 por Bluetooth.
- Farol comandado pelo ESP32 (os canais livres da segunda ponte H).
- Bateria maior (2S) com o ESC de 30 A.
- Recarga automática na base.
- GPS.
- Visão pesada rodando fora do carrinho, em outro computador.
- Um chassi maior, se o terreno pedir.
