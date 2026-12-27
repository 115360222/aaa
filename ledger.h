#pragma once
#ifndef LEDGER_H
#define LEDGER_H

#define MAX_RECORDS 500
#define MAX_STR 64
#define DATA_FILE "ledger_data.txt"

typedef struct {
    int id;
    char date[16];      // 格式: YYYY-MM-DD
    int is_income;      // 1 = 收入, 0 = 支出
    char category[32];  // 飲食, 交通, 娛樂, 購物, 薪資, 其他
    double amount;
    char note[MAX_STR];
} Record;

typedef struct {
    Record records[MAX_RECORDS];
    int count;
    int next_id;
    double monthly_budget;
} LedgerSystem;

void ledger_init(LedgerSystem* sys);
int ledger_add(LedgerSystem* sys, const char* date, int is_income, const char* category, double amount, const char* note);
int ledger_delete(LedgerSystem* sys, int id);
int ledger_update(LedgerSystem* sys, int id, const char* date, int is_income, const char* category, double amount, const char* note);
void ledger_list_all(const LedgerSystem* sys);
void ledger_search_keyword(const LedgerSystem* sys, const char* keyword);
void ledger_filter(const LedgerSystem* sys, const char* month_prefix, const char* category);
double ledger_get_monthly_expense(const LedgerSystem* sys, const char* month_prefix);
int ledger_save(const LedgerSystem* sys, const char* filename);
int ledger_load(LedgerSystem* sys, const char* filename);

#endif