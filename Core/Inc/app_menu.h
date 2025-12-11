/*
 * Nome do Arquivo: app_menu.h
 * Descrição: Máquina de estados da Interface de Usuário (Menu de Configuração)
 * Autor: Gabriel Agune
 */

#ifndef APP_MENU_H
#define APP_MENU_H

// ============================================================
// Includes
// ============================================================
#include <stdint.h>
#include <stdbool.h>

// ============================================================
// Tipos de Dados
// ============================================================

// Define o nível de acesso do menu a ser aberto
typedef enum
{
    MENU_TYPE_USER_SETUP,       // Acesso Menu
    MENU_TYPE_SERVICE           // Acesso Serviço
} MenuType_t;

// ============================================================
// Protótipos de Funções
// ============================================================

// Inicializa a máquina de estados do menu
void App_Menu_Init(MenuType_t type);

// Processa a lógica do menu. Retorno: true = Menu ativo; false = Sair do menu
bool App_Menu_Run(void);

#endif /* APP_MENU_H */