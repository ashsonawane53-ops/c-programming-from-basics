#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DATA_FILE "expenses.dat"

typedef struct {
    int id;
    char date[11];        // Format: YYYY-MM-DD
    char category[32];
    char description[64];
    double amount;
} Expense;

/* --- Input & String Helpers --- */

void read_line(char *buffer, size_t size) {
    if (fgets(buffer, (int)size, stdin) != NULL) {
        size_t len = strlen(buffer);
        if (len > 0 && buffer[len - 1] == '\n') {
            buffer[len - 1] = '\0';
        } else {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF);
        }
    } else {
        buffer[0] = '\0';
    }
}

int read_int(const char *prompt) {
    char buf[32];
    char *endptr;
    while (1) {
        printf("%s", prompt);
        read_line(buf, sizeof(buf));
        if (buf[0] == '\0') continue;
        long val = strtol(buf, &endptr, 10);
        if (*endptr == '\0') {
            return (int)val;
        }
        printf("Invalid number. Please enter an integer.\n");
    }
}

double read_double(const char *prompt) {
    char buf[32];
    char *endptr;
    while (1) {
        printf("%s", prompt);
        read_line(buf, sizeof(buf));
        if (buf[0] == '\0') continue;
        double val = strtod(buf, &endptr);
        if (*endptr == '\0' && val >= 0.0) {
            return val;
        }
        printf("Invalid amount. Enter a non-negative number.\n");
    }
}

int equals_ignore_case(const char *a, const char *b) {
    while (*a && *b) {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b)) {
            return 0;
        }
        a++;
        b++;
    }
    return *a == *b;
}

/* --- Storage Management --- */

Expense *load_expenses(size_t *count, size_t *capacity, int *next_id) {
    FILE *fp = fopen(DATA_FILE, "rb");
    *count = 0;
    *capacity = 10;
    *next_id = 1;

    Expense *list = malloc(*capacity * sizeof(Expense));
    if (!list) {
        perror("Memory allocation failed");
        exit(EXIT_FAILURE);
    }

    if (!fp) {
        return list;
    }

    Expense temp;
    while (fread(&temp, sizeof(Expense), 1, fp) == 1) {
        if (*count >= *capacity) {
            *capacity *= 2;
            Expense *resized = realloc(list, *capacity * sizeof(Expense));
            if (!resized) {
                perror("Memory reallocation failed");
                free(list);
                fclose(fp);
                exit(EXIT_FAILURE);
            }
            list = resized;
        }
        list[(*count)++] = temp;
        if (temp.id >= *next_id) {
            *next_id = temp.id + 1;
        }
    }

    fclose(fp);
    return list;
}

void save_expenses(const Expense *list, size_t count) {
    FILE *fp = fopen(DATA_FILE, "wb");
    if (!fp) {
        perror("Failed to open data file for saving");
        return;
    }
    if (count > 0) {
        fwrite(list, sizeof(Expense), count, fp);
    }
    fclose(fp);
}

/* --- Core Operations --- */

void add_expense(Expense **list, size_t *count, size_t *capacity, int *next_id) {
    if (*count >= *capacity) {
        *capacity *= 2;
        Expense *resized = realloc(*list, *capacity * sizeof(Expense));
        if (!resized) {
            perror("Memory reallocation failed");
            return;
        }
        *list = resized;
    }

    Expense e;
    e.id = (*next_id)++;

    printf("Date (YYYY-MM-DD): ");
    read_line(e.date, sizeof(e.date));

    printf("Category (e.g., Food, Rent, Travel): ");
    read_line(e.category, sizeof(e.category));

    printf("Description: ");
    read_line(e.description, sizeof(e.description));

    e.amount = read_double("Amount: ");

    (*list)[(*count)++] = e;
    save_expenses(*list, *count);
    printf("Added expense #%d.\n", e.id);
}

