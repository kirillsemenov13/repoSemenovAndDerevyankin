#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "finance.h"

// Чтение трат из файла с проверкой ошибок (пустой файл, битые строки)
int load_expenses(const char *filename, Expense list[], int *count) {
    FILE *file = fopen(filename, "r");
    *count = 0;

    if (!file) {
        printf("Файл %s не найден. Будет создан новый при сохранении.\n", filename);
        return 0;
    }

    char line[256];
    int line_num = 0;

    while (fgets(line, sizeof(line), file)) {
        line_num++;
        if (line[0] == '\n' || line[0] == '\r') continue;

        Expense temp;
        if (sscanf(line, "%15s %31s %lf", temp.date, temp.category, &temp.amount) == 3 && temp.amount >= 0) {
            if (*count < MAX_EXPENSES) {
                list[*count] = temp;
                (*count)++;
            }
        } else {
            printf("Предупреждение: битая строка %d в файле %s пропущена.\n", line_num, filename);
        }
    }

    if (*count == 0) {
        printf("Файл %s пуст или не содержит корректных записей.\n", filename);
    } else {
        printf("Успешно загружено записей: %d\n\n", *count);
    }

    fclose(file);
    return 1;
}

// Сохранение всех трат в файл при выходе
void save_expenses(const char *filename, const Expense list[], int count) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        printf("Ошибка: не удалось открыть %s для записи!\n", filename);
        return;
    }

    for (int i = 0; i < count; i++) {
        fprintf(file, "%s %s %.2f\n", list[i].date, list[i].category, list[i].amount);
    }

    fclose(file);
}

// Подсчёт общей суммы всех расходов
double calc_total(const Expense list[], int count) {
    double total = 0.0;
    for (int i = 0; i < count; i++) {
        total += list[i].amount;
    }
    return total;
}

// Поиск индекса самой крупной траты (-1, если список пуст)
int find_max_expense(const Expense list[], int count) {
    if (count <= 0) return -1;

    int max_idx = 0;
    for (int i = 1; i < count; i++) {
        if (list[i].amount > list[max_idx].amount) {
            max_idx = i;
        }
    }
    return max_idx;
}

// Распределение сумм по категориям для сводки
int build_stats(const Expense list[], int count, CategoryStats stats[], int stat_count) {
    for (int j = 0; j < stat_count; j++) {
        stats[j].spent = 0.0;
    }

    for (int i = 0; i < count; i++) {
        int found = 0;
        for (int j = 0; j < stat_count; j++) {
            if (strcmp(list[i].category, stats[j].category) == 0) {
                stats[j].spent += list[i].amount;
                found = 1;
                break;
            }
        }
        // Если категория нестандартная, записываем в последнюю ("Другое")
        if (!found && stat_count > 0) {
            stats[stat_count - 1].spent += list[i].amount;
        }
    }
    return stat_count;
}

// Запрос и добавление новой траты с проверкой ввода
void ask_new_expense(Expense list[], int *count) {
    if (*count >= MAX_EXPENSES) {
        printf("Ошибка: достигнут лимит записей!\n\n");
        return;
    }

    Expense temp;
    printf("Введите дату (например, 06.12.2026): ");
    scanf("%15s", temp.date);

    printf("Введите категорию (Еда, Транспорт, Развлечения, Другое): ");
    scanf("%31s", temp.category);

    printf("Введите сумму: ");
    if (scanf("%lf", &temp.amount) != 1 || temp.amount < 0) {
        printf("Ошибка: сумма должна быть положительным числом!\n\n");
        while (getchar() != '\n');
        return;
    }

    list[*count] = temp;
    (*count)++;
    printf("Трата успешно добавлена!\n\n");
}
