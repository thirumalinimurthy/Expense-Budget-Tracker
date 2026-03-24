#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_EXPENSES 1000
#define MAX_BUDGETS 100
#define EXPENSE_FILE "expenses.txt"
#define BUDGET_FILE "budgets.txt"

typedef struct {
    char date[11];       // DD-MM-YYYY
    char category[20];   // Food, Travel, Medical, Shopping, Bills, Other
    float amount;
    char note[100];
} Expense;

typedef struct {
    int month;
    int year;
    float budget;
} Budget;

Expense expenses[MAX_EXPENSES];
Budget budgets[MAX_BUDGETS];
int expenseCount = 0;
int budgetCount = 0;

/* Function Prototypes */
void loadExpensesFromFile();
void saveExpenseToFile(Expense exp);
void loadBudgetsFromFile();
void saveBudgetsToFile();

void addExpense();
void viewAllExpenses();
void calculateMonthlyTotal();
void categoryWiseSummary();
void searchByDate();
void searchByCategory();
void setMonthlyBudget();
void checkBudgetWarning();
void showMenu();

void clearInputBuffer();
void readLine(char *buffer, int size);
int isValidDate(const char *date);
int isValidCategory(const char *category);
void toLowerCase(char *str);
float getMonthlyTotal(int month, int year);
int getBudgetIndex(int month, int year);
void printLine();
void pressEnterToContinue();

/* ---------------- Utility Functions ---------------- */

void clearInputBuffer() {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);
}

void readLine(char *buffer, int size) {
    if (fgets(buffer, size, stdin) != NULL) {
        buffer[strcspn(buffer, "\n")] = '\0'; // remove newline
    }
}

void toLowerCase(char *str) {
    int i;
    for (i = 0; str[i] != '\0'; i++) {
        str[i] = (char)tolower((unsigned char)str[i]);
    }
}

void printLine() {
    printf("============================================================\n");
}

void pressEnterToContinue() {
    printf("\nPress Enter to continue...");
    getchar();
}

/* ---------------- Validation Functions ---------------- */

int isValidDate(const char *date) {
    int day, month, year;

    if (strlen(date) != 10) {
        return 0;
    }

    if (date[2] != '-' || date[5] != '-') {
        return 0;
    }

    if (!isdigit(date[0]) || !isdigit(date[1]) ||
        !isdigit(date[3]) || !isdigit(date[4]) ||
        !isdigit(date[6]) || !isdigit(date[7]) ||
        !isdigit(date[8]) || !isdigit(date[9])) {
        return 0;
    }

    day = (date[0] - '0') * 10 + (date[1] - '0');
    month = (date[3] - '0') * 10 + (date[4] - '0');
    year = (date[6] - '0') * 1000 + (date[7] - '0') * 100 +
           (date[8] - '0') * 10 + (date[9] - '0');

    if (year < 2000 || year > 2100) {
        return 0;
    }

    if (month < 1 || month > 12) {
        return 0;
    }

    if (day < 1 || day > 31) {
        return 0;
    }

    /* Basic month-day validation */
    if ((month == 4 || month == 6 || month == 9 || month == 11) && day > 30) {
        return 0;
    }

    if (month == 2 && day > 29) {
        return 0;
    }

    return 1;
}

int isValidCategory(const char *category) {
    const char *validCategories[] = {"Food", "Travel", "Medical", "Shopping", "Bills", "Other"};
    int i;

    for (i = 0; i < 6; i++) {
        if (strcmp(category, validCategories[i]) == 0) {
            return 1;
        }
    }

    return 0;
}

/* ---------------- File Handling ---------------- */

void loadExpensesFromFile() {
    FILE *fp = fopen(EXPENSE_FILE, "r");
    Expense temp;

    expenseCount = 0;

    if (fp == NULL) {
        /* Create file automatically if not found */
        fp = fopen(EXPENSE_FILE, "w");
        if (fp != NULL) {
            fclose(fp);
        }
        return;
    }

    while (expenseCount < MAX_EXPENSES &&
           fscanf(fp, " %10[^|]|%19[^|]|%f|%99[^\n]\n",
                  temp.date, temp.category, &temp.amount, temp.note) == 4) {
        expenses[expenseCount++] = temp;
    }

    fclose(fp);
}

void saveExpenseToFile(Expense exp) {
    FILE *fp = fopen(EXPENSE_FILE, "a");

    if (fp == NULL) {
        printf("\nError: Unable to open expense file.\n");
        return;
    }

    fprintf(fp, "%s|%s|%.2f|%s\n", exp.date, exp.category, exp.amount, exp.note);
    fclose(fp);
}

