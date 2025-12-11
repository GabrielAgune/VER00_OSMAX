/*
 * Nome do Arquivo: driver_teclado.c
 * Descrição: Implementação da leitura do teclado via I2C
 * Autor: Gabriel Agune
 */

#include "driver_teclado.h"
#include "driver_i2c.h"

// ============================================================
// Funções Públicas
// ============================================================

// Configura todos os pinos do PCF8574 como entrada
void Driver_Teclado_Init(void)
{
    uint8_t config_input = 0xFF;
    Driver_I2C_Write(KEYBOARD_I2C_ADDR, &config_input, 1);
}

// Realiza a leitura do barramento, inverte a lógica e processa a prioridade
KeyCode_t Driver_Teclado_Read(void)
{
    uint8_t raw_data = 0xFF;
    uint8_t pressed  = 0;

    if (!Driver_I2C_Read(KEYBOARD_I2C_ADDR, &raw_data, 1))
    {
        return KEY_NONE;
    }

    // Inversão lógica pois o botão aterra o pino (Active Low)
    pressed = ~raw_data;

    // Combinação de teclas (Menu Oculto / Serviço)
    if ((pressed & KEY_MASK_ESQ) && (pressed & KEY_MASK_DIR))
    {
        return KEY_SETAS;
    }

    if (pressed & KEY_MASK_SIM)
    {
        return KEY_SIM;
    }
    if (pressed & KEY_MASK_ESC)
    {
        return KEY_ESC;
    }
    if (pressed & KEY_MASK_MENU)
    {
        return KEY_MENU;
    }
    if (pressed & KEY_MASK_DIR)
    {
        return KEY_DIR;
    }
    if (pressed & KEY_MASK_ESQ)
    {
        return KEY_ESQ;
    }

    return KEY_NONE;
}