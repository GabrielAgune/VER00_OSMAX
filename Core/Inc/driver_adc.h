/*
 * Nome do Arquivo: driver_adc.h
 * Descrição: Gerencia leitura de ADC via DMA com Trigger por Timer
 * Autor: Gabriel Agune
 */

#ifndef DRIVER_ADC_H
#define DRIVER_ADC_H

// ============================================================
// Includes
// ============================================================
#include <stdint.h>
#include "main.h"

// ============================================================
// Tipos de Dados
// ============================================================

// Estrutura para facilitar o acesso aos dados crus
typedef struct
{
    uint16_t condutividade;     // Valor cru 0-4095
    uint16_t temperatura;       // Valor cru 0-4095
} ADC_RawData_t;

// ============================================================
// Protótipos de Funções
// ============================================================

// Inicia ADC, DMA e Timer de Trigger
void Driver_ADC_Start(void);

// Retorna a última leitura disponível na memória
ADC_RawData_t Driver_ADC_GetRaw(void);

#endif /* DRIVER_ADC_H */