# Arquitetura

## O princípio: dois cérebros

| | ESP32 — os reflexos | Radxa Zero 3E — o cérebro |
|---|---|---|
| **Faz** | Aciona os motores, lê ultrassom e IMU, para o carrinho se algo der errado | Câmera, Wi-Fi, acesso remoto, visão, decisões |
| **Jeito de ser** | Liga na hora, nunca trava, responde em milissegundos | Linux: poderoso, mas demora para ligar e pode travar |
| **Entra na** | Fase 0 | Fase 3 |

A Radxa decide **para onde ir**. O ESP32 decide **se é seguro obedecer**.

Essa divisão é o que permite começar simples: nas Fases 1 e 2 o carrinho funciona só com o ESP32. A Radxa entra depois, sem jogar nada fora.

```mermaid
flowchart TB
    subgraph Fora["Fora do carrinho"]
        Cel["Celular / computador"]
    end
    subgraph Carrinho
        Radxa["Radxa Zero 3E (Linux)"]
        WiFi["Wi-Fi USB"]
        Cam["Câmera OV5647"]
        ESP["ESP32"]
        PH1["DRV8833 nº1"]
        PH2["DRV8833 nº2"]
        MT["Motor de tração"]
        MD["Motor de direção"]
        US["Ultrassom HC-SR04P"]
        IMU["IMU BMI160"]
        PB["Power bank 5 V"]
        Bat["Bateria 14500 3,7 V"]
    end
    Cel -. "Wi-Fi" .-> WiFi --> Radxa
    Cam --> Radxa
    Radxa -- "serial: comandos de texto" --> ESP
    US --> ESP
    IMU --> ESP
    ESP --> PH1 --> MT
    ESP --> PH2 --> MD
    PB -- "5 V" --> Radxa
    Radxa -- "5 V" --> ESP
    Bat -- "3,7 V" --> PH1
    Bat -- "3,7 V" --> PH2
```

Nas Fases 1 e 2 a Radxa ainda não existe no carrinho: o celular fala direto com o ESP32, que cria o próprio Wi-Fi.

## Regra de ouro: parada de segurança (failsafe)

**Se o ESP32 ficar 0,4 s sem receber comando, ele para os motores.** Não importa quem estava mandando (celular ou Radxa) nem por que parou de mandar (Wi-Fi caiu, programa travou, bateria do celular acabou).

Consequência prática: quem pilota precisa repetir o comando várias vezes por segundo. Silêncio significa "pare".

Essa regra vale para todas as fases e nunca deve ser removida.

## Protocolo de comandos (versão 0)

Texto simples, uma linha por comando, 115200 baud. Dá para digitar à mão no monitor serial, o que facilita muito achar defeito.

| Comando | Significado | Exemplo |
|---|---|---|
| `M <tração> <direção>` | Tração de -100 a 100 (%). Direção: -1 esquerda, 0 centro, 1 direita | `M 60 0` anda para frente a 60% |
| `P` | Para tudo | `P` |
| `T` | Teste de bancada: frente, ré, esquerda, direita (rodas no ar!) | `T` |
| `?` | Mostra o estado | responde `S tracao=0 direcao=0 parado=1 celulares=0` |

Respostas: `OK`, `ERRO ...` ou a linha de estado `S ...`.

O mesmo comando existe pela página web: `GET /cmd?t=<tração>&d=<direção>`. Na Fase 3 a Radxa usa exatamente o mesmo protocolo pela serial.

## Energia: duas fontes separadas

| Fonte | Alimenta | Por quê |
|---|---|---|
| Bateria original 14500 (3,7 V, 500 mAh) | Só os motores, pelas pontes H | Motor gera ruído e quedas de tensão |
| Power bank (5 V, 5000 mAh) | Só a eletrônica: ESP32, Radxa, Wi-Fi, câmera | Eletrônica precisa de tensão limpa e estável |

Os dois negativos (GND) ficam ligados juntos. Sem isso, os sinais entre ESP32 e pontes H não funcionam.

Fiação completa em [ligacoes.md](ligacoes.md).

## O que roda onde, por fase

| Fase | ESP32 | Radxa | Quem pilota |
|---|---|---|---|
| 1 | Wi-Fi próprio, página de controle, motores, failsafe | — | Celular, direto no ESP32 |
| 2 | + ultrassom, IMU, bateria, modo passeio | — | Celular ou o próprio ESP32 |
| 3 | Recebe comandos pela serial | Linux, Wi-Fi, envia comandos | Radxa (via SSH) |
| 4 | igual | + câmera e página com vídeo | Celular, pela Radxa |
| 5 | igual | + acesso remoto pela internet | De qualquer lugar |
| 6 | igual | + visão e rondas | A própria Radxa |

## Limites conhecidos

- **Radxa com 1 GB de RAM:** dá para vídeo ao vivo e visão simples (movimento, cores, marcadores). IA pesada tem que rodar fora do carrinho, em outro computador, recebendo o vídeo pela rede.
- **Bateria dos motores com 500 mAh:** autonomia curta. Bom para aprender; uma ronda de verdade vai pedir bateria maior.
- **Carrinho 1:16 de brinquedo:** rodas pequenas. Grama alta e terra solta podem ser demais para ele.

Esses limites são aceitos de propósito: o objetivo agora é aprender com o que já está em mãos.
