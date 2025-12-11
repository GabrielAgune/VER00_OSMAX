/*
 * Nome do Arquivo: app_menu.c
 * Descrição: Implementação da Interface de Usuário (Menu/Serviço)
 * Autor: Gabriel Agune
 */

#include "app_menu.h"
#include "app_report.h"
#include "driver_display.h"
#include "driver_teclado.h"
#include "driver_gpio.h"
#include "driver_rtc.h"
#include "middleware_settings.h"
#include "middleware_sensors.h"
#include "main.h"
#include "iwdg.h"
#include "app_utils.h"
#include <stdio.h>
#include <string.h>

// ============================================================
// Defines e Constantes
// ============================================================
#define MAX_MENU_ITEMS          12
#define VIEW_REFRESH_RATE       500

// ============================================================
// Tipos de Dados Privados
// ============================================================

// Tipos de comportamento dos itens do menu
typedef enum
{
    ITEM_TYPE_FLOAT,
    ITEM_TYPE_ACTION,
    ITEM_TYPE_VIEW
} ItemType_t;

// Callback para ações específicas
typedef void (*MenuActionCallback)(void);

// Estrutura de um item do menu
typedef struct
{
    const char          *label;             // Nome que aparece no LCD
    const char          *unit;              // Unidade se possuir
    ItemType_t          type;               // Comportamento (Editar número, executar função ou só leitura)
    float               *p_value;           // Ponteiro para a váriavel na memória (SystemSettings)
    float               min_val;            // Límite mínimo para edição
    float               max_val;            // Límite máximo para edição
    float               step;               // Passo (ex: 0.1, 0.01, 1, etc)
    uint8_t             decimals;           // Casas decimais para exibição
    MenuActionCallback  actionCallback;     // Ponteiro para executar ação se necessário
} MenuItem_t;

// Estados internos da FSM do Menu
typedef enum
{
    STATE_NAV,          // Navegando no Menu
    STATE_EDIT,         // Editar algo
    STATE_MSG           // Retorno de mensagem ao sair (ex: salvo, selecionado...)
} MenuInternalState_t;

// ============================================================
// Variáveis Privadas
// ============================================================
static MenuItem_t           menuTable[MAX_MENU_ITEMS];
static uint8_t              numItems            = 0;
static uint8_t              currentItemIndex    = 0;
static MenuInternalState_t  internalState       = STATE_NAV;
static float                tempEditValue       = 0.0f;
static bool                 screenDirty         = true;
static uint32_t             msgTimer            = 0;

// ============================================================
// Protótipos de Funções Privadas
// ============================================================
static void     BuildUserMenu(void);
static void     BuildServiceMenu(void);
static void     AddItem(const char* lbl, const char* unt, ItemType_t type, float* ptr, float min, float max, float step, uint8_t dec, MenuActionCallback cb);

// Ações Específicas
static void     Action_SetClock(void);
static void     Action_Despressurizar(void);
static void     Action_PresetMem(void);
static void     Action_CalibrateCond(void);
static void     Action_CalibrateTemp(void);
static void     Action_SelectModel(void);
static void     Show_SensorsValue(void);

// ============================================================
// Implementações Públicas
// ============================================================

// Inicializa o menu
void App_Menu_Init(MenuType_t type)
{
    RTC_Time_t now;

    numItems         = 0;
    currentItemIndex = 0;
    internalState    = STATE_NAV;
    screenDirty      = true;

    Driver_RTC_GetTime(&now);

    if (type == MENU_TYPE_USER_SETUP)
    {
        BuildUserMenu();
    }
    else
    {
        BuildServiceMenu();
    }

    Driver_Display_Clear();
}

