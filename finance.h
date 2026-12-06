#ifndef FINANCE_H
#define FINANCE_H

#define MAX_EXPENSES 200
#define MAX_CATS 10

typedef struct {
    char date[16];
    char category[32];
    double amount;
} Expense;

typedef struct {
    char category[32];
    double limit;
    double spent;
} CategoryStats;

int load_expenses(const char *filename, Expense list[], int *count);
void save_expenses(const char *filename, const Expense list[], int count);

double calc_total(const Expense list[], int count);
int find_max_expense(const Expense list[], int count);
int build_stats(const Expense list[], int count, CategoryStats stats[], int stat_count);

void ask_new_expense(Expense list[], int *count);

#endif