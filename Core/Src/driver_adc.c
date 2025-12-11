/*
 * Nome do Arquivo: driver_adc.c
 * Descrição: Gerencia leitura de ADC via DMA com Trigger por Timer
 * Autor: Gabriel Agune
 */

#include "driver_adc.h"

// ============================================================
// Variáveis Externas
// ============================================================
extern ADC_HandleTypeDef hadc1;
extern TIM_HandleTypeDef htim3;

// ============================================================
// Variáveis Privadas
// ============================================================
// Buffer DMA: [0] = Condutividade (Rank 1), [1] = Temperatura (Rank 2)
static volatile uint16_t adc_dma_buffer[2] = {0};

// ============================================================
// Funções Públicas
// ============================================================

// Realiza calibração, inicia DMA circular e dispara o Timer de trigger
void Driver_ADC_Start(void)
{
    if (HAL_ADCEx_Calibration_Start(&hadc1) != HAL_OK)
    {
        // Erro de calibração (tratar erro futuramente)
    }

    HAL_ADC_Start_DMA(&hadc1, (uint32_t*)adc_dma_buffer, 2);
    HAL_TIM_Base_Start(&htim3);
}

// Mapeia os dados do buffer DMA para a estrutura de retorno
ADC_RawData_t Driver_ADC_GetRaw(void)
{
    ADC_RawData_t data;

    data.condutividade = adc_dma_buffer[0];
    data.temperatura   = adc_dma_buffer[1];

    return data;
}