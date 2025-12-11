/*
 * Nome do Arquivo: app_report.h
 * Descrição: Geração de relatórios via serial
 * Autor: Gabriel Agune
 */

#ifndef APP_REPORT_H
#define APP_REPORT_H

// ============================================================
// Defines e Constantes
// ============================================================
#define FIRMWARE_VERSION        "0.00.001"
#define NUM_MODELS              4

// ============================================================
// Variáveis Externas
// ============================================================
extern const char *ModelNames[NUM_MODELS];

// ============================================================
// Protótipos de Funções
// ============================================================

// Envia relatório completo de configurações pela porta serial
void App_Report_Relatorio(void);

#endif /* APP_REPORT_H */