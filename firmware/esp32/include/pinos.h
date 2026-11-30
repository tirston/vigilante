// Vigilante — mapa de pinos do ESP32
// Fonte da verdade da fiação: docs/ligacoes.md (mantenha os dois iguais).
#pragma once

// --- Fase 1: motores (2x DRV8833) ---
#define PINO_TRACAO_A   25  // DRV8833 nº1: IN1 + IN3 (canais em paralelo)
#define PINO_TRACAO_B   26  // DRV8833 nº1: IN2 + IN4
#define PINO_DIRECAO_A  32  // DRV8833 nº2: IN1
#define PINO_DIRECAO_B  33  // DRV8833 nº2: IN2
#define PINO_LED         2  // LED da própria placa (se tiver)

// --- Reservados para as próximas fases (ainda não usados no código) ---
#define PINO_ULTRASSOM_TRIG 18  // Fase 2: HC-SR04P
#define PINO_ULTRASSOM_ECHO 19  // Fase 2: HC-SR04P
#define PINO_I2C_SDA        21  // Fase 2: BMI160
#define PINO_I2C_SCL        22  // Fase 2: BMI160
#define PINO_BATERIA_ADC    34  // Fase 2: divisor 100k/100k na bateria dos motores
#define PINO_SERIAL_RX      16  // Fase 3: recebe da Radxa
#define PINO_SERIAL_TX      17  // Fase 3: envia para a Radxa
