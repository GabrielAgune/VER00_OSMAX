/*
 * Nome do Arquivo: driver_gpio.c
 * Descrição: Driver de abstração para controle de atuadores via GPIO (HAL)
 * Autor: Gabriel Agune
 */

#include "driver_gpio.h"

// ============================================================
// Funções Públicas
// ============================================================

// Inicializa os atuadores garantindo estado seguro (desligado)
void Driver_GPIO_Init(void)
{
    Driver_GPIO_Set(ACT_BOMBA,  ACT_OFF);
    Driver_GPIO_Set(ACT_SERVE,  ACT_OFF);
    Driver_GPIO_Set(ACT_FLUSH,  ACT_OFF);
    Driver_GPIO_Set(ACT_BUZZER, ACT_OFF);
}

// Define o estado lógico de um atuador específico mapeando para o pino físico
void Driver_GPIO_Set(Actuator_t actuator, ActuatorState_t state)
{
    GPIO_TypeDef *port = NULL;
    uint16_t      pin  = 0;
    GPIO_PinState pinState;

    pinState = (state == ACT_ON) ? GPIO_PIN_SET : GPIO_PIN_RESET;

    switch (actuator)
    {
        case ACT_BOMBA:
            port = BOMBA_GPIO_Port;
            pin  = BOMBA_Pin;
            break;

        case ACT_SERVE:
            port = SERVE_GPIO_Port;
            pin  = SERVE_Pin;
            break;

        case ACT_FLUSH:
            port = FLUSH_GPIO_Port;
            pin  = FLUSH_Pin;
            break;

        case ACT_BUZZER:
            port = BUZZER_GPIO_Port;
            pin  = BUZZER_Pin;
            break;

        default:
            return;
    }

    if (port != NULL)
    {
        HAL_GPIO_WritePin(port, pin, pinState);
    }
}

// Inverte o estado atual do pino correspondente ao atuador
void Driver_GPIO_Toggle(Actuator_t actuator)
{
    if (actuator == ACT_BUZZER)
    {
        HAL_GPIO_TogglePin(BUZZER_GPIO_Port, BUZZER_Pin);
    }
}