#!/usr/bin/env bash
# Testa a lógica do firmware no computador, sem ESP32 e sem carrinho.
# Precisa só de g++. Uso:  ./rodar.sh
set -e
cd "$(dirname "$0")"
g++ -std=gnu++17 -Wall -Wextra -I stubs -I ../include -I ../src teste.cpp -o teste
./teste
