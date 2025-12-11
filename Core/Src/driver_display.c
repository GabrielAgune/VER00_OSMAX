/*
 * Nome do Arquivo: driver_display.c
 * Descrição: Implementação do driver LCD 16x2 via adaptador I2C (PCF8574)
 * Autor: Gabriel Agune
 */

#include "driver_display.h"
#include "driver_i2c.h"
#include <stdio.h>
#include <string.h>

// ============================================================
// Defines e Constantes
// ============================================================

// Bits de controle do PCF8574
#define LCD_RS_BIT              (1 << 0)
#define LCD_RW_BIT              (1 << 1)
#define LCD_EN_BIT              (1 << 2)
#define LCD_BL_BIT              (1 << 3)

// Comandos do Controlador
#define LCD_CMD_CLEAR           0x01
#define LCD_CMD_ENTRY_MODE      0x04
#define LCD_CMD_DISPLAY_CTRL    0x08
#define LCD_CMD_FUNCTION_SET    0x20

// Flags: Display Control
#define LCD_DISPLAY_ON          0x04
#define LCD_CURSOR_OFF          0x00
#define LCD_BLINK_OFF           0x00

// Flags: Function Set
#define LCD_4BIT_MODE           0x00
#define LCD_2LINE               0x08
#define LCD_5x8DOTS             0x00

// Modos de operação interna
#define MODE_CMD                0
#define MODE_DATA               1

// ============================================================
// Protótipos de Funções Privadas
// ============================================================

static void LCD_Write_Nibble(uint8_t nibble, uint8_t mode);
static void LCD_Send_Byte(uint8_t val, uint8_t mode);

// ============================================================
// Funções Públicas
// ============================================================

// Realiza a sequência de inicialização, configura 4-bits e limpa a tela
void Driver_Display_Init(void)
{
    HAL_Delay(50);

    // Sequência de reset para forçar modo 4-bits
    LCD_Write_Nibble(0x30, MODE_CMD);
    HAL_Delay(5);
    LCD_Write_Nibble(0x30, MODE_CMD);
    HAL_Delay(1);
    LCD_Write_Nibble(0x30, MODE_CMD);
    HAL_Delay(1);
    LCD_Write_Nibble(0x20, MODE_CMD);
    HAL_Delay(1);

    LCD_Send_Byte(LCD_CMD_FUNCTION_SET | LCD_4BIT_MODE | LCD_2LINE | LCD_5x8DOTS, MODE_CMD);
    LCD_Send_Byte(LCD_CMD_DISPLAY_CTRL | LCD_DISPLAY_ON | LCD_CURSOR_OFF | LCD_BLINK_OFF, MODE_CMD);

    Driver_Display_Clear();

    // Configura modo de entrada (incremento automático, sem shift)
    LCD_Send_Byte(LCD_CMD_ENTRY_MODE | 0x02, MODE_CMD);
}

// Envia comando para limpar o display e aguarda o tempo de processamento
void Driver_Display_Clear(void)
{
    LCD_Send_Byte(LCD_CMD_CLEAR, MODE_CMD);
    HAL_Delay(2);
}

// Move o cursor para a coordenada especificada (0x80 = Linha 0, 0xC0 = Linha 1)
void Driver_Display_SetCursor(uint8_t row, uint8_t col)
{
    uint8_t address;

    if (row == 0)
    {
        address = 0x80 + col;
    }
    else
    {
        address = 0xC0 + col;
    }

    LCD_Send_Byte(address, MODE_CMD);
}

// Itera sobre a string enviando caractere por caractere
void Driver_Display_Print(const char *str)
{
    while (*str)
    {
        LCD_Send_Byte((uint8_t)(*str), MODE_DATA);
        str++;
    }
}

// Converte inteiro para string e exibe
void Driver_Display_PrintInt(int32_t number)
{
    char buffer[16];
    sprintf(buffer, "%d", number);
    Driver_Display_Print(buffer);
}

// Converte float para string com precisão controlada
void Driver_Display_PrintFloat(float number, uint8_t decimal_places)
{
    char buffer[16];

    if (decimal_places == 1)
    {
        sprintf(buffer, "%.1f", number);
    }
    else if (decimal_places == 2)
    {
        sprintf(buffer, "%.2f", number);
    }
    else
    {
        sprintf(buffer, "%.3f", number);
    }

    Driver_Display_Print(buffer);
}

// ============================================================
// Funções Privadas
// ============================================================

// Prepara o byte com os bits de controle (RS, BL, EN) e envia via I2C
static void LCD_Write_Nibble(uint8_t nibble, uint8_t mode)
{
    uint8_t data    = (nibble & 0xF0);
    uint8_t data_en = 0;

    data |= LCD_BL_BIT;

    if (mode == MODE_DATA)
    {
        data |= LCD_RS_BIT;
    }

    data_en = data | LCD_EN_BIT;

    // Sequência de Enable: High -> Low para latchar os dados
    Driver_I2C_Write(LCD_I2C_ADDR, &data_en, 1);
    Driver_I2C_Write(LCD_I2C_ADDR, &data, 1);
}

// Separa o byte em dois nibbles (High e Low) e envia sequencialmente
static void LCD_Send_Byte(uint8_t val, uint8_t mode)
{
    uint8_t high_nibble = val & 0xF0;
    uint8_t low_nibble  = (val << 4) & 0xF0;

    LCD_Write_Nibble(high_nibble, mode);
    LCD_Write_Nibble(low_nibble, mode);
}