// Executa a máquina de estados principal do menu
bool App_Menu_Run(void)
{
    static KeyCode_t lastKey  = KEY_NONE;
    KeyCode_t        currKey  = Driver_Teclado_Read();
    KeyCode_t        eventKey = KEY_NONE;
    MenuItem_t       *item;

    if (currKey != KEY_NONE && lastKey == KEY_NONE)
    {
        eventKey    = currKey;
        screenDirty = true;
    }
    lastKey = currKey;

    item = &menuTable[currentItemIndex];

    if (internalState == STATE_NAV && item->type == ITEM_TYPE_VIEW)
    {
        static uint32_t viewTimer = 0;
        if (HAL_GetTick() - viewTimer > VIEW_REFRESH_RATE)
        {
            screenDirty = true;
            viewTimer   = HAL_GetTick();
        }
    }

    switch (internalState)
    {
        case STATE_NAV:
            if (eventKey == KEY_ESC)
            {
                App_Report_Relatorio();
                return false;
            }

            if (eventKey == KEY_DIR)
            {
                currentItemIndex = increase(currentItemIndex, numItems);
            }
            else if (eventKey == KEY_ESQ)
            {
                currentItemIndex = decrease(currentItemIndex, numItems);
            }
            else if (eventKey == KEY_SIM)
            {
                if (item->type == ITEM_TYPE_ACTION)
                {
                    if (item->actionCallback)
                    {
                        item->actionCallback();
                    }
                    screenDirty = true;
                }
                else if (item->type != ITEM_TYPE_VIEW)
                {
                    tempEditValue = *item->p_value;
                    internalState = STATE_EDIT;
                }
            }
            break;

        case STATE_EDIT:
            if (eventKey == KEY_ESC)
            {
                internalState = STATE_NAV;
            }
            else if (eventKey == KEY_SIM)
            {
                *item->p_value = tempEditValue;
                Middleware_Settings_Save();
                internalState = STATE_MSG;
                msgTimer      = HAL_GetTick();
            }
            else if (eventKey == KEY_DIR)
            {
								tempEditValue = step_Increase(tempEditValue, item->step, item->min_val, item->max_val);
            }
            else if (eventKey == KEY_ESQ)
            {
                tempEditValue = step_Decrease(tempEditValue, item->step, item->min_val, item->max_val);
            }
            break;

        case STATE_MSG:
            if ((HAL_GetTick() - msgTimer) > 1500 || eventKey != KEY_NONE)
            {
                internalState = STATE_NAV;
                screenDirty   = true;
            }
            break;
    }

    if (screenDirty)
    {
        Driver_Display_Clear();

        if (internalState == STATE_NAV)
        {
            Driver_Display_SetCursor(0, 0);
            Driver_Display_PrintInt(currentItemIndex + 1);
            Driver_Display_Print(". ");
            Driver_Display_Print(item->label);

            Driver_Display_SetCursor(1, 0);

            if (item->type == ITEM_TYPE_ACTION)
            {
                Driver_Display_Print("Tecle SIM >>");
            }
            else if (item->type == ITEM_TYPE_VIEW)
            {
                Show_SensorsValue();
            }
            else
            {
                Driver_Display_PrintFloat(*item->p_value, item->decimals);
                Driver_Display_Print(item->unit);
            }
        }
        else if (internalState == STATE_EDIT)
        {
            Driver_Display_SetCursor(0, 0);
            Driver_Display_Print("Ajustar Valor:");

            Driver_Display_SetCursor(1, 0);
            Driver_Display_Print("> ");
            Driver_Display_PrintFloat(tempEditValue, item->decimals);
        }
        else if (internalState == STATE_MSG)
        {
            Driver_Display_SetCursor(0, 4);
            Driver_Display_Print("SALVO!");
        }

        screenDirty = false;
    }

    return true;
}

// ============================================================
// Funções Privadas
// ============================================================

// Adiciona um novo item à tabela de menu verificando limites do array
static void AddItem(const char* lbl, const char* unt, ItemType_t type, float* ptr, float min, float max, float step, uint8_t dec, MenuActionCallback cb)
{
    if (numItems >= MAX_MENU_ITEMS)
    {
        return;
    }

    menuTable[numItems].label          = lbl;
    menuTable[numItems].unit           = unt;
    menuTable[numItems].type           = type;
    menuTable[numItems].p_value        = ptr;
    menuTable[numItems].min_val        = min;
    menuTable[numItems].max_val        = max;
    menuTable[numItems].step           = step;
    menuTable[numItems].decimals       = dec;
    menuTable[numItems].actionCallback = cb;

    numItems++;
}