void loadBudgetsFromFile() {
    FILE *fp = fopen(BUDGET_FILE, "r");

    budgetCount = 0;

    if (fp == NULL) {
        /* Create file automatically if not found */
        fp = fopen(BUDGET_FILE, "w");
        if (fp != NULL) {
            fclose(fp);
        }
        return;
    }

    while (budgetCount < MAX_BUDGETS &&
           fscanf(fp, "%d %d %f", &budgets[budgetCount].month,
                  &budgets[budgetCount].year, &budgets[budgetCount].budget) == 3) {
        budgetCount++;
    }

    fclose(fp);
}

void saveBudgetsToFile() {
    FILE *fp = fopen(BUDGET_FILE, "w");
    int i;

    if (fp == NULL) {
        printf("\nError: Unable to save budget file.\n");
        return;
    }

    for (i = 0; i < budgetCount; i++) {
        fprintf(fp, "%d %d %.2f\n", budgets[i].month, budgets[i].year, budgets[i].budget);
    }

    fclose(fp);
}

/* ---------------- Core Functions ---------------- */

void addExpense() {
    Expense newExpense;
    char amountInput[30];

    if (expenseCount >= MAX_EXPENSES) {
        printf("\nExpense storage is full. Cannot add more records.\n");
        return;
    }

    printLine();
    printf("                 ADD NEW EXPENSE\n");
    printLine();

    /* Date Input */
    while (1) {
        printf("Enter Date (DD-MM-YYYY): ");
        readLine(newExpense.date, sizeof(newExpense.date));

        if (isValidDate(newExpense.date)) {
            break;
        } else {
            printf("Invalid date format or value. Please try again.\n");
        }
    }

    /* Category Input */
    while (1) {
        printf("Enter Category [Food/Travel/Medical/Shopping/Bills/Other]: ");
        readLine(newExpense.category, sizeof(newExpense.category));

        if (strlen(newExpense.category) == 0) {
            printf("Category cannot be empty.\n");
            continue;
        }

        if (isValidCategory(newExpense.category)) {
            break;
        } else {
            printf("Invalid category. Please use only the listed categories.\n");
        }
    }

    /* Amount Input */
    while (1) {
        printf("Enter Amount: ");
        readLine(amountInput, sizeof(amountInput));

        if (sscanf(amountInput, "%f", &newExpense.amount) == 1 && newExpense.amount > 0) {
            break;
        } else {
            printf("Invalid amount. Amount must be greater than 0.\n");
        }
    }

    /* Note Input */
    while (1) {
        printf("Enter Note: ");
        readLine(newExpense.note, sizeof(newExpense.note));

        if (strlen(newExpense.note) == 0) {
            printf("Note cannot be empty.\n");
        } else {
            break;
        }
    }

    expenses[expenseCount++] = newExpense;
    saveExpenseToFile(newExpense);

    printf("\nExpense added and saved successfully.\n");
}

void viewAllExpenses() {
    int i;

    printLine();
    printf("                   ALL EXPENSE RECORDS\n");
    printLine();

    if (expenseCount == 0) {
        printf("No expense records found.\n");
        return;
    }

    printf("%-5s %-12s %-12s %-12s %-30s\n", "No.", "Date", "Category", "Amount", "Note");
    printLine();

    for (i = 0; i < expenseCount; i++) {
        printf("%-5d %-12s %-12s %-12.2f %-30s\n",
               i + 1,
               expenses[i].date,
               expenses[i].category,
               expenses[i].amount,
               expenses[i].note);
    }
}

float getMonthlyTotal(int month, int year) {
    int i, expDay, expMonth, expYear;
    float total = 0.0f;

    for (i = 0; i < expenseCount; i++) {
        if (sscanf(expenses[i].date, "%d-%d-%d", &expDay, &expMonth, &expYear) == 3) {
            if (expMonth == month && expYear == year) {
                total += expenses[i].amount;
            }
        }
    }

    return total;
}

void calculateMonthlyTotal() {
    int month, year;
    char input[20];
    float total;

    printLine();
    printf("                MONTHLY EXPENSE TOTAL\n");
    printLine();

    while (1) {
        printf("Enter Month (1-12): ");
        readLine(input, sizeof(input));
        if (sscanf(input, "%d", &month) == 1 && month >= 1 && month <= 12) {
            break;
        }
        printf("Invalid month. Please enter a value between 1 and 12.\n");
    }

    while (1) {
        printf("Enter Year (e.g., 2026): ");
        readLine(input, sizeof(input));
        if (sscanf(input, "%d", &year) == 1 && year >= 2000 && year <= 2100) {
            break;
        }
        printf("Invalid year. Please enter a valid year.\n");
    }

    total = getMonthlyTotal(month, year);

    printf("\nTotal expense for %02d-%d = %.2f\n", month, year, total);
}

