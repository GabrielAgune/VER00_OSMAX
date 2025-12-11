/*
 * Nome do Arquivo: driver_eeprom.c
 * Descrição: Driver de alto nível para gerenciamento de EEPROM externa
 * Autor: Gabriel Agune
 */

#include "driver_eeprom.h"
#include "driver_i2c.h"
#include "main.h"

// ============================================================
// Funções Públicas
// ============================================================

// Lê uma quantidade de bytes da EEPROM de forma sequencial
bool Driver_EEPROM_Read(uint16_t addr, uint8_t *data, uint16_t size)
{
    return Driver_I2C_MemRead(EEPROM_I2C_ADDRESS, addr, data, size);
}

// Escreve dados na EEPROM gerenciando limites de página e tempo de escrita
bool Driver_EEPROM_Write(uint16_t addr, uint8_t *data, uint16_t size)
{
    uint16_t bytes_chunk    = 0;
    uint16_t bytes_left     = size;
    uint16_t current_addr   = addr;
    uint8_t  *p_curr_data   = data;
    uint32_t start_tick     = 0;
    uint16_t offset_in_page = 0;
    uint16_t space_in_page  = 0;

    while (bytes_left > 0)
    {
        // Cálculo de limite de página
        offset_in_page = current_addr % EEPROM_PAGE_SIZE;
        space_in_page  = EEPROM_PAGE_SIZE - offset_in_page;

        // Define o tamanho do bloco atual
        if (bytes_left < space_in_page)
        {
            bytes_chunk = bytes_left;
        }
        else
        {
            bytes_chunk = space_in_page;
        }

        // Escrita física do bloco
        if (!Driver_I2C_MemWrite(EEPROM_I2C_ADDRESS, current_addr, p_curr_data, bytes_chunk))
        {
            return false;
        }

        // Aguarda o ciclo de escrita interna da EEPROM (Polling)
        start_tick = HAL_GetTick();
        while (!Driver_I2C_IsDeviceReady(EEPROM_I2C_ADDRESS))
        {
            if ((HAL_GetTick() - start_tick) > (EEPROM_WRITE_TIME + 5))
            {
                return false;
            }
        }

        // Atualização de ponteiros para o próximo bloco
        current_addr += bytes_chunk;
        p_curr_data  += bytes_chunk;
        bytes_left   -= bytes_chunk;
    }

    return true;
}