/*
 * Nome do Arquivo: middleware_settings.c
 * Descrição: Gerenciamento de dados persistentes com validação de integridade (CRC32)
 * Autor: Gabriel Agune
 */

#include "middleware_settings.h"
#include "driver_eeprom.h"
#include "main.h"
#include <string.h>

// ============================================================
// Variáveis Externas
// ============================================================
extern CRC_HandleTypeDef hcrc;

// ============================================================
// Defines e Constantes
// ============================================================
#define EEPROM_START_ADDR       0x0000

// ============================================================
// Variáveis Privadas
// ============================================================
static SystemSettings_t currentSettings;

// ============================================================
// Funções Públicas
// ============================================================

// Reseta a estrutura em RAM para os valores de fábrica
void Middleware_Settings_LoadDefaults(void)
{
    memset(&currentSettings, 0, sizeof(SystemSettings_t));

    currentSettings.magic_number    = SETTINGS_MAGIC_NUMBER;

    // Condutividade
    currentSettings.k_celula        = 1.0f;
    currentSettings.condut_zero     = 0.0f;
    currentSettings.condut_ganho    = 1.0f;

    // Temperatura
    currentSettings.temp_ganho      = 1.0f;
    currentSettings.temp_zero       = 0.0f;
    currentSettings.temp_fixa       = 25.0f;
    currentSettings.coef_temp       = 0.0f;

    // Processo
    currentSettings.set_point       = 1.3f;
    currentSettings.time_auto_flush = 3.0f;
    //currentSettings.time_auto_drain = 3.0f;
    currentSettings.time_pressurize = 2.0f;

    // Sistema
    currentSettings.model_id        = 0;
    currentSettings.checksum        = 0;
}

// Carrega configurações da EEPROM, valida integridade (Magic Number + CRC)
void Middleware_Settings_Init(void)
{
    uint32_t data_size_words;
    uint32_t calc_crc;

    // Leitura inicial da memória
    if (!Driver_EEPROM_Read(EEPROM_START_ADDR, (uint8_t*)&currentSettings, sizeof(SystemSettings_t)))
    {
        Middleware_Settings_LoadDefaults();
        return;
    }

    // Assinatura de inicialização (Magic Number)
    if (currentSettings.magic_number != SETTINGS_MAGIC_NUMBER)
    {
        Middleware_Settings_LoadDefaults();
        Middleware_Settings_Save();
        return;
    }

    // Integridade dos dados (CRC-32)
    data_size_words = (sizeof(SystemSettings_t) - sizeof(uint32_t)) / 4;
    calc_crc = HAL_CRC_Calculate(&hcrc, (uint32_t*)&currentSettings, data_size_words);

    if (calc_crc != currentSettings.checksum)
    {
        Middleware_Settings_LoadDefaults();
        Middleware_Settings_Save();
    }
}

// Calcula o novo CRC e salva a estrutura atual na EEPROM
void Middleware_Settings_Save(void)
{
    uint32_t data_size_words;

    // Atualiza o checksum antes de gravar
    data_size_words = (sizeof(SystemSettings_t) - sizeof(uint32_t)) / 4;
    currentSettings.checksum = HAL_CRC_Calculate(&hcrc, (uint32_t*)&currentSettings, data_size_words);

    Driver_EEPROM_Write(EEPROM_START_ADDR, (uint8_t*)&currentSettings, sizeof(SystemSettings_t));
}

// Retorna ponteiro para a instância local das configurações
SystemSettings_t* Middleware_Settings_Get(void)
{
    return &currentSettings;
}