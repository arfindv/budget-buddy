// Owner: Docs/UX
#include <iostream>
#include <iomanip>

#include "expense_array.h"
#include "action_stack.h"
#include "input.h"
#include "analytics.h"
#include "features.h"

static void printMenu() {
    std::cout << "\n=== Budget Buddy ===\n"
              << "1. Додати витрату (по полях)\n"
              << "2. Додати витрату одним рядком\n"
              << "3. Показати всі витрати (таблиця)\n"
              << "4. Статистика за категоріями (%)\n"
              << "5. Пошук\n"
              << "6. Найбільша витрата\n"
              << "7. Бюджет\n"
              << "8. Сума за період (рекурсія)\n"
              << "9. Видалити витрату\n"
              << "10. Скасувати останню дію\n"
              << "11. ШІ-асистент (бонус)\n"
              << "0. Вихід\n";
}

static void handlePeriodSum(const ExpenseArray& expenses) {
    int dayA = readInt("Початковий день (1-31): ", 1, 31);
    int dayB = readInt("Кінцевий день (1-31): ", 1, 31);
    if (dayA > dayB) {
        int tmp = dayA;
        dayA = dayB;
        dayB = tmp;
    }
    printExpensesInPeriod(expenses, dayA, dayB);
    double periodSum = getPeriodSumRecursive(expenses, dayA, dayB, 0);
    std::cout << "Сума за період (дні " << dayA << "-" << dayB << "): "
              << std::fixed << std::setprecision(2) << periodSum << "\n";
}

int main() {
    ExpenseArray expenses;
    initExpenses(expenses);

    ActionStack history;
    initStack(history);

    while (true) {
        printMenu();

        int choice = readInt("Оберіть пункт (0-11): ", 0, 11);

        switch (choice) {
            case 1:
                addManual(expenses, history);
                break;
            case 2:
                addFromLine(expenses, history);
                break;
            case 3:
                showTable(expenses);
                break;
            case 4:
                printCategorySummary(expenses);
                break;
            case 5:
                searchExpenses(expenses);
                break;
            case 6:
                showLargest(expenses);
                break;
            case 7:
                checkBudget(expenses);
                break;
            case 8:
                handlePeriodSum(expenses);
                break;
            case 9:
                deleteExpense(expenses, history);
                break;
            case 10:
                if (undoLastAction(expenses, history)){cout << "Останню дію скасовано." << endl;}
                else{cout << "Немає дій для скасування." << endl;}
                break;
            case 11:
                aiAssistantMenu(expenses, history);
                break;
            case 0:
                freeExpenses(expenses);
                freeStack(history);
                std::cout << "До побачення!\n";
                return 0;
            default:
                break;
        }
    }
}
