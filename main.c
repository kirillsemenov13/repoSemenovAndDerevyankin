#include <stdio.h>
#include <stdlib.h>
#include "finance.h"

void print_summary(const Expense list[], int count, CategoryStats stats[], int stat_count) {
    double total = calc_total(list, count);
    int max_idx = find_max_expense(list, count);
    build_stats(list, count, stats, stat_count);

    printf("\n=== СВОДКА РАСХОДОВ ===\n");
    printf("%-15s %-18s %-22s %s\n", "Категория", "Сумма / Лимит", "Шкала", "Процент");
    printf("------------------------------------------------------------------\n");

    for (int i = 0; i < stat_count; i++) {
        double percent = (stats[i].limit > 0) ? (stats[i].spent / stats[i].limit) * 100.0 : 0.0;
        int filled = (int)(percent / 5.0);
        if (filled > 20) filled = 20;

        printf("%-15s %7.2f / %-7.2f  ", stats[i].category, stats[i].spent, stats[i].limit);

        for (int j = 0; j < 20; j++) {
            if (j < filled) printf("#");
            else printf(".");
        }
        printf("  %.0f%%", percent);

        if (stats[i].spent > stats[i].limit) {
            printf(" [!] ПРЕВЫШЕН ЛИМИТ!");
        }
        printf("\n");
    }

    printf("------------------------------------------------------------------\n");
    printf("Итого потрачено: %.2f руб.\n", total);
    if (max_idx >= 0 && max_idx < count) {
        printf("Самая крупная трата: %.2f руб. (%s, %s)\n",
               list[max_idx].amount, list[max_idx].category, list[max_idx].date);
    }
    printf("=======================\n\n");
}

int main(void) {
    Expense list[MAX_EXPENSES];
    int count = 0;

    CategoryStats stats[MAX_CATS] = {
        {"Еда", 5000.0, 0.0},
        {"Транспорт", 1500.0, 0.0},
        {"Развлечения", 1000.0, 0.0},
        {"Другое", 2000.0, 0.0}
    };
    int stat_count = 4;

    load_expenses("budget.txt", list, &count);

    int choice = -1;
    while (choice != 0) {
        printf("1. Показать сводку и лимиты\n");
        printf("2. Добавить новую трату\n");
        printf("0. Сохранить и выйти\n");
        printf("Выберите действие: ");

        if (scanf("%d", &choice) != 1) {
            printf("Ошибка: введите число от 0 до 2!\n\n");
            while (getchar() != '\n');
            continue;
        }

        switch (choice) {
            case 1:
                print_summary(list, count, stats, stat_count);
                break;
            case 2:
                ask_new_expense(list, &count);
                break;
            case 0:
                save_expenses("budget.txt", list, count);
                printf("Данные сохранены в budget.txt. Выход.\n");
                break;
            default:
                printf("Неизвестная команда.\n\n");
        }
    }

    return 0;
}
