#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <windows.h>
#include <commdlg.h>
#include "ui.h"

#pragma comment(lib, "comdlg32.lib")

void ui_setup_console(void) {
    //SetConsoleOutputCP(65001); // 支援 UTF-8 中文顯示
    //SetConsoleCP(65001);
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD dwMode = 0;
    GetConsoleMode(hOut, &dwMode);
    SetConsoleMode(hOut, dwMode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
    SetConsoleTitleA("個人記帳與數據分析系統 (C Desktop App)");
}

void ui_clear_screen(void) {
    system("cls");
}

void ui_pause(void) {
    printf("\n按 Enter 鍵繼續...");
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
    getchar();
}

void ui_show_banner(const LedgerSystem* sys) {
    double income = 0, expense = 0;
    for (int i = 0; i < sys->count; i++) {
        if (sys->records[i].is_income) income += sys->records[i].amount;
        else expense += sys->records[i].amount;
    }
    double balance = income - expense;

    printf("\033[1;36m============================================================\033[0m\n");
    printf("\033[1;37m           個人記帳與數據分析系統 (Desktop Edition)          \033[0m\n");
    printf("\033[1;36m============================================================\033[0m\n");
    printf("  總筆數: %-4d | \033[32m總收入: %9.0f\033[0m | \033[31m總支出: %9.0f\033[0m | 結餘: \033[33m%9.0f\033[0m\n",
        sys->count, income, expense, balance);
    printf("  月預算上限: %.0f 元\n", sys->monthly_budget);
    printf("\033[1;36m------------------------------------------------------------\033[0m\n");
}

// Win32 API: MessageBox 超支彈窗預警
void ui_check_budget_alert(const LedgerSystem* sys, const char* month_prefix) {
    double spent = ledger_get_monthly_expense(sys, month_prefix);
    if (spent > sys->monthly_budget) {
        char msg[256];
        snprintf(msg, sizeof(msg),
            "警告！%s 支出已超過月預算上限！\n\n本月已支出：%.0f 元\n月預算上限：%.0f 元\n超支金額：%.0f 元",
            month_prefix, spent, sys->monthly_budget, spent - sys->monthly_budget);
        MessageBoxA(NULL, msg, "預算超支預警", MB_OK | MB_ICONWARNING | MB_SYSTEMMODAL);
    }
}

// Win32 API: GetSaveFileName 原生另存 CSV 視窗
void ui_export_csv_dialog(const LedgerSystem* sys) {
    char filename[MAX_PATH] = "ledger_report.csv";
    OPENFILENAMEA ofn;
    ZeroMemory(&ofn, sizeof(ofn));
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = NULL;
    ofn.lpstrFilter = "CSV Files (*.csv)\0*.csv\0All Files (*.*)\0*.*\0";
    ofn.lpstrFile = filename;
    ofn.nMaxFile = MAX_PATH;
    ofn.Flags = OFN_OVERWRITEPROMPT | OFN_PATHMUSTEXIST;
    ofn.lpstrDefExt = "csv";

    if (GetSaveFileNameA(&ofn)) {
        FILE* fp = fopen(filename, "w");
        if (!fp) {
            MessageBoxA(NULL, "匯出失敗：無法建立檔案。", "錯誤", MB_OK | MB_ICONERROR);
            return;
        }
        //fprintf(fp, "\xEF\xBB\xBF"); // 寫入 UTF-8 BOM 避免 Excel 開啟中文亂碼
        fprintf(fp, "ID,日期,類型,類別,金額,備註\n");
        for (int i = 0; i < sys->count; i++) {
            const Record* r = &sys->records[i];
            fprintf(fp, "%d,%s,%s,%s,%.2f,%s\n",
                r->id, r->date, r->is_income ? "收入" : "支出",
                r->category, r->amount, r->note);
        }
        fclose(fp);
        MessageBoxA(NULL, "CSV 報表已成功匯出！", "匯出完成", MB_OK | MB_ICONINFORMATION);
    }
    else {
        printf("已取消匯出。\n");
    }
}

// Demo 專用：一鍵生成測試假資料
void ui_generate_demo_data(LedgerSystem* sys) {
    ledger_add(sys, "2026-12-01", 1, "薪資", 35000, "12月打工與獎學金");
    ledger_add(sys, "2026-12-02", 0, "飲食", 180, "學校自助餐與飲料");
    ledger_add(sys, "2026-12-04", 0, "交通", 1200, "TPASS 月票儲值");
    ledger_add(sys, "2026-12-06", 0, "娛樂", 650, "週末看電影");
    ledger_add(sys, "2026-12-08", 0, "飲食", 220, "拉麵晚餐");
    ledger_add(sys, "2026-12-10", 0, "購物", 4500, "冬裝外套與球鞋");
    ledger_add(sys, "2026-12-14", 0, "飲食", 150, "早餐店三明治");
    ledger_add(sys, "2026-12-18", 0, "娛樂", 980, "Steam 冬季特賣遊戲");
    ledger_add(sys, "2026-12-22", 0, "購物", 8200, "新螢幕更換 (異常高額測試)");
    ledger_add(sys, "2026-12-25", 0, "飲食", 1200, "聖誕節聚餐");
    ledger_save(sys, DATA_FILE);
    printf("\033[32m已成功生成 10 筆 Demo 測試資料！\033[0m\n");
    ui_check_budget_alert(sys, "2026-12");
}