/*
 * Nome do Arquivo: driver_gpio.h
 * Descrição: Controle abstrato dos atuadores (Bomba, Válvulas, Buzzer)
 * Autor: Gabriel Agune
 */

#ifndef DRIVER_GPIO_H
#define DRIVER_GPIO_H

// ============================================================
// Includes
// ============================================================
#include <stdint.h>
#include <stdbool.h>
#include "main.h"

// ============================================================
// Tipos de Dados
// ============================================================

// Enumeração para facilitar o uso na máquina de estados e abstrair o hardware
typedef enum
{
    ACT_BOMBA,
    ACT_SERVE,
    ACT_FLUSH,
    ACT_BUZZER
} Actuator_t;

// Define os estados possíveis para os atuadores
typedef enum
{
    ACT_OFF = 0,
    ACT_ON  = 1
} ActuatorState_t;

// ============================================================
// Protótipos de Funções
// ============================================================

// Inicializa o estado seguro dos atuadores (Tudo desligado)
void Driver_GPIO_Init(void);

// Define o estado de um atuador específico
void Driver_GPIO_Set(Actuator_t actuator, ActuatorState_t state);

// Inverte o estado atual do atuador (útil para feedback visual/sonoro)
void Driver_GPIO_Toggle(Actuator_t actuator);

#endif /* DRIVER_GPIO_H */