// Constrói a lista de opções para o usuário final
static void BuildUserMenu(void)
{
    SystemSettings_t *cfg = Middleware_Settings_Get();

    AddItem("Ajustar Relogio", "",   ITEM_TYPE_ACTION, NULL,                  0,    0,      0,    0, Action_SetClock);
    AddItem("Set-Point",       "uS", ITEM_TYPE_FLOAT,  &cfg->set_point,       0.1f, 200.0f, 0.1f, 1, NULL);
    AddItem("Coef. Temp",      "%",  ITEM_TYPE_FLOAT,  &cfg->coef_temp,       0.0f, 10.0f,  0.1f, 1, NULL);
    AddItem("T. Auto Flush",   "s",  ITEM_TYPE_FLOAT,  &cfg->time_auto_flush, 1,    60,     1,    0, NULL);
    AddItem("T. Pressuriza",   "s",  ITEM_TYPE_FLOAT,  &cfg->time_pressurize, 1,    60,     1,    0, NULL);
    AddItem("Despressuriza",   "",   ITEM_TYPE_ACTION, NULL,                  0,    0,      0,    0, Action_Despressurizar);
}

// Constrói a lista de opções para o menu de serviço técnico
static void BuildServiceMenu(void)
{
    SystemSettings_t *cfg = Middleware_Settings_Get();

    AddItem("Leitura Sensor", "",  ITEM_TYPE_VIEW,   NULL,            0,    0,     0,     0, NULL);
    AddItem("Calib. Condut.", "",  ITEM_TYPE_ACTION, NULL,            0,    0,     0,     0, Action_CalibrateCond);
    AddItem("Calib. Temp.",   "",  ITEM_TYPE_ACTION, NULL,            0,    0,     0,     0, Action_CalibrateTemp);
    AddItem("K Celula",       "",  ITEM_TYPE_FLOAT,  &cfg->k_celula,  0.1f, 10.0f, 0.01f, 3, NULL);
    AddItem("Temp. Fixa",     "C", ITEM_TYPE_FLOAT,  &cfg->temp_fixa, 0,    100,   1,     1, NULL);
    AddItem("Selec. Modelo",  "",  ITEM_TYPE_ACTION, NULL,            0,    0,     0,     0, Action_SelectModel);
    AddItem("Reset Fabrica",  "",  ITEM_TYPE_ACTION, NULL,            0,    0,     0,     0, Action_PresetMem);
}

// Ajuste de horas, minutos e segundos
static void Action_SetClock(void)
{
    RTC_Time_t now;
    uint8_t     edit_h;
    uint8_t     edit_m;
    uint8_t     edit_s;
    uint8_t     step = 0;
    char        buffer[17];
    bool        needs_refresh = true;

    Driver_RTC_GetTime(&now);
    edit_h = now.hours;
    edit_m = now.minutes;
    edit_s = now.seconds;

    Driver_Display_Clear();

    while (Driver_Teclado_Read() != KEY_NONE)
    {
        HAL_IWDG_Refresh(&hiwdg);
    }

    while (step < 3)
    {
        HAL_IWDG_Refresh(&hiwdg);

        KeyCode_t key = Driver_Teclado_Read();
        static KeyCode_t last_key = KEY_NONE;

        if (needs_refresh)
        {
            Driver_Display_SetCursor(0, 0);
            Driver_Display_Print("Ajustar Hora:");

            Driver_Display_SetCursor(1, 0);
            sprintf(buffer, "%c%02u:%c%02u:%c%02u   ",
                    (step == 0) ? '>' : ' ', edit_h,
                    (step == 1) ? '>' : ' ', edit_m,
                    (step == 2) ? '>' : ' ', edit_s);
            Driver_Display_Print(buffer);

            needs_refresh = false;
        }

        if (key != KEY_NONE && last_key == KEY_NONE)
        {
            needs_refresh = true;

            if (key == KEY_ESC)
            {
                return;
            }
            if (key == KEY_SIM)
            {
                step++;
            }

            if (key == KEY_DIR)
            {
                if (step == 0)
                {
                    edit_h = increase(edit_h, 24);
                }
                else if (step == 1)
                {
                    edit_m = increase(edit_m, 60);
                }
                else
                {
                    edit_s = increase(edit_s, 60);
                }
            }

            if (key == KEY_ESQ)
            {
                if (step == 0)
                {
                    edit_h = decrease(edit_h, 24);
                }
                else if (step == 1)
                {
                    edit_m = decrease(edit_m, 60);
                }
                else
                {
                    edit_s = decrease(edit_s, 60);
                }
            }
        }
        last_key = key;
        HAL_Delay(50);
    }

    Driver_Display_Clear();
    Driver_Display_Print("Salvando...");

    Driver_RTC_SetTime((uint8_t)edit_h, (uint8_t)edit_m, (uint8_t)edit_s);
    HAL_Delay(1000);
}

