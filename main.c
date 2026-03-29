#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Colors
#define RESET   "\033[0m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"
#define CYAN    "\033[36m"
#define BOLD    "\033[1m"

struct Expense {
    int id;
    char description[50];
    char category[20];
    float amount;
    char date[15];
};

void printHeader() {
    printf("\n" BOLD CYAN);
    printf("╔══════════════════════════════╗\n");
    printf("║      EXPENSE TRACKER  💰     ║\n");
    printf("╚══════════════════════════════╝\n");
    printf(RESET);
}

void printMenu() {
    printf(BOLD YELLOW);
    printf("\n┌──────────────────────────────┐\n");
    printf("│           MAIN MENU          │\n");
    printf("├──────────────────────────────┤\n");
    printf("│  1. Add Expense              │\n");
    printf("│  2. View All Expenses        │\n");
    printf("│  3. View Total Spending      │\n");
    printf("│  4. View by Category         │\n");
    printf("│  5. Delete Expense           │\n");
    printf("│  6. Edit Expense             │\n");
    printf("│  7. Monthly Summary          │\n");
    printf("│  8. Search by Description    │\n");
    printf("│  9. Budget Limit Alert       │\n");
    printf("│  0. Exit                     │\n");
    printf("└──────────────────────────────┘\n");
    printf(RESET);
    printf(BOLD "Enter choice: " RESET);
}

void addExpense() {
    struct Expense exp;
    FILE *fp;

    fp = fopen("expenses.dat", "ab");
    if (fp == NULL) {
        printf(RED "Error opening file!\n" RESET);
        return;
    }

    printf(CYAN "\n=== Add New Expense ===\n" RESET);

    printf("Enter ID: ");
    scanf("%d", &exp.id);
    while(getchar() != '\n');

    printf("Enter Description: ");
    fgets(exp.description, 50, stdin);
    exp.description[strcspn(exp.description, "\n")] = 0;

    printf("Enter Category (food/transport/bills/other): ");
    fgets(exp.category, 20, stdin);
    exp.category[strcspn(exp.category, "\n")] = 0;

    printf("Enter Amount: ");
    scanf("%f", &exp.amount);
    while(getchar() != '\n');

    printf("Enter Date (DD/MM/YYYY): ");
    fgets(exp.date, 15, stdin);
    exp.date[strcspn(exp.date, "\n")] = 0;

    fwrite(&exp, sizeof(exp), 1, fp);
    fclose(fp);

    printf(GREEN "\n✓ Expense added successfully!\n" RESET);
}

void viewAllExpenses() {
    struct Expense exp;
    FILE *fp;

    fp = fopen("expenses.dat", "rb");
    if (fp == NULL) {
        printf(RED "No expenses found!\n" RESET);
        return;
    }

    printf(CYAN "\n=== All Expenses ===\n" RESET);
    printf(BOLD "%-5s %-20s %-15s %-10s %-12s\n" RESET,
           "ID", "Description", "Category", "Amount", "Date");
    printf("──────────────────────────────────────────────────────────\n");

    while (fread(&exp, sizeof(exp), 1, fp)) {
        printf("%-5d %-20s " YELLOW "%-15s" RESET GREEN " %-10.2f" RESET " %-12s\n",
               exp.id, exp.description,
               exp.category, exp.amount, exp.date);
    }

    printf("──────────────────────────────────────────────────────────\n");
    fclose(fp);
}

void viewTotal() {
    struct Expense exp;
    FILE *fp;
    float total = 0;

    fp = fopen("expenses.dat", "rb");
    if (fp == NULL) {
        printf(RED "No expenses found!\n" RESET);
        return;
    }

    while (fread(&exp, sizeof(exp), 1, fp)) {
        total += exp.amount;
    }

    fclose(fp);
    printf(BOLD GREEN "\n💰 Total Spending: %.2f\n" RESET, total);
}

