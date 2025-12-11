/*
 * Nome do Arquivo: middleware_settings.h
 * Descrição: Gerenciador de configurações persistentes (Calibração e Setpoints)
 * Autor: Gabriel Agune
 */

#ifndef MIDDLEWARE_SETTINGS_H
#define MIDDLEWARE_SETTINGS_H

// ============================================================
// Includes
// ============================================================
#include <stdint.h>

// ============================================================
// Defines
// ============================================================

// Assinatura para validar se a memória foi inicializada corretamente
#define SETTINGS_MAGIC_NUMBER   0xA5A5

// ============================================================
// Tipos de Dados
// ============================================================

// Estrutura completa dos dados do sistema (Mapeamento da EEPROM/Flash)
typedef struct
{
    uint16_t magic_number;          // Identificador de "memória formatada" (0xA5A5)

    // --- Calibração de Condutividade ---
    float    k_celula;              // Constante da célula
    float    condut_zero;           // Offset de calibração
    float    condut_ganho;          // Ganho de calibração

    // --- Calibração de Temperatura ---
    float    temp_ganho;            // Ganho
    float    temp_zero;             // Offset
    float    temp_fixa;             // Valor se sensor falhar
    float    coef_temp;             // Coeficiente de compensação (%/ºC)

    // --- Parâmetros de Processo ---
    float    set_point;             // Limite de condutividade para alarme/corte
    float    time_auto_flush;       // Tempo de lavagem (segundos)
    float    time_auto_drain;       // Tempo de dreno (segundos) - Existe no legado mas não é utilizado
    float    time_pressurize;       // Tempo de pressurização (segundos)

    // --- Dados do Sistema ---
    int8_t   model_id;              // Modelo do equipamento (0 a 3)
    uint32_t checksum;              // Para verificação de integridade dos dados

} SystemSettings_t;

// ============================================================
// Protótipos de Funções
// ============================================================

// Inicializa o gerenciador, verifica integridade e carrega dados ou formata
void Middleware_Settings_Init(void);

// Restaura os valores de fábrica
void Middleware_Settings_LoadDefaults(void);

// Salva as alterações atuais na memória persistente
void Middleware_Settings_Save(void);

// Retorna ponteiro para a estrutura em RAM (Acesso rápido de leitura)
SystemSettings_t* Middleware_Settings_Get(void);

#endif /* MIDDLEWARE_SETTINGS_H */