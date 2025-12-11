/*
 * Nome do Arquivo: driver_serial.c
 * Descrição: Implementação do driver serial (Somente TX)
 * Autor: Gabriel Agune
 */

#include "driver_serial.h"
#include "usart.h"
#include <stdio.h>
#include <string.h>

// ============================================================
// Variáveis Externas
// ============================================================
extern UART_HandleTypeDef huart2;

// ============================================================
// Defines
// ============================================================
#define TX_TIMEOUT      100

// ============================================================
// Funções Públicas
// ============================================================

// Envia uma string terminada em NULL
void Driver_Serial_Print(const char *str)
{
    if (str == NULL)
    {
        return;
    }
    HAL_UART_Transmit(&huart2, (uint8_t*)str, strlen(str), TX_TIMEOUT);
}

// Envia uma string com quebra de linha (\r\n)
void Driver_Serial_Println(const char *str)
{
    Driver_Serial_Print(str);
    Driver_Serial_Print("\r\n");
}

// Envia um número inteiro
void Driver_Serial_PrintInt(int32_t number)
{
    char buffer[12];
    sprintf(buffer, "%d", number);
    Driver_Serial_Print(buffer);
}

// Envia um número float com precisão definida
void Driver_Serial_PrintFloat(float number, uint8_t decimal_places)
{
    char buffer[16];

    switch (decimal_places)
    {
        case 0:
            sprintf(buffer, "%.0f", number);
            break;

        case 1:
            sprintf(buffer, "%.1f", number);
            break;

        case 2:
            sprintf(buffer, "%.2f", number);
            break;

        default:
            sprintf(buffer, "%.3f", number);
            break;
    }

    Driver_Serial_Print(buffer);
}