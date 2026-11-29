// Owner: Docs/UX
#include <iostream>

#include "expense_array.h"
#include "action_stack.h"
#include "input.h"
#include "analytics.h"
#include "features.h"

// static обмежує видимість функції цим файлом, щоб уникнути конфліктів імен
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
              << "0. Вихід\n";
}

int main() {
    // Наш динамічний масив для зберігання всіх витрат
    ExpenseArray expenses;
    // Наш стек історії для скасування останньої дії (п.10)
    ActionStack history;

    // Нескінченний цикл меню: працює, доки користувач не обере 0
    while (true) {
        printMenu();

        // Безпечно зчитуємо число від 0 до 10 через функцію Core
        int choice = readInt("Оберіть пункт (0-10): ", 0, 10);

        // Виконуємо дію залежно від обраного номера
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
                showCategoryStats(expenses);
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
                showPeriodTotal(expenses);
                break;
            case 9:
                deleteExpense(expenses, history);
                break;
            case 10:
                undoLast(expenses, history);
                break;
            case 0:
                std::cout << "До побачення!\n";
                return 0; // Успішне завершення програми
            default:
                break;
        }
    }
}
