# Vigilante

Um carrinho de controle remoto barato (Oike 1:16) adaptado com eletrônica embarcada para **andar e tomar decisões sozinho em um lote, a distância**.

É um hobby. A regra é começar bem simples, evoluir uma fase de cada vez e registrar tudo aqui.

## Status

| | |
|---|---|
| **Fase atual** | Fase 1 — Obedece ao celular |
| **Última atualização** | 30/11/2026 |
| **Onde estamos** | O carrinho anda comandado pelo celular e para sozinho sem comando. As duas pontes H estão com os canais em paralelo: a força melhorou bastante, mas ainda está fraco no tapete (testado com a bateria descarregada). |
| **Próximo passo** | Testar com a bateria cheia, pôr capacitor no motor de tração e fazer a volta na sala |

A história completa, dia a dia, está no [DIARIO.md](DIARIO.md).

## A ideia em 30 segundos

O carrinho tem dois "cérebros", cada um fazendo o que sabe fazer melhor:

```mermaid
flowchart LR
    Cel["Celular"] -. "Wi-Fi" .-> Radxa
    subgraph Carrinho
        Radxa["Radxa Zero 3E<br/>cérebro: câmera, rede, decisões"]
        ESP["ESP32<br/>reflexos: motores, sensores, parada de segurança"]
        Cam["Câmera"] --> Radxa
        Radxa -- "serial" --> ESP
        Sens["Ultrassom + IMU"] --> ESP
        ESP --> Tracao["Motor de tração"]
        ESP --> Direcao["Motor de direção"]
    end
```

- **ESP32** — cuida dos motores e dos sensores, e para o carrinho sozinho se ficar sem comando. Entra primeiro.
- **Radxa Zero 3E** — um mini computador com Linux: câmera, internet e as decisões. Entra depois, quando o básico já estiver andando.

Detalhes em [docs/arquitetura.md](docs/arquitetura.md).

## Fases

Cada fase tem um critério simples de "pronto". Só passa para a próxima quando a atual funciona.

| Fase | Nome | Pronto quando... | Situação |
|---|---|---|---|
| 0 | Bancada | sei qual fio é de qual motor e o ESP32 grava | **concluída** |
| 1 | Obedece ao celular | dirijo o carrinho pelo celular, sem a placa original | **em andamento** |
| 2 | Reflexos | ele para sozinho antes de bater | a fazer |
| 3 | Cérebro a bordo | a Radxa manda no ESP32 | a fazer |
| 4 | Olhos | dirijo vendo só a câmera | a fazer |
| 5 | A distância | dirijo estando em outra cidade | a fazer |
| 6 | Decide sozinho | faz uma ronda e volta sem ninguém pilotar | a fazer |

Passo a passo de cada fase em [docs/roadmap.md](docs/roadmap.md).

## Começar (Fases 0 e 1)

1. Instale o [PlatformIO](https://platformio.org/install) (extensão do VS Code ou linha de comando).
2. Ligue um ESP32 no computador pelo USB e grave o firmware:
   ```bash
   cd firmware/esp32
   pio run -t upload
   pio device monitor
   ```
3. No celular, entre no Wi-Fi **Vigilante** (senha `vigilante123`) e abra `http://192.168.4.1`.
4. Monte a fiação seguindo [docs/ligacoes.md](docs/ligacoes.md).
5. Com as **rodas no ar**, mande `T` pelo monitor serial: o carrinho testa frente, ré, esquerda e direita.

Mais detalhes em [firmware/esp32/README.md](firmware/esp32/README.md).

## Mapa do repositório

| Caminho | O que tem |
|---|---|
| [DIARIO.md](DIARIO.md) | Diário de bordo: o que foi feito em cada sessão, o que deu errado, o que vem depois |
| [docs/roadmap.md](docs/roadmap.md) | As fases, com passos e critério de pronto |
| [docs/arquitetura.md](docs/arquitetura.md) | Quem faz o quê, energia, protocolo de comandos |
| [docs/componentes.md](docs/componentes.md) | Lista de peças e o papel de cada uma |
| [docs/ligacoes.md](docs/ligacoes.md) | Pinagem e fiação |
| [docs/decisoes.md](docs/decisoes.md) | Decisões tomadas e o porquê |
| [docs/pontes-h.md](docs/pontes-h.md) | Pontes H: L298N de antigamente, DRV8833 de hoje e por que usar em paralelo |
| [docs/pendencias.md](docs/pendencias.md) | Dúvidas e riscos a conferir na bancada |
| [docs/gravacao-linux.md](docs/gravacao-linux.md) | Passo a passo real da primeira gravação do ESP32 no Linux |
| [docs/para-o-bot.md](docs/para-o-bot.md) | Guia para o bot que publica a evolução do projeto |
| [docs/prompt-do-bot.md](docs/prompt-do-bot.md) | O prompt colado no bot para ele virar o relações públicas |
| [AGENTS.md](AGENTS.md) | Regras para qualquer IA que for mexer no projeto |
| [firmware/esp32/](firmware/esp32/) | Código do ESP32 (PlatformIO + Arduino) e a simulação que testa a lógica no computador |
| [radxa/](radxa/) | Código e configuração da Radxa (a partir da Fase 3) |
| [midia/](midia/) | Fotos e vídeos curtos |

## Feito com ajuda de IA

A estrutura deste repositório, a documentação e o firmware inicial foram escritos com o **Claude Fable 5.2** (Anthropic), a partir das peças, ideias e decisões do autor.

Regra do projeto: **toda mudança registra qual modelo de IA ajudou**, na entrada do [DIARIO.md](DIARIO.md) e na mensagem do commit. As instruções para qualquer IA que trabalhe aqui estão em [AGENTS.md](AGENTS.md).

## Como a evolução é registrada

- Toda sessão de trabalho termina com uma entrada nova no [DIARIO.md](DIARIO.md) e um commit.
- A tabela de **Status** acima sempre reflete a fase atual.
- Cada entrada do diário diz qual IA ajudou (ou "nenhuma").
- Mensagens de commit começam com a área: `fase1:`, `docs:`, `diario:`, `firmware:`, `radxa:`.

As publicações sobre o projeto são escritas a partir daqui: o que não está no diário ou nos commits, não aconteceu.
