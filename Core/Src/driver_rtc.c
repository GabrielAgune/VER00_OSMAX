/*
 * Nome do Arquivo: driver_rtc.c
 * Descrição: Implementação do driver RTC usando HAL STM32
 * Autor: Gabriel Agune
 */

#include "driver_rtc.h"
#include "rtc.h"
#include "main.h"

// ============================================================
// Variáveis Externas
// ============================================================
extern RTC_HandleTypeDef hrtc;

// ============================================================
// Funções Públicas
// ============================================================

// Lê os registradores do RTC 
void Driver_RTC_GetTime(RTC_Time_t *pTime)
{
    RTC_TimeTypeDef sTime = {0};
    RTC_DateTypeDef sDate = {0};

    // A leitura da DATA é obrigatória após a HORA para desbloquear os registradores (Datasheet stm32)
    HAL_RTC_GetTime(&hrtc, &sTime, RTC_FORMAT_BIN);
    HAL_RTC_GetDate(&hrtc, &sDate, RTC_FORMAT_BIN);

    if (pTime != NULL)
    {
        pTime->hours   = sTime.Hours;
        pTime->minutes = sTime.Minutes;
        pTime->seconds = sTime.Seconds;
    }
}

// Configura o horário no hardware RTC
void Driver_RTC_SetTime(uint8_t hours, uint8_t minutes, uint8_t seconds)
{
    RTC_TimeTypeDef sTime = {0};

    sTime.Hours          = hours;
    sTime.Minutes        = minutes;
    sTime.Seconds        = seconds;
    sTime.DayLightSaving = RTC_DAYLIGHTSAVING_NONE;
    sTime.StoreOperation = RTC_STOREOPERATION_RESET;

    HAL_RTC_SetTime(&hrtc, &sTime, RTC_FORMAT_BIN);
}