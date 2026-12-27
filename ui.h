#pragma once
#ifndef UI_H
#define UI_H

#include "ledger.h"

void ui_setup_console(void);
void ui_clear_screen(void);
void ui_pause(void);
void ui_show_banner(const LedgerSystem* sys);
void ui_check_budget_alert(const LedgerSystem* sys, const char* month_prefix);
void ui_export_csv_dialog(const LedgerSystem* sys);
void ui_generate_demo_data(LedgerSystem* sys);

#endif