/*
 * Nome do Arquivo: app_operation.h
 * Descrição: Máquina de estados principal do sistema de tratamento de água
 * Autor: Gabriel Agune
 */

#ifndef APP_OPERATION_H
#define APP_OPERATION_H

// ============================================================
// Includes
// ============================================================
#include <stdint.h>
#include <stdbool.h>

// ============================================================
// Tipos de Dados
// ============================================================

typedef enum
{
    STATE_INIT,                        // Tela de inicialização
    STATE_IDLE,                        // Interação do Usuário
    STATE_SERVING,                     // Servindo água / Monitoramento
    STATE_AUTOFLUSH,                   // Limpeza automática
    STATE_PRESSURIZING,                // Pressurização do sistema
    STATE_ERROR_COND,                  // Erro de condutividade alta
    STATE_MENU                         // Menu de configurações
} SystemState_t;

// ============================================================
// Protótipos de Funções
// ============================================================

// Inicializa a aplicação, drivers e middlewares
void App_Operation_Init(void);

// Executa um ciclo da máquina de estados de operação do sistema
void App_Operation_Run(void);

#endif // APP_OPERATION_H