# Instruções para IAs que trabalham neste repositório

Vale para qualquer assistente de IA (Claude, Codex, Grok, Gemini ou outro) que for ler ou alterar este projeto.

## O projeto em uma frase

Vigilante: um carrinho de controle remoto 1:16 adaptado com ESP32 e Radxa Zero 3E para andar e decidir sozinho. É um hobby. Comece pelo [README.md](README.md).

## Princípios

1. **Simples primeiro.** Use a solução mais simples que funciona com as peças de [docs/componentes.md](docs/componentes.md). Não acrescente biblioteca, peça ou camada sem necessidade.
2. **Uma fase de cada vez.** Siga [docs/roadmap.md](docs/roadmap.md). Não adiante trabalho de fases futuras.
3. **A parada de segurança é intocável.** Sem comando por `FAILSAFE_MS`, o ESP32 para os motores. Nenhuma mudança pode remover ou contornar isso.
4. **Não invente fatos de hardware.** Se não sabe um pino, uma tensão ou uma corrente, registre a dúvida em [docs/pendencias.md](docs/pendencias.md) em vez de chutar.
5. **Tudo em português**, inclusive nomes de variáveis e comentários no código.

## Ao terminar qualquer mudança

Faça sempre, nesta ordem:

1. **Mexeu no firmware? Rode a simulação:** `./firmware/esp32/simulacao/rodar.sh`. Se criar comportamento novo, acrescente uma checagem em `simulacao/teste.cpp`.
2. **Documentação junto com o código.** Mudou pino? Atualize `docs/ligacoes.md` e `firmware/esp32/include/pinos.h` juntos. Mudou o plano? Atualize `docs/roadmap.md`. Tomou uma decisão? Acrescente em `docs/decisoes.md`. Resolveu uma dúvida? Marque em `docs/pendencias.md`.
3. **Entrada no `DIARIO.md`**, no topo, seguindo o modelo que está lá. Só fatos. Diga claramente o que foi testado em hardware e o que não foi.
4. **Registre qual IA ajudou.** Obrigatório:
   - no campo **"IA que ajudou"** da entrada do diário: nome e versão do modelo e o que ele fez (exemplo: `Claude Fable 5.2 — escreveu o firmware da Fase 2`);
   - na mensagem do commit, em uma linha final `Co-Authored-By: <nome e versão do modelo> <email>`.

   Se você é uma IA, escreva o seu próprio nome e versão exatos. Não copie o nome do modelo de uma entrada anterior. Se não souber a sua versão, pergunte ao usuário.
5. **Atualize a tabela Status do `README.md`** se a fase, a situação ou o próximo passo mudaram.
6. **Commit** com mensagem começando pela área: `fase1:`, `firmware:`, `radxa:`, `docs:`, `diario:`.

## O que nunca vai para o repositório

- Senhas, chaves e tokens (use `firmware/esp32/include/segredos.h`, que está no `.gitignore`).
- Localização do lote, nomes de pessoas, endereços IP públicos.
- Vídeos grandes (publique fora e coloque o link no diário).

## Mapa rápido

| Caminho | O que é |
|---|---|
| `DIARIO.md` | Diário de bordo: fonte das publicações |
| `docs/` | Arquitetura, peças, fiação, fases, decisões, pendências |
| `firmware/esp32/` | Firmware do ESP32 (PlatformIO + Arduino). Compilar: `pio run`. Simular: `simulacao/rodar.sh` |
| `radxa/` | Código da Radxa (a partir da Fase 3) |
| `midia/` | Fotos e vídeos curtos |