// Executa a sequência de despressurização do sistema
static void Action_Despressurizar(void)
{
    Driver_Display_Clear();
    Driver_Display_Print("Feche Ent. Agua");
    Driver_Display_SetCursor(1, 0);
    Driver_Display_Print("Tecle SIM...");

    while (Driver_Teclado_Read() != KEY_SIM)
    {
        HAL_IWDG_Refresh(&hiwdg);
        HAL_Delay(50);
    }

    Driver_Display_Clear();
    Driver_Display_Print("Despressurizando");
    Driver_Display_SetCursor(1, 0);
    Driver_Display_Print("Aguarde 10s...");
		
		Driver_GPIO_Set(ACT_BOMBA, ACT_OFF); 
    Driver_GPIO_Set(ACT_SERVE, ACT_ON);
    Driver_GPIO_Set(ACT_FLUSH, ACT_ON);

    for (int i = 0; i < 100; i++)
    {
        HAL_Delay(100);
        HAL_IWDG_Refresh(&hiwdg);
    }
		
		Driver_GPIO_Set(ACT_BOMBA, ACT_OFF); 
    Driver_GPIO_Set(ACT_SERVE, ACT_OFF);
    Driver_GPIO_Set(ACT_FLUSH, ACT_OFF);

    Driver_GPIO_Set(ACT_BUZZER, ACT_ON);
    HAL_Delay(500);
    Driver_GPIO_Set(ACT_BUZZER, ACT_OFF);
}

// Reseta todas as configurações para os valores padrão
static void Action_PresetMem(void)
{
    Driver_Display_Clear();
    Driver_Display_Print("Resetando...");

    Middleware_Settings_LoadDefaults();
    Middleware_Settings_Save();

    HAL_Delay(1000);

    Driver_Display_SetCursor(1, 0);
    Driver_Display_Print("Concluido!");
    HAL_Delay(1000);
}

