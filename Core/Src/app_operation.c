/*
 * Nome do Arquivo: app_operation.c
 * Descrição: Implementação da lógica de controle operacional e FSM
 * Autor: Gabriel Agune
 */

#include "app_operation.h"
#include "app_report.h"
#include "main.h"
#include "driver_rtc.h"
#include "driver_gpio.h"
#include "driver_display.h"
#include "driver_teclado.h"
#include "driver_adc.h"
#include "middleware_settings.h"
#include "middleware_sensors.h"
#include "app_menu.h"
#include "app_utils.h"

// ============================================================
// Variáveis Privadas
// ============================================================

static SystemState_t currentState        = STATE_INIT;
static uint32_t      stateEntryTime      = 0;
static uint32_t      lastDisplayUpdate   = 0;
static uint32_t      errorConditionTimer = 0;
static bool          isErrorTimerActive  = false;
static KeyCode_t     lastKey             = KEY_NONE;
static uint8_t       displayUnit         = 0;

// ============================================================
// Protótipos de Funções Privadas
// ============================================================

static void ChangeState(SystemState_t newState);
static void UpdateDisplay(void);
static void HandleActuators(void);
static void CheckTransitions(void);
static void ShowTime(RTC_Time_t currentTime);

// ============================================================
// Funções Públicas
// ============================================================

// Inicializa drivers, middlewares e define o estado inicial
void App_Operation_Init(void)
{
    Driver_GPIO_Init();
    Driver_Teclado_Init();
    Driver_Display_Init();
    Middleware_Settings_Init();
    Middleware_Sensors_Init();
    Driver_ADC_Start();

    ChangeState(STATE_INIT);
}

// Loop principal da aplicação contendo a lógica da máquina de estados
void App_Operation_Run(void)
{
    Middleware_Sensors_Update();

    if (currentState == STATE_MENU)
    {
        bool stayInMenu = App_Menu_Run();

        if (!stayInMenu)
        {
            ChangeState(STATE_IDLE);
        }
        return;
    }

    CheckTransitions();
    HandleActuators();

    if ((HAL_GetTick() - lastDisplayUpdate) > 500)
    {
        UpdateDisplay();
        lastDisplayUpdate = HAL_GetTick();
    }
}

// ============================================================
// Funções Privadas
// ============================================================

// Realiza a troca de estado e reseta periféricos de segurança
static void ChangeState(SystemState_t newState)
{
    currentState   = newState;
    stateEntryTime = HAL_GetTick();

    Driver_Display_Clear();

    // Reset para condutividade ao entrar em novo estado
    if (newState == STATE_SERVING)
    {
        displayUnit = 0;
    }
}

// Verifica condições para transição entre estados
static void CheckTransitions(void)
{
    uint32_t          timeInState = HAL_GetTick() - stateEntryTime;
    SystemSettings_t *cfg         = Middleware_Settings_Get();
    KeyCode_t         currKey     = Driver_Teclado_Read();
    bool              keyPress    = (currKey != KEY_NONE && lastKey == KEY_NONE);

    if (currentState == STATE_INIT && currKey == KEY_SETAS)
    {
        ChangeState(STATE_MENU);
        App_Menu_Init(MENU_TYPE_SERVICE);
				lastKey = currKey;
        return;
    }

    switch (currentState)
    {
        case STATE_INIT:
            if (timeInState > 2000)
            {
                ChangeState(STATE_IDLE);
            }
            break;

        case STATE_IDLE:
            if (keyPress)
            {
                if (currKey == KEY_SIM)
                {
                    ChangeState(STATE_SERVING);
                }
                else if (currKey == KEY_MENU)
                {
                    ChangeState(STATE_MENU);
                    App_Menu_Init(MENU_TYPE_USER_SETUP);
                }
            }
            break;

        case STATE_SERVING:
            if (keyPress)
            {
                if (currKey == KEY_SIM || currKey == KEY_ESC)
                {
                    ChangeState(STATE_AUTOFLUSH);
                }
                // Alternância de unidade com setas
                else if (currKey == KEY_DIR)
                {
                    displayUnit = increase(displayUnit, 2);
                }
                else if (currKey == KEY_ESQ)
                {
                    displayUnit = decrease(displayUnit, 2);
                }
            }
            break;

        case STATE_AUTOFLUSH:
            if (timeInState > (cfg->time_auto_flush * 1000))
            {
                ChangeState(STATE_PRESSURIZING);
            }
            break;

        case STATE_PRESSURIZING:
            if (timeInState > (cfg->time_pressurize * 1000))
            {
                Driver_GPIO_Set(ACT_BUZZER, ACT_ON);
                HAL_Delay(200);
                Driver_GPIO_Set(ACT_BUZZER, ACT_OFF);
                ChangeState(STATE_IDLE);
            }
            break;

        case STATE_ERROR_COND:
            if (keyPress && (currKey == KEY_ESC || currKey == KEY_SIM))
            {
                Driver_GPIO_Set(ACT_BUZZER, ACT_OFF);
                ChangeState(STATE_IDLE);
            }
            break;

        default:
            ChangeState(STATE_IDLE);
            break;
    }
    lastKey = currKey;
}

