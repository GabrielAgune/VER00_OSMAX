/*
 * Nome do Arquivo: driver_teclado.h
 * Descrição: Leitura de botões via expansor I2C (PCF8574)
 * Autor: Gabriel Agune
 */

#ifndef DRIVER_TECLADO_H
#define DRIVER_TECLADO_H

// ============================================================
// Includes
// ============================================================
#include <stdint.h>
#include <stdbool.h>

// ============================================================
// Defines
// ============================================================

// Endereço físico do Teclado (Ajustar jumpers AA0 - VCC e A1/A2 - GND)
#define KEYBOARD_I2C_ADDR       (0x21 << 1)

// Mapeamento de bits dos botões no PCF8574
#define KEY_MASK_MENU           (1 << 0)
#define KEY_MASK_ESQ            (1 << 1)
#define KEY_MASK_DIR            (1 << 2)
#define KEY_MASK_SIM            (1 << 3)
#define KEY_MASK_ESC            (1 << 4)

// ============================================================
// Tipos de Dados
// ============================================================

// Enumeração das teclas lógicas do sistema
typedef enum
{
    KEY_NONE = 0,
    KEY_MENU,
    KEY_ESQ,
    KEY_DIR,
    KEY_SIM,
    KEY_ESC,
    KEY_SETAS
} KeyCode_t;

// ============================================================
// Protótipos de Funções
// ============================================================

// Inicializa o expansor I2C para leitura
void Driver_Teclado_Init(void);

// Lê o estado imediato do hardware e retorna a tecla detectada
KeyCode_t Driver_Teclado_Read(void);

#endif /* DRIVER_TECLADO_H */