void viewByCategory() {
    struct Expense exp;
    FILE *fp;
    char category[20];
    float total = 0;
    int found = 0;

    printf("Enter Category (food/transport/bills/other): ");
    fgets(category, 20, stdin);
    category[strcspn(category, "\n")] = 0;

    fp = fopen("expenses.dat", "rb");
    if (fp == NULL) {
        printf(RED "No expenses found!\n" RESET);
        return;
    }

    printf(CYAN "\n=== Expenses in %s ===\n" RESET, category);
    printf(BOLD "%-5s %-20s %-10s %-12s\n" RESET,
           "ID", "Description", "Amount", "Date");
    printf("──────────────────────────────────────────\n");

    while (fread(&exp, sizeof(exp), 1, fp)) {
        if (strcmp(exp.category, category) == 0) {
            printf("%-5d %-20s " GREEN "%-10.2f" RESET " %-12s\n",
                   exp.id, exp.description,
                   exp.amount, exp.date);
            total += exp.amount;
            found = 1;
        }
    }

    if (!found) {
        printf(RED "No expenses in this category!\n" RESET);
    } else {
        printf("──────────────────────────────────────────\n");
        printf(BOLD GREEN "Total in %s: %.2f\n" RESET, category, total);
    }

    fclose(fp);
}

void deleteExpense() {
    struct Expense exp;
    FILE *fp, *temp;
    int id;
    int found = 0;

    printf("Enter ID to delete: ");
    scanf("%d", &id);
    while(getchar() != '\n');

    fp = fopen("expenses.dat", "rb");
    temp = fopen("temp.dat", "wb");

    if (fp == NULL) {
        printf(RED "No expenses found!\n" RESET);
        return;
    }

    while (fread(&exp, sizeof(exp), 1, fp)) {
        if (exp.id == id) {
            found = 1;
        } else {
            fwrite(&exp, sizeof(exp), 1, temp);
        }
    }

    fclose(fp);
    fclose(temp);
    remove("expenses.dat");
    rename("temp.dat", "expenses.dat");

    if (found) printf(GREEN "\n✓ Expense deleted successfully!\n" RESET);
    else printf(RED "Expense not found!\n" RESET);
}

void editExpense() {
    struct Expense exp;
    FILE *fp;
    int id;
    int found = 0;

    printf("Enter ID to edit: ");
    scanf("%d", &id);
    while(getchar() != '\n');

    fp = fopen("expenses.dat", "rb+");
    if (fp == NULL) {
        printf(RED "No expenses found!\n" RESET);
        return;
    }

    while (fread(&exp, sizeof(exp), 1, fp)) {
        if (exp.id == id) {
            printf(CYAN "\n=== Edit Expense ===\n" RESET);

            printf("Enter new Description: ");
            fgets(exp.description, 50, stdin);
            exp.description[strcspn(exp.description, "\n")] = 0;

            printf("Enter new Category: ");
            fgets(exp.category, 20, stdin);
            exp.category[strcspn(exp.category, "\n")] = 0;

            printf("Enter new Amount: ");
            scanf("%f", &exp.amount);
            while(getchar() != '\n');

            printf("Enter new Date: ");
            fgets(exp.date, 15, stdin);
            exp.date[strcspn(exp.date, "\n")] = 0;

            fseek(fp, -sizeof(exp), SEEK_CUR);
            fwrite(&exp, sizeof(exp), 1, fp);
            found = 1;
            break;
        }
    }

    if (found) printf(GREEN "\n✓ Expense updated successfully!\n" RESET);
    else printf(RED "Expense not found!\n" RESET);

    fclose(fp);
}