// Realiza a calibração de dois pontos da condutividade
static void Action_CalibrateCond(void)
{
    SystemSettings_t *cfg = Middleware_Settings_Get();
    float cond_0, cond_1;

    // Salva valores antigos caso falhe
    float old_gain = cfg->condut_ganho;
    float old_zero = cfg->condut_zero;
    float old_coef = cfg->coef_temp;

    cfg->coef_temp    = 0.0f;
    cfg->condut_zero  = 0.0f;
    cfg->condut_ganho = 1.0f;

    // ---------------------------------------------------------
    // PONTO 1: 0.10 uS
    // ---------------------------------------------------------
    Driver_Display_Clear();
    Driver_Display_SetCursor(0, 0);
    Driver_Display_Print("Selecione Jig na");
    Driver_Display_SetCursor(1, 0);
    Driver_Display_Print("Condut.=  0.10uS");

    while (Driver_Teclado_Read() != KEY_NONE)
    {
        HAL_IWDG_Refresh(&hiwdg);
    }
    while (Driver_Teclado_Read() != KEY_SIM)
    {
        HAL_IWDG_Refresh(&hiwdg);
    }

    Driver_Display_Clear();
    Driver_Display_SetCursor(1, 0);
    Driver_Display_Print("Tecle SIM seguir");

    // Loop de leitura até apertar SIM
    while (Driver_Teclado_Read() != KEY_NONE)
    {
        HAL_IWDG_Refresh(&hiwdg);
    }
    while (Driver_Teclado_Read() != KEY_SIM)
    {
        HAL_IWDG_Refresh(&hiwdg);
        Middleware_Sensors_Update(); // Atualiza valor
        SensorData_t dat = Middleware_Sensors_Get();

        char buff[17];
        sprintf(buff, "Cond.=%7.2fuS", dat.conductivity_uS);
        Driver_Display_SetCursor(0, 0);
        Driver_Display_Print(buff);
        HAL_Delay(10);
    }

    cond_0 = Middleware_Sensors_Get().conductivity_uS;


    // ---------------------------------------------------------
    // PONTO 2: 100.00 uS
    // ---------------------------------------------------------
    Driver_Display_Clear();
    Driver_Display_SetCursor(0, 0);
    Driver_Display_Print("Selecione Jig na");
    Driver_Display_SetCursor(1, 0);
    Driver_Display_Print("Condut.=100.00uS");

    while (Driver_Teclado_Read() != KEY_NONE)
    {
        HAL_IWDG_Refresh(&hiwdg);
    }
    while (Driver_Teclado_Read() != KEY_SIM)
    {
        HAL_IWDG_Refresh(&hiwdg);
    }

    Driver_Display_Clear();
    Driver_Display_SetCursor(1, 0);
    Driver_Display_Print("Tecle SIM seguir");

    // Loop de leitura até apertar SIM
    while (Driver_Teclado_Read() != KEY_NONE)
    {
        HAL_IWDG_Refresh(&hiwdg);
    }
    while (Driver_Teclado_Read() != KEY_SIM)
    {
        HAL_IWDG_Refresh(&hiwdg);
        Middleware_Sensors_Update();
        SensorData_t dat = Middleware_Sensors_Get();

        char buff[17];
        sprintf(buff, "Cond.=%7.2fuS", dat.conductivity_uS);
        Driver_Display_SetCursor(0, 0);
        Driver_Display_Print(buff);
        HAL_Delay(10);
    }

    cond_1 = Middleware_Sensors_Get().conductivity_uS;

    // ---------------------------------------------------------
    // CÁLCULO
    // ---------------------------------------------------------
    if ((cond_1 - cond_0) > 0.001f)
    {
        cfg->condut_ganho = 99.9f / (cond_1 - cond_0);
        cfg->condut_zero  = 0.1f - (cond_0 * cfg->condut_ganho);

        // Restaura coef temp
        cfg->coef_temp = old_coef;

        Middleware_Settings_Save();
        Driver_Display_Clear();
        Driver_Display_Print("    Salvo OK    ");
    }
    else
    {
        // Restaura valores anteriores se deu erro
        cfg->condut_ganho = old_gain;
        cfg->condut_zero  = old_zero;
        cfg->coef_temp    = old_coef;
        Driver_Display_Clear();
        Driver_Display_Print("Erro Calibracao");
    }
    HAL_Delay(1000);
}

