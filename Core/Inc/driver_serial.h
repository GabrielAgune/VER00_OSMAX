/*
 * Nome do Arquivo: driver_serial.h
 * Descrição: Driver para transmissão serial (Debug/Relatórios)
 * Autor: Gabriel Agune
 */

#ifndef DRIVER_SERIAL_H
#define DRIVER_SERIAL_H

// ============================================================
// Includes
// ============================================================
#include <stdint.h>

// ============================================================
// Protótipos de Funções
// ============================================================

// Envia uma string terminada em NULL
void Driver_Serial_Print(const char *str);

// Envia uma string com quebra de linha (\r\n)
void Driver_Serial_Println(const char *str);

// Envia um número inteiro
void Driver_Serial_PrintInt(int32_t number);

// Envia um número float com precisão definida
void Driver_Serial_PrintFloat(float number, uint8_t decimal_places);

#endif /* DRIVER_SERIAL_H */