void monthlySummary() {
    struct Expense exp;
    FILE *fp;
    char month[3];
    float total = 0;
    int found = 0;

    printf("Enter Month (MM): ");
    fgets(month, 3, stdin);
    month[strcspn(month, "\n")] = 0;

    fp = fopen("expenses.dat", "rb");
    if (fp == NULL) {
        printf(RED "No expenses found!\n" RESET);
        return;
    }

    printf(CYAN "\n=== Monthly Summary for Month %s ===\n" RESET, month);
    printf(BOLD "%-5s %-20s %-15s %-10s\n" RESET,
           "ID", "Description", "Category", "Amount");
    printf("──────────────────────────────────────────\n");

    while (fread(&exp, sizeof(exp), 1, fp)) {
        char expMonth[3];
        strncpy(expMonth, exp.date + 3, 2);
        expMonth[2] = '\0';

        if (strcmp(expMonth, month) == 0) {
            printf("%-5d %-20s " YELLOW "%-15s" RESET GREEN " %-10.2f\n" RESET,
                   exp.id, exp.description,
                   exp.category, exp.amount);
            total += exp.amount;
            found = 1;
        }
    }

    if (!found) {
        printf(RED "No expenses this month!\n" RESET);
    } else {
        printf("──────────────────────────────────────────\n");
        printf(BOLD GREEN "Total for Month %s: %.2f\n" RESET, month, total);
    }

    fclose(fp);
}

void searchByDescription() {
    struct Expense exp;
    FILE *fp;
    char keyword[50];
    int found = 0;

    printf("Enter keyword to search: ");
    fgets(keyword, 50, stdin);
    keyword[strcspn(keyword, "\n")] = 0;

    fp = fopen("expenses.dat", "rb");
    if (fp == NULL) {
        printf(RED "No expenses found!\n" RESET);
        return;
    }

    printf(CYAN "\n=== Search Results for '%s' ===\n" RESET, keyword);
    printf(BOLD "%-5s %-20s %-15s %-10s %-12s\n" RESET,
           "ID", "Description", "Category", "Amount", "Date");
    printf("──────────────────────────────────────────────────────────\n");

    while (fread(&exp, sizeof(exp), 1, fp)) {
        if (strstr(exp.description, keyword) != NULL) {
            printf("%-5d %-20s " YELLOW "%-15s" RESET GREEN " %-10.2f" RESET " %-12s\n",
                   exp.id, exp.description,
                   exp.category, exp.amount, exp.date);
            found = 1;
        }
    }

    if (!found) printf(RED "No expenses found!\n" RESET);
    printf("──────────────────────────────────────────────────────────\n");

    fclose(fp);
}

void budgetAlert() {
    struct Expense exp;
    FILE *fp;
    float budget, total = 0;

    printf("Enter your budget limit: ");
    scanf("%f", &budget);
    while(getchar() != '\n');

    fp = fopen("expenses.dat", "rb");
    if (fp == NULL) {
        printf(RED "No expenses found!\n" RESET);
        return;
    }

    while (fread(&exp, sizeof(exp), 1, fp)) {
        total += exp.amount;
    }
    fclose(fp);

    printf(BOLD "\n💰 Budget:  %.2f\n" RESET, budget);
    printf(BOLD "💸 Spent:   %.2f\n" RESET, total);
    printf(BOLD "💵 Remaining: %.2f\n" RESET, budget - total);

    if (total > budget) {
        printf(RED BOLD "\n⚠️  WARNING! You have exceeded your budget by %.2f!\n" RESET,
               total - budget);
    } else if (total > budget * 0.8) {
        printf(YELLOW BOLD "\n⚠️  ALERT! You have used 80%% of your budget!\n" RESET);
    } else {
        printf(GREEN BOLD "\n✓ You are within your budget!\n" RESET);
    }
}

int main() {
    int choice;

    printHeader();

    do {
        printMenu();
        scanf("%d", &choice);
        while(getchar() != '\n');

        switch(choice) {
            case 1: addExpense(); break;
            case 2: viewAllExpenses(); break;
            case 3: viewTotal(); break;
            case 4: viewByCategory(); break;
            case 5: deleteExpense(); break;
            case 6: editExpense(); break;
            case 7: monthlySummary(); break;
            case 8: searchByDescription(); break;
            case 9: budgetAlert(); break;
            case 0: printf(GREEN "\nGoodbye! 👋\n" RESET); break;
            default: printf(RED "Invalid choice!\n" RESET);
        }
    } while(choice != 0);

    return 0;
}