void categoryWiseSummary() {
    float food = 0, travel = 0, medical = 0, shopping = 0, bills = 0, other = 0;
    int i;

    printLine();
    printf("                CATEGORY-WISE SUMMARY\n");
    printLine();

    if (expenseCount == 0) {
        printf("No expense records available.\n");
        return;
    }

    for (i = 0; i < expenseCount; i++) {
        if (strcmp(expenses[i].category, "Food") == 0)
            food += expenses[i].amount;
        else if (strcmp(expenses[i].category, "Travel") == 0)
            travel += expenses[i].amount;
        else if (strcmp(expenses[i].category, "Medical") == 0)
            medical += expenses[i].amount;
        else if (strcmp(expenses[i].category, "Shopping") == 0)
            shopping += expenses[i].amount;
        else if (strcmp(expenses[i].category, "Bills") == 0)
            bills += expenses[i].amount;
        else
            other += expenses[i].amount;
    }

    printf("Food      : %.2f\n", food);
    printf("Travel    : %.2f\n", travel);
    printf("Medical   : %.2f\n", medical);
    printf("Shopping  : %.2f\n", shopping);
    printf("Bills     : %.2f\n", bills);
    printf("Other     : %.2f\n", other);
    printf("--------------------------------------\n");
    printf("Grand Total: %.2f\n", food + travel + medical + shopping + bills + other);
}

void searchByDate() {
    char targetDate[11];
    int i, found = 0;

    printLine();
    printf("                SEARCH EXPENSE BY DATE\n");
    printLine();

    while (1) {
        printf("Enter Date (DD-MM-YYYY): ");
        readLine(targetDate, sizeof(targetDate));

        if (isValidDate(targetDate)) {
            break;
        } else {
            printf("Invalid date format or value. Please try again.\n");
        }
    }

    printf("\nMatching Records:\n");
    printLine();
    printf("%-5s %-12s %-12s %-12s %-30s\n", "No.", "Date", "Category", "Amount", "Note");
    printLine();

    for (i = 0; i < expenseCount; i++) {
        if (strcmp(expenses[i].date, targetDate) == 0) {
            printf("%-5d %-12s %-12s %-12.2f %-30s\n",
                   i + 1,
                   expenses[i].date,
                   expenses[i].category,
                   expenses[i].amount,
                   expenses[i].note);
            found = 1;
        }
    }

    if (!found) {
        printf("No records found for the given date.\n");
    }
}

void searchByCategory() {
    char targetCategory[20];
    int i, found = 0;

    printLine();
    printf("             SEARCH EXPENSE BY CATEGORY\n");
    printLine();

    while (1) {
        printf("Enter Category [Food/Travel/Medical/Shopping/Bills/Other]: ");
        readLine(targetCategory, sizeof(targetCategory));

        if (strlen(targetCategory) == 0) {
            printf("Category cannot be empty.\n");
            continue;
        }

        if (isValidCategory(targetCategory)) {
            break;
        } else {
            printf("Invalid category. Please use only the listed categories.\n");
        }
    }

    printf("\nMatching Records:\n");
    printLine();
    printf("%-5s %-12s %-12s %-12s %-30s\n", "No.", "Date", "Category", "Amount", "Note");
    printLine();

    for (i = 0; i < expenseCount; i++) {
        if (strcmp(expenses[i].category, targetCategory) == 0) {
            printf("%-5d %-12s %-12s %-12.2f %-30s\n",
                   i + 1,
                   expenses[i].date,
                   expenses[i].category,
                   expenses[i].amount,
                   expenses[i].note);
            found = 1;
        }
    }

    if (!found) {
        printf("No records found for the given category.\n");
    }
}

int getBudgetIndex(int month, int year) {
    int i;
    for (i = 0; i < budgetCount; i++) {
        if (budgets[i].month == month && budgets[i].year == year) {
            return i;
        }
    }
    return -1;
}

