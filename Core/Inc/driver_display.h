/*
 * Nome do Arquivo: driver_display.h
 * Descrição: Driver para LCD 16x2 via adaptador I2C (PCF8574)
 * Autor: Gabriel Agune
 */

#ifndef DRIVER_DISPLAY_H
#define DRIVER_DISPLAY_H

// ============================================================
// Includes
// ============================================================
#include <stdint.h>
#include "main.h"

// ============================================================
// Defines
// ============================================================
#define LCD_I2C_ADDR            (0x20 << 1)

// ============================================================
// Protótipos de Funções
// ============================================================

// Inicializa o LCD (modo 4-bits, limpa tela, liga backlight)
void Driver_Display_Init(void);

// Limpa todo o conteúdo do display
void Driver_Display_Clear(void);

// Posiciona o cursor (Linha: 0-1, Coluna: 0-15)
void Driver_Display_SetCursor(uint8_t row, uint8_t col);

// Escreve uma string na posição atual do cursor
void Driver_Display_Print(const char *str);

// Escreve um número inteiro no display
void Driver_Display_PrintInt(int32_t number);

// Escreve um número flutuante com precisão decimal definida
void Driver_Display_PrintFloat(float number, uint8_t decimal_places);

#endif // DRIVER_DISPLAY