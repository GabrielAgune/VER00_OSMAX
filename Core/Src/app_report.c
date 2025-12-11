/*
 * Nome do Arquivo: app_report.c
 * Descrição: Implementação da geração de relatórios via serial
 * Autor: Gabriel Agune
 */

#include "app_report.h"
#include "driver_serial.h"
#include "middleware_settings.h"
#include "middleware_sensors.h"
#include <stdio.h>

// ============================================================
// Variáveis Públicas
// ============================================================
const char *ModelNames[] =
{
    "Gehaka   OS10LXE", //OSMAX10?
    "Gehaka   OS20LXE",
    "Gehaka   OS50LXE",
    "Gehaka  OS100LXE"
};

// ============================================================
// Funções Públicas
// ============================================================

// Envia relatório completo de configurações
void App_Report_Relatorio(void)
{
    SystemSettings_t *cfg = Middleware_Settings_Get();
    char             buffer[48];
    int8_t           modelIdx = cfg->model_id;

    if (modelIdx < 0 || modelIdx >= NUM_MODELS)
    {
        modelIdx = 0;
    }

    Driver_Serial_Println("================================");
    Driver_Serial_Println(ModelNames[modelIdx]);
    Driver_Serial_Print("Versao Firmware         ");
    Driver_Serial_Println(FIRMWARE_VERSION);
    Driver_Serial_Println("--------------------------------");

    sprintf(buffer, "Condut_Zero = %10.3f []", cfg->condut_zero);
    Driver_Serial_Println(buffer);

    sprintf(buffer, "Condut_Ganho= %10.3f []", cfg->condut_ganho);
    Driver_Serial_Println(buffer);

    sprintf(buffer, "K_Celula    = %10.3f []", cfg->k_celula);
    Driver_Serial_Println(buffer);

    sprintf(buffer, "Temp_Zero   = %10.3f []", cfg->temp_zero);
    Driver_Serial_Println(buffer);

    sprintf(buffer, "Temp_Ganho  = %10.3f []", cfg->temp_ganho);
    Driver_Serial_Println(buffer);

    sprintf(buffer, "Temp_fixa   = %10.3f oC", cfg->temp_fixa);
    Driver_Serial_Println(buffer);

    Driver_Serial_Println("--------------------------------");

    sprintf(buffer, "Set_Point   = %10.3f uS/cm", cfg->set_point);
    Driver_Serial_Println(buffer);

    sprintf(buffer, "Coef_Temp   = %10.3f %%/oC", cfg->coef_temp);
    Driver_Serial_Println(buffer);

    sprintf(buffer, "Time_A_Flush= %10.3f seg", cfg->time_auto_flush);
    Driver_Serial_Println(buffer);

    sprintf(buffer, "Time_A_Drain= %10.3f seg", cfg->time_auto_drain);
    Driver_Serial_Println(buffer);

    sprintf(buffer, "Time_Press  = %10.3f seg", cfg->time_pressurize);
    Driver_Serial_Println(buffer);

    Driver_Serial_Println("================================");
}