void setMonthlyBudget() {
    int month, year, index;
    float budgetAmount;
    char input[30];

    printLine();
    printf("                  SET MONTHLY BUDGET\n");
    printLine();

    while (1) {
        printf("Enter Month (1-12): ");
        readLine(input, sizeof(input));
        if (sscanf(input, "%d", &month) == 1 && month >= 1 && month <= 12) {
            break;
        }
        printf("Invalid month. Please enter a value between 1 and 12.\n");
    }

    while (1) {
        printf("Enter Year (e.g., 2026): ");
        readLine(input, sizeof(input));
        if (sscanf(input, "%d", &year) == 1 && year >= 2000 && year <= 2100) {
            break;
        }
        printf("Invalid year. Please enter a valid year.\n");
    }

    while (1) {
        printf("Enter Budget Amount: ");
        readLine(input, sizeof(input));
        if (sscanf(input, "%f", &budgetAmount) == 1 && budgetAmount > 0) {
            break;
        }
        printf("Invalid budget amount. Please enter a value greater than 0.\n");
    }

    index = getBudgetIndex(month, year);

    if (index == -1) {
        if (budgetCount < MAX_BUDGETS) {
            budgets[budgetCount].month = month;
            budgets[budgetCount].year = year;
            budgets[budgetCount].budget = budgetAmount;
            budgetCount++;
            printf("\nMonthly budget set successfully.\n");
        } else {
            printf("\nBudget storage is full. Cannot save more budgets.\n");
            return;
        }
    } else {
        budgets[index].budget = budgetAmount;
        printf("\nMonthly budget updated successfully.\n");
    }

    saveBudgetsToFile();
}

void checkBudgetWarning() {
    int month, year, index;
    char input[20];
    float total;

    printLine();
    printf("                CHECK BUDGET WARNING\n");
    printLine();

    while (1) {
        printf("Enter Month (1-12): ");
        readLine(input, sizeof(input));
        if (sscanf(input, "%d", &month) == 1 && month >= 1 && month <= 12) {
            break;
        }
        printf("Invalid month. Please enter a value between 1 and 12.\n");
    }

    while (1) {
        printf("Enter Year (e.g., 2026): ");
        readLine(input, sizeof(input));
        if (sscanf(input, "%d", &year) == 1 && year >= 2000 && year <= 2100) {
            break;
        }
        printf("Invalid year. Please enter a valid year.\n");
    }

    index = getBudgetIndex(month, year);

    if (index == -1) {
        printf("\nNo budget set for %02d-%d.\n", month, year);
        return;
    }

    total = getMonthlyTotal(month, year);

    printf("\nBudget for %02d-%d : %.2f\n", month, year, budgets[index].budget);
    printf("Total Expense      : %.2f\n", total);

    if (total > budgets[index].budget) {
        printf("WARNING: Budget exceeded by %.2f!\n", total - budgets[index].budget);
    } else if (total == budgets[index].budget) {
        printf("Alert: You have exactly reached your budget limit.\n");
    } else {
        printf("Good! You are within budget. Remaining balance = %.2f\n",
               budgets[index].budget - total);
    }
}

void showMenu() {
    printLine();
    printf("            EXPENSE & BUDGET TRACKER SYSTEM\n");
    printLine();
    printf("1. Add Expense\n");
    printf("2. View All Expenses\n");
    printf("3. Show Monthly Total\n");
    printf("4. Category-wise Summary\n");
    printf("5. Search Expenses by Date\n");
    printf("6. Search Expenses by Category\n");
    printf("7. Set Monthly Budget\n");
    printf("8. Check Budget Warning\n");
    printf("9. Exit\n");
    printLine();
    printf("Enter your choice: ");
}

/* ---------------- Main Function ---------------- */

int main() {
    int choice;
    char input[20];

    loadExpensesFromFile();
    loadBudgetsFromFile();

    while (1) {
        showMenu();
        readLine(input, sizeof(input));

        if (sscanf(input, "%d", &choice) != 1) {
            printf("\nInvalid input. Please enter a number from 1 to 9.\n");
            pressEnterToContinue();
            continue;
        }

        switch (choice) {
            case 1:
                addExpense();
                break;
            case 2:
                viewAllExpenses();
                break;
            case 3:
                calculateMonthlyTotal();
                break;
            case 4:
                categoryWiseSummary();
                break;
            case 5:
                searchByDate();
                break;
            case 6:
                searchByCategory();
                break;
            case 7:
                setMonthlyBudget();
                break;
            case 8:
                checkBudgetWarning();
                break;
            case 9:
                printf("\nThank you for using Expense & Budget Tracker.\n");
                printf("Exiting program...\n");
                return 0;
            default:
                printf("\nInvalid choice. Please select between 1 and 9.\n");
        }

        pressEnterToContinue();
        printf("\n");
    }

    return 0;
}