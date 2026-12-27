#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ledger.h"

void ledger_init(LedgerSystem* sys) {
    sys->count = 0;
    sys->next_id = 1;
    sys->monthly_budget = 15000.0; // 預設月預算
}

int ledger_add(LedgerSystem* sys, const char* date, int is_income, const char* category, double amount, const char* note) {
    if (sys->count >= MAX_RECORDS) return 0;
    Record* r = &sys->records[sys->count++];
    r->id = sys->next_id++;
    strncpy(r->date, date, sizeof(r->date) - 1);
    r->date[sizeof(r->date) - 1] = '\0';
    r->is_income = is_income;
    strncpy(r->category, category, sizeof(r->category) - 1);
    r->category[sizeof(r->category) - 1] = '\0';
    r->amount = amount;
    strncpy(r->note, note, sizeof(r->note) - 1);
    r->note[sizeof(r->note) - 1] = '\0';
    return r->id;
}

int ledger_delete(LedgerSystem* sys, int id) {
    int idx = -1;
    for (int i = 0; i < sys->count; i++) {
        if (sys->records[i].id == id) {
            idx = i;
            break;
        }
    }
    if (idx == -1) return 0;
    for (int i = idx; i < sys->count - 1; i++) {
        sys->records[i] = sys->records[i + 1];
    }
    sys->count--;
    return 1;
}

int ledger_update(LedgerSystem* sys, int id, const char* date, int is_income, const char* category, double amount, const char* note) {
    for (int i = 0; i < sys->count; i++) {
        if (sys->records[i].id == id) {
            Record* r = &sys->records[i];
            strncpy(r->date, date, sizeof(r->date) - 1);
            r->is_income = is_income;
            strncpy(r->category, category, sizeof(r->category) - 1);
            r->amount = amount;
            strncpy(r->note, note, sizeof(r->note) - 1);
            return 1;
        }
    }
    return 0;
}

static void print_record_row(const Record* r) {
    const char* type = r->is_income ? "\033[32m收入\033[0m" : "\033[31m支出\033[0m";
    printf("%-4d | %-10s | %s | %-8s | %9.0f | %s\n",
        r->id, r->date, type, r->category, r->amount, r->note);
}

void ledger_list_all(const LedgerSystem* sys) {
    if (sys->count == 0) {
        printf("\033[33m目前尚無任何帳目紀錄。\033[0m\n");
        return;
    }
    printf("ID   | 日期       | 類型 | 類別     |      金額 | 備註\n");
    printf("-------------------------------------------------------------\n");
    for (int i = 0; i < sys->count; i++) {
        print_record_row(&sys->records[i]);
    }
}

void ledger_search_keyword(const LedgerSystem* sys, const char* keyword) {
    int found = 0;
    printf("搜尋關鍵字 \"%s\" 的結果：\n", keyword);
    printf("ID   | 日期       | 類型 | 類別     |      金額 | 備註\n");
    printf("-------------------------------------------------------------\n");
    for (int i = 0; i < sys->count; i++) {
        if (strstr(sys->records[i].note, keyword) != NULL ||
            strstr(sys->records[i].category, keyword) != NULL) {
            print_record_row(&sys->records[i]);
            found++;
        }
    }
    if (!found) printf("\033[33m找不到符合的紀錄。\033[0m\n");
}

void ledger_filter(const LedgerSystem* sys, const char* month_prefix, const char* category) {
    int found = 0;
    printf("ID   | 日期       | 類型 | 類別     |      金額 | 備註\n");
    printf("-------------------------------------------------------------\n");
    for (int i = 0; i < sys->count; i++) {
        const Record* r = &sys->records[i];
        int match_month = (strlen(month_prefix) == 0 || strncmp(r->date, month_prefix, strlen(month_prefix)) == 0);
        int match_cat = (strlen(category) == 0 || strcmp(r->category, category) == 0);
        if (match_month && match_cat) {
            print_record_row(r);
            found++;
        }
    }
    if (!found) printf("\033[33m找不到符合條件的紀錄。\033[0m\n");
}

double ledger_get_monthly_expense(const LedgerSystem* sys, const char* month_prefix) {
    double sum = 0.0;
    for (int i = 0; i < sys->count; i++) {
        const Record* r = &sys->records[i];
        if (!r->is_income && strncmp(r->date, month_prefix, 7) == 0) {
            sum += r->amount;
        }
    }
    return sum;
}

int ledger_save(const LedgerSystem* sys, const char* filename) {
    FILE* fp = fopen(filename, "w");
    if (!fp) return 0;
    fprintf(fp, "%.2f %d\n", sys->monthly_budget, sys->next_id);
    for (int i = 0; i < sys->count; i++) {
        const Record* r = &sys->records[i];
        fprintf(fp, "%d|%s|%d|%s|%.2f|%s\n",
            r->id, r->date, r->is_income, r->category, r->amount, r->note);
    }
    fclose(fp);
    return 1;
}

int ledger_load(LedgerSystem* sys, const char* filename) {
    FILE* fp = fopen(filename, "r");
    if (!fp) return 0;
    sys->count = 0;
    if (fscanf(fp, "%lf %d\n", &sys->monthly_budget, &sys->next_id) != 2) {
        fclose(fp);
        return 0;
    }
    char line[256];
    while (fgets(line, sizeof(line), fp) && sys->count < MAX_RECORDS) {
        line[strcspn(line, "\r\n")] = '\0';
        Record* r = &sys->records[sys->count];
        char* tok = strtok(line, "|");
        if (!tok) continue;
        r->id = atoi(tok);
        tok = strtok(NULL, "|"); if (!tok) continue; strncpy(r->date, tok, sizeof(r->date) - 1);
        tok = strtok(NULL, "|"); if (!tok) continue; r->is_income = atoi(tok);
        tok = strtok(NULL, "|"); if (!tok) continue; strncpy(r->category, tok, sizeof(r->category) - 1);
        tok = strtok(NULL, "|"); if (!tok) continue; r->amount = atof(tok);
        tok = strtok(NULL, "|"); strncpy(r->note, tok ? tok : "", sizeof(r->note) - 1);
        sys->count++;
    }
    fclose(fp);
    return 1;
}