/*
 * Nome do Arquivo: driver_eeprom.h
 * Descrição: Driver para operações da eeprom
 * Autor: Gabriel Agune
 */

#ifndef DRIVER_EEPROM_H
#define DRIVER_EEPROM_H

// ============================================================
// Includes
// ============================================================
#include <stdint.h>
#include <stdbool.h>

// ============================================================
// Defines
// ============================================================

// Endereço I2C da AT24C128 (padrão 0xA0 se A0/A1/A2 = GND)
#define EEPROM_I2C_ADDRESS      0xA0

// Tamanho da página para escrita otimizada (AT24C128 = 64 bytes)
#define EEPROM_PAGE_SIZE        64
#define EEPROM_WRITE_TIME       5

// ============================================================
// Protótipos de Funções
// ============================================================

// Escreve dados na EEPROM gerenciando limites de página e tempo de escrita
bool Driver_EEPROM_Write(uint16_t addr, uint8_t *data, uint16_t size);

// Lê uma quantidade de bytes da EEPROM de forma sequencial
bool Driver_EEPROM_Read(uint16_t addr, uint8_t *data, uint16_t size);

#endif // DRIVER_EEPROM_H