// Realiza a calibração de dois pontos de temperatura (igual sistema legado)
static void Action_CalibrateTemp(void)
{
    SystemSettings_t *cfg = Middleware_Settings_Get();
    float temp_0, temp_1;

    float old_gain = cfg->temp_ganho;
    float old_zero = cfg->temp_zero;

    cfg->temp_zero  = 0.0f;
    cfg->temp_ganho = 1.0f;

    // ---------------------------------------------------------
    // PONTO 1: 20C
    // ---------------------------------------------------------
    Driver_Display_Clear();
    Driver_Display_SetCursor(0, 0);
    Driver_Display_Print("Selecione Jig na");
    Driver_Display_SetCursor(1, 0);
    Driver_Display_Print("Temp.= 20C, NTC");

    while (Driver_Teclado_Read() != KEY_NONE)
    {
        HAL_IWDG_Refresh(&hiwdg);
    }
		
    while (Driver_Teclado_Read() != KEY_SIM)
    {
        HAL_IWDG_Refresh(&hiwdg);
    }

    Driver_Display_Clear();
    Driver_Display_SetCursor(1, 0);
    Driver_Display_Print("Tecle SIM seguir");

    while (Driver_Teclado_Read() != KEY_NONE)
    {
        HAL_IWDG_Refresh(&hiwdg);
    }
		
    while (Driver_Teclado_Read() != KEY_SIM)
    {
        HAL_IWDG_Refresh(&hiwdg);
        Middleware_Sensors_Update();
        SensorData_t dat = Middleware_Sensors_Get();

        char buff[17];
        sprintf(buff, "Temp.=%6.1fC", dat.temperature_C);
        Driver_Display_SetCursor(0, 0);
        Driver_Display_Print(buff);
        HAL_Delay(10);
    }
		
    temp_0 = Middleware_Sensors_Get().temperature_C;

    // ---------------------------------------------------------
    // PONTO 2: 40C
    // ---------------------------------------------------------
    Driver_Display_Clear();
    Driver_Display_SetCursor(0, 0);
    Driver_Display_Print("Selecione Jig na");
    Driver_Display_SetCursor(1, 0);
    Driver_Display_Print("Temp.= 40C, NTC");

    while (Driver_Teclado_Read() != KEY_NONE)
    {
        HAL_IWDG_Refresh(&hiwdg);
    }
    while (Driver_Teclado_Read() != KEY_SIM)
    {
        HAL_IWDG_Refresh(&hiwdg);
    }

    Driver_Display_Clear();
    Driver_Display_SetCursor(1, 0);
    Driver_Display_Print("Tecle SIM seguir");

    while (Driver_Teclado_Read() != KEY_NONE)
    {
        HAL_IWDG_Refresh(&hiwdg);
    }
		
    while (Driver_Teclado_Read() != KEY_SIM)
    {
        HAL_IWDG_Refresh(&hiwdg);
        Middleware_Sensors_Update();
        SensorData_t dat = Middleware_Sensors_Get();

        char buff[17];
        sprintf(buff, "Temp.=%6.1fC", dat.temperature_C);
        Driver_Display_SetCursor(0, 0);
        Driver_Display_Print(buff);
        HAL_Delay(10);
    }
		
    temp_1 = Middleware_Sensors_Get().temperature_C;

    // ---------------------------------------------------------
    // CÁLCULO
    // ---------------------------------------------------------
    if ((temp_1 - temp_0) > 0.1f)
    {
        cfg->temp_ganho = 20.0f / (temp_1 - temp_0);
        cfg->temp_zero  = 20.0f - (temp_0 * cfg->temp_ganho);

        Middleware_Settings_Save();
        Driver_Display_Clear();
        Driver_Display_Print("    Salvo OK    ");
    }
    else
    {
        cfg->temp_ganho = old_gain;
        cfg->temp_zero  = old_zero;
        Driver_Display_Clear();
        Driver_Display_Print("Erro Calibracao");
    }
    HAL_Delay(1000);
}

// Permite a seleção do modelo do equipamento
static void Action_SelectModel(void)
{
    SystemSettings_t *cfg = Middleware_Settings_Get();
    int8_t model = cfg->model_id;
    bool needs_refresh = true;

    if (model < 0 || model >= NUM_MODELS)
    {
        model = 0;
    }

    Driver_Display_Clear();

    while (Driver_Teclado_Read() != KEY_NONE)
    {
        HAL_IWDG_Refresh(&hiwdg);
    }

    while (1)
    {
        HAL_IWDG_Refresh(&hiwdg);

        KeyCode_t key = Driver_Teclado_Read();
        static KeyCode_t last_key = KEY_NONE;

        if (needs_refresh)
        {
            Driver_Display_SetCursor(0, 0);
            Driver_Display_Print(ModelNames[model]);
            Driver_Display_SetCursor(1, 0);
            Driver_Display_Print("< ESQ SIM DIR >");
            needs_refresh = false;
        }

        if (key != KEY_NONE && last_key == KEY_NONE)
        {
            needs_refresh = true;

            if (key == KEY_ESC)
            {
                return;
            }

            if (key == KEY_SIM)
            {
                cfg->model_id = model;
                Middleware_Settings_Save();

                Driver_Display_Clear();
                Driver_Display_Print("Modelo Salvo!");
                HAL_Delay(1000);
                return;
            }

            if (key == KEY_DIR)
            {
                model = (int8_t)increase((uint8_t)model, NUM_MODELS);
            }

            if (key == KEY_ESQ)
            {
                model = (int8_t)decrease((uint8_t)model, NUM_MODELS);
            }
        }

        last_key = key;
        HAL_Delay(50);
    }
}

// Renderiza os valores atuais dos sensores no display
static void Show_SensorsValue(void)
{
    SensorData_t dat = Middleware_Sensors_Get();
    char buff[17];

    sprintf(buff, "C:%.2f T:%.1f", dat.conductivity_uS, dat.temperature_C);
    Driver_Display_Print(buff);
}