// Controla as saídas físicas baseado no estado atual e sensores
static void HandleActuators(void)
{
    SystemSettings_t *cfg       = Middleware_Settings_Get();
    SensorData_t      sens      = Middleware_Sensors_Get();
    static uint32_t   beepTimer = 0;

    switch (currentState)
    {
        case STATE_SERVING:
            Driver_GPIO_Set(ACT_BOMBA, ACT_ON);
            Driver_GPIO_Set(ACT_SERVE, ACT_ON);
            Driver_GPIO_Set(ACT_FLUSH, ACT_OFF);

            if (sens.conductivity_uS > cfg->set_point)
            {
                if ((HAL_GetTick() - beepTimer) > 500)
                {
                    Driver_GPIO_Toggle(ACT_BUZZER);
                    beepTimer = HAL_GetTick();
                }

                if (isErrorTimerActive == false)
                {
                    isErrorTimerActive  = true;
                    errorConditionTimer = HAL_GetTick();
                }
                else
                {
                    // Timeout de 10 segundos para água fora do padrão
                    if ((HAL_GetTick() - errorConditionTimer) > 10000)
                    {
                        ChangeState(STATE_ERROR_COND);
                    }
                }
            }
            else
            {
                Driver_GPIO_Set(ACT_BUZZER, ACT_OFF);
                isErrorTimerActive = false;
            }
            break;

        case STATE_AUTOFLUSH:
            Driver_GPIO_Set(ACT_BOMBA, ACT_ON);
            Driver_GPIO_Set(ACT_FLUSH, ACT_ON);
            Driver_GPIO_Set(ACT_SERVE, ACT_OFF);
            break;

        case STATE_PRESSURIZING:
            Driver_GPIO_Set(ACT_BOMBA, ACT_ON);
            break;

        case STATE_ERROR_COND:
            Driver_GPIO_Set(ACT_BOMBA, ACT_OFF);
            Driver_GPIO_Set(ACT_SERVE, ACT_OFF);
            Driver_GPIO_Set(ACT_FLUSH, ACT_OFF);
            Driver_GPIO_Set(ACT_BUZZER, ACT_ON);
            break;

        default:
            break;
    }
}

// Atualiza as informações no display 16x2
static void UpdateDisplay(void)
{
    SensorData_t sens = Middleware_Sensors_Get();
    RTC_Time_t   currentTime;

    switch (currentState)
    {
        case STATE_INIT:
            {
                SystemSettings_t *cfg = Middleware_Settings_Get();
                int8_t modelIdx = cfg->model_id;

                if (modelIdx < 0 || modelIdx >= NUM_MODELS)
                {
                    modelIdx = 0;
                }

                Driver_Display_SetCursor(0, 0);
                Driver_Display_Print(ModelNames[modelIdx]);
                Driver_Display_SetCursor(1, 0);
                Driver_Display_Print("Versao ");
                Driver_Display_Print(FIRMWARE_VERSION);
            }
            break;

        case STATE_IDLE:
            Driver_RTC_GetTime(&currentTime);

            Driver_Display_SetCursor(0, 0);
            Driver_Display_Print("Gehaka OS10LSE  ");
            Driver_Display_SetCursor(1, 0);

            ShowTime(currentTime);
						
            break;

        case STATE_SERVING:
            Driver_Display_SetCursor(0, 0);

            if (displayUnit == 0)
            {
                // Condutividade (µS/cm)
                if (sens.conductivity_uS > 200.0f)
                {
                    Driver_Display_Print("Leit.  > 200uS/cm");
                }
                else if (sens.conductivity_uS < 20.0f)
                {
                    Driver_Display_PrintFloat(sens.conductivity_uS, 2);
                    Driver_Display_Print(" uS/cm  ");
                }
                else
                {
                    Driver_Display_PrintFloat(sens.conductivity_uS, 1);
                    Driver_Display_Print(" uS/cm  ");
                }
            }
            else
            {
                // Resistividade (MO·cm)
                if (sens.conductivity_uS < 20.0f)
                {
                    Driver_Display_PrintFloat(sens.resistivity_Mohm, 2);
                    Driver_Display_Print(" MOhm*cm");
                }
                else
                {
                    Driver_Display_PrintFloat(sens.resistivity_Mohm, 3);
                    Driver_Display_Print(" MOhm*cm");
                }
            }

            // Linha 2: Temperatura + indicador de unidade
            Driver_Display_SetCursor(1, 0);
            Driver_Display_PrintFloat(sens.temperature_C, 1);
            Driver_Display_Print(" C    ");
            Driver_Display_Print(displayUnit == 0 ? "[uS]" : "[MO]");
            break;

        case STATE_AUTOFLUSH:
            Driver_Display_SetCursor(0, 0);
            Driver_Display_Print("AUTO-FLUSH");
            Driver_Display_SetCursor(1, 0);
            Driver_Display_Print("Aguarde...");
            break;

        case STATE_PRESSURIZING:
            Driver_Display_SetCursor(0, 0);
            Driver_Display_Print("PRESSURIZANDO");
            Driver_Display_SetCursor(1, 0);
            Driver_Display_Print("Aguarde...");
            break;

        case STATE_ERROR_COND:
            Driver_Display_SetCursor(0, 0);
            Driver_Display_Print("ERRO: COND. ALTA");
            Driver_Display_SetCursor(1, 0);
            Driver_Display_Print("Verif. Filtros");
            break;

        default:
            break;
    }
}

//Mostrador do relógio centralizado "----HH:MM:SS----"
static void ShowTime(RTC_Time_t currentTime)
{
		Driver_Display_Print("    "); //1234
		
		if (currentTime.hours < 10)
		{
				Driver_Display_Print("0");
		}
		Driver_Display_PrintInt(currentTime.hours);
		Driver_Display_Print(":");

		if (currentTime.minutes < 10)
		{
				Driver_Display_Print("0");
		}
		Driver_Display_PrintInt(currentTime.minutes);
		Driver_Display_Print(":");

		if (currentTime.seconds < 10)
		{
				Driver_Display_Print("0");
		}
		Driver_Display_PrintInt(currentTime.seconds);
}