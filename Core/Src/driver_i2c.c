/*
 * Nome do Arquivo: driver_i2c.c
 * Descrição: Implementação das funções do driver para comunicação I2C (STM32 HAL)
 * Autor: Gabriel Agune
 */

#include "driver_i2c.h"

// ============================================================
// Defines
// ============================================================
#define I2C_TIMEOUT    100

// ============================================================
// Variáveis Globais
// ============================================================
extern I2C_HandleTypeDef hi2c1;

// ============================================================
// Implementações
// ============================================================
// Realiza a transmissão de dados para o dispositivo escravo
bool Driver_I2C_Write(uint16_t devAddr, uint8_t *pData, uint16_t len) 
{
    return (HAL_I2C_Master_Transmit(&hi2c1, devAddr, pData, len, I2C_TIMEOUT) == HAL_OK);
}

// Realiza a recepção de dados do dispositivo escravo
bool Driver_I2C_Read(uint16_t devAddr, uint8_t *pData, uint16_t len) 
{
    return (HAL_I2C_Master_Receive(&hi2c1, devAddr, pData, len, I2C_TIMEOUT) == HAL_OK);
}

// Escreve em registrador de memória com endereçamento de 16 bits (ex: AT24C??)
bool Driver_I2C_MemWrite(uint16_t devAddr, uint16_t memAddr, uint8_t *pData, uint16_t len) 
{
    return (HAL_I2C_Mem_Write(&hi2c1, devAddr, memAddr, I2C_MEMADD_SIZE_16BIT, pData, len, I2C_TIMEOUT) == HAL_OK);
}

// Lê de registrador de memória com endereçamento de 16 bits
bool Driver_I2C_MemRead(uint16_t devAddr, uint16_t memAddr, uint8_t *pData, uint16_t len) 
{
    return (HAL_I2C_Mem_Read(&hi2c1, devAddr, memAddr, I2C_MEMADD_SIZE_16BIT, pData, len, I2C_TIMEOUT) == HAL_OK);
}

// Verifica disponibilidade do dispositivo no barramento (Ping)
bool Driver_I2C_IsDeviceReady(uint16_t devAddr)
{
    return (HAL_I2C_IsDeviceReady(&hi2c1, devAddr, 2, 10) == HAL_OK);
}