void view_expenses(const Expense *list, size_t count) {
    if (count == 0) {
        printf("No expenses recorded yet.\n");
        return;
    }

    printf("\n%-5s %-12s %-15s %-28s %10s\n", "ID", "Date", "Category", "Description", "Amount");
    printf("--------------------------------------------------------------------------\n");
    for (size_t i = 0; i < count; i++) {
        printf("%-5d %-12s %-15s %-28s %10.2f\n",
               list[i].id, list[i].date, list[i].category,
               list[i].description, list[i].amount);
    }
}

void filter_by_category(const Expense *list, size_t count) {
    if (count == 0) {
        printf("No expenses recorded yet.\n");
        return;
    }

    char target[32];
    printf("Enter category to filter: ");
    read_line(target, sizeof(target));

    double subtotal = 0.0;
    size_t matches = 0;

    printf("\n%-5s %-12s %-28s %10s\n", "ID", "Date", "Description", "Amount");
    printf("----------------------------------------------------------\n");
    for (size_t i = 0; i < count; i++) {
        if (equals_ignore_case(list[i].category, target)) {
            printf("%-5d %-12s %-28s %10.2f\n",
                   list[i].id, list[i].date, list[i].description, list[i].amount);
            subtotal += list[i].amount;
            matches++;
        }
    }

    if (matches == 0) {
        printf("No expenses found in category \"%s\".\n", target);
    } else {
        printf("----------------------------------------------------------\n");
        printf("Category Total (%zu items): %.2f\n", matches, subtotal);
    }
}

void delete_expense(Expense *list, size_t *count) {
    if (*count == 0) {
        printf("No expenses to delete.\n");
        return;
    }

    int target_id = read_int("Enter Expense ID to delete: ");
    size_t index = *count;

    for (size_t i = 0; i < *count; i++) {
        if (list[i].id == target_id) {
            index = i;
            break;
        }
    }

    if (index == *count) {
        printf("Expense #%d not found.\n", target_id);
        return;
    }

    for (size_t i = index; i + 1 < *count; i++) {
        list[i] = list[i + 1];
    }
    (*count)--;
    save_expenses(list, *count);
    printf("Deleted expense #%d.\n", target_id);
}

void show_summary(const Expense *list, size_t count) {
    if (count == 0) {
        printf("No expenses recorded yet.\n");
        return;
    }

    double total = 0.0;
    size_t max_idx = 0;

    for (size_t i = 0; i < count; i++) {
        total += list[i].amount;
        if (list[i].amount > list[max_idx].amount) {
            max_idx = i;
        }
    }

    printf("\n--- Spending Summary ---\n");
    printf("Total Entries   : %zu\n", count);
    printf("Total Spent     : %.2f\n", total);
    printf("Average Expense : %.2f\n", total / (double)count);
    printf("Largest Expense : %.2f (%s - %s)\n",
           list[max_idx].amount, list[max_idx].category, list[max_idx].description);
}

int main(void) {
    size_t count = 0;
    size_t capacity = 0;
    int next_id = 1;
    Expense *expenses = load_expenses(&count, &capacity, &next_id);

    while (1) {
        printf("\n=== Expense Tracker ===\n");
        printf("1. Add Expense\n");
        printf("2. View All Expenses\n");
        printf("3. Filter by Category\n");
        printf("4. Delete Expense\n");
        printf("5. Spending Summary\n");
        printf("6. Exit\n");

        int choice = read_int("Choose an option: ");
        switch (choice) {
            case 1:
                add_expense(&expenses, &count, &capacity, &next_id);
                break;
            case 2:
                view_expenses(expenses, count);
                break;
            case 3:
                filter_by_category(expenses, count);
                break;
            case 4:
                delete_expense(expenses, &count);
                break;
            case 5:
                show_summary(expenses, count);
                break;
            case 6:
                free(expenses);
                printf("Goodbye.\n");
                return 0;
            default:
                printf("Invalid option. Select 1-6.\n");
        }
    }
}
