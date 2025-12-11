/*
 * Nome do Arquivo: driver_i2c.h
 * Descrição: Driver para operações de barramento I2C
 * Autor: Gabriel Agune
 */
 
#ifndef 	DRIVER_I2C_H
#define 	DRIVER_I2C_H

// ============================================================
// Includes
// ============================================================
#include <stdint.h>
#include <stdbool.h>
#include "main.h"

// ============================================================
// Protótipos de Funções Públicas
// ============================================================


// Realiza escrita simples de dados para um dispositivo escravo
bool Driver_I2C_Write(uint16_t devAddr, uint8_t *pData, uint16_t len);

// Realiza leitura simples de dados de um dispositivo escravo
bool Driver_I2C_Read(uint16_t devAddr, uint8_t *pData, uint16_t len);

// Escreve dados em um endereço de memória ou registrador específico do dispositivo
bool Driver_I2C_MemWrite(uint16_t devAddr, uint16_t memAddr, uint8_t *pData, uint16_t len);

// Lê dados de um endereço de memória ou registrador específico do dispositivo
bool Driver_I2C_MemRead(uint16_t devAddr, uint16_t memAddr, uint8_t *pData, uint16_t len);

// Verifica se um dispositivo está conectado e pronto para comunicação (Ping)
bool Driver_I2C_IsDeviceReady(uint16_t devAddr);

#endif // DRIVER_I2C_H