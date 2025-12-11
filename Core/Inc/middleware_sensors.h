/*
 * Nome do Arquivo: middleware_sensors.h
 * Descrição: Processamento matemático dos sensores
 * Autor: Gabriel Agune
 */

#ifndef MIDDLEWARE_SENSORS_H
#define MIDDLEWARE_SENSORS_H

// ============================================================
// Includes
// ============================================================
#include <stdint.h>
#include <stdbool.h>

// ============================================================
// Tipos de Dados
// ============================================================

// Estrutura contendo os valores processados e convertidos para unidades físicas
typedef struct
{
    float    conductivity_uS;       // Condutividade em µS/cm
    float    resistivity_Mohm;      // Resistividade em MOhm.cm (Inverso da condutividade)
    float    temperature_C;         // Temperatura em °C

    // Valores brutos filtrados
    uint16_t raw_cond_filtered;
    uint16_t raw_temp_filtered;
} SensorData_t;

// ============================================================
// Protótipos de Funções
// ============================================================

// Inicializa os buffers dos filtros digitais
void Middleware_Sensors_Init(void);

// Executa a leitura, filtragem e cálculo matemático
void Middleware_Sensors_Update(void);

// Retorna uma cópia da última leitura processada
SensorData_t Middleware_Sensors_Get(void);

#endif /* MIDDLEWARE_SENSORS_H */