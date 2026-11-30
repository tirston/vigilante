// Vigilante — ajustes do firmware. É aqui que se mexe na bancada.
#pragma once

// --- Wi-Fi criado pelo próprio ESP32 (Fase 1) ---
// Para usar nome/senha próprios sem publicar no GitHub, crie include/segredos.h
// (ele está no .gitignore) definindo WIFI_NOME e WIFI_SENHA.
#if __has_include("segredos.h")
#include "segredos.h"
#endif
#ifndef WIFI_NOME
#define WIFI_NOME "Vigilante"
#endif
#ifndef WIFI_SENHA
#define WIFI_SENHA "vigilante123"  // mínimo de 8 caracteres
#endif

// --- Segurança ---
// Sem comando novo por este tempo, o carrinho para sozinho.
#define FAILSAFE_MS 400

// --- Tração ---
#define INVERTER_TRACAO 0     // troque para 1 se "frente" andar para trás
#define PWM_MINIMO 200        // 0..255: abaixo disso o motor só zumbe e não gira (medido na Fase 1: ~205 com roda no ar)
#define RAMPA_PASSO 10        // % de força somados a cada passo (suaviza a arrancada)
#define RAMPA_INTERVALO_MS 10 // tempo entre passos da rampa

// --- Direção (motor DC: esquerda / centro / direita) ---
#define INVERTER_DIRECAO 0        // troque para 1 se "direita" virar para a esquerda
#define DIRECAO_PULSO_MS 150      // força total só no começo, para chegar no batente
#define DIRECAO_FORCA_SEGURAR 255 // 0..255: força para segurar a roda virada. Com 150 (Fase 1) virava pouco; testando 255
