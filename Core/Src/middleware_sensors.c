/*
 * Nome do Arquivo: middleware_sensors.c
 * Descrição: Implementação dos algoritmos de filtragem e compensação de sensores
 * Autor: Gabriel Agune
 */

#include "middleware_sensors.h"
#include "middleware_settings.h"
#include "driver_adc.h"
#include <math.h>

// ============================================================
// Defines e Constantes
// ============================================================

// Fator de suavização do Filtro IIR (Média Móvel Exponencial)
//Ideia para estabilidade do adc do stm32
#define FILTER_ALPHA            0.1f

// ============================================================
// Variáveis Privadas
// ============================================================
static SensorData_t currentData;

// Acumuladores para o filtro digital
static float        filter_acc_cond = 0.0f;
static float        filter_acc_temp = 0.0f;

// ============================================================
// Funções Públicas
// ============================================================

// Inicializa variáveis e pré-carrega o filtro para evitar rampa inicial
void Middleware_Sensors_Init(void)
{
    ADC_RawData_t raw;

    // Valores padrão seguros
    currentData.conductivity_uS   = 0.0f;
    currentData.resistivity_Mohm  = 0.0f;
    currentData.temperature_C     = 25.0f;
    currentData.raw_cond_filtered = 0;
    currentData.raw_temp_filtered = 0;

    // Leitura inicial para o filtro começar estável
    raw = Driver_ADC_GetRaw();

    filter_acc_cond = (float)raw.condutividade;
    filter_acc_temp = (float)raw.temperatura;
}

// Executa o pipeline de aquisição: Leitura -> Filtro -> Cálculo Físico -> Compensação
void Middleware_Sensors_Update(void)
{
    SystemSettings_t *cfg = Middleware_Settings_Get();
    ADC_RawData_t     raw = Driver_ADC_GetRaw();
    float             t_val;
    float             temp_calc;
    float             c_val;
    float             cond_us;
    float             temp_diff;
    float             correction_factor;

    // --- Filtragem Digital (IIR) ---
    filter_acc_cond = (filter_acc_cond * (1.0f - FILTER_ALPHA)) + ((float)raw.condutividade * FILTER_ALPHA);
    filter_acc_temp = (filter_acc_temp * (1.0f - FILTER_ALPHA)) + ((float)raw.temperatura * FILTER_ALPHA);

    currentData.raw_cond_filtered = (uint16_t)filter_acc_cond;
    currentData.raw_temp_filtered = (uint16_t)filter_acc_temp;

    t_val = filter_acc_temp;

    // Polinômio de 2º grau do legado
    temp_calc = (-4.481e-09f * t_val * t_val) +
                (-2.972e-03f * t_val) +
                95.14f;

    temp_calc = (temp_calc * cfg->temp_ganho) + cfg->temp_zero;

    if (temp_calc < 0.0f)
    {
        temp_calc = cfg->temp_fixa;
    }

    currentData.temperature_C = temp_calc;

    c_val = filter_acc_cond;

    // Conversão Linear base ADC -> uS/cm
    cond_us = (c_val * 9.500e-03f) - 18.0f;

    // Aplica calibração de usuário e Constante da Célula (K)
    cond_us = ((cond_us * cfg->condut_ganho) + cfg->condut_zero) * cfg->k_celula;

    // Compensação de Temperatura (Referência 25ºC)
    temp_diff         = currentData.temperature_C - 25.0f;
    correction_factor = 1.0f + ((cfg->coef_temp / 100.0f) * temp_diff);

    if (correction_factor > 0.1f)
    {
        cond_us = cond_us / correction_factor;
    }

    // Limite mínimo físico do firmware legado
    if (cond_us < 0.05464f)
    {
        cond_us = 0.05464f;
    }

    currentData.conductivity_uS = cond_us;

    // --- Cálculo de Resistividade ---
    if (cond_us > 0.0001f)
    {
        currentData.resistivity_Mohm = 1.0f / cond_us;
    }
    else
    {
        // Limite teórico da água ultra pura
        currentData.resistivity_Mohm = 18.2f;
    }
}

// Retorna a estrutura de dados mais recente
SensorData_t Middleware_Sensors_Get(void)
{
    return currentData;
}