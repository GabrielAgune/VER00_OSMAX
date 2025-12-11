/*
 * Nome do Arquivo: driver_rtc.h
 * Descrição: Driver de abstração para o RTC
 * Autor: Gabriel Agune
 */

#ifndef DRIVER_RTC_H
#define DRIVER_RTC_H

// ============================================================
// Includes
// ============================================================
#include <stdint.h>
#include <stdbool.h>

// ============================================================
// Tipos de Dados
// ============================================================

// Estrutura simplificada para uso na aplicação desacoplada da HAL
typedef struct
{
    uint8_t hours;
    uint8_t minutes;
    uint8_t seconds;
} RTC_Time_t;

// ============================================================
// Protótipos de Funções
// ============================================================

// Obtém a hora atual do hardware e preenche a estrutura fornecida
void Driver_RTC_GetTime(RTC_Time_t *pTime);

// Define uma nova hora no hardware
void Driver_RTC_SetTime(uint8_t hours, uint8_t minutes, uint8_t seconds);

#endif /* DRIVER_RTC_H */