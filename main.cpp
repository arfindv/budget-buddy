// Owner: Docs/UX
#include <iostream>
#include <string>
#include <iomanip>
#include <cmath>

#include "expense.h"
#include "input.h"
#include "expense_array.h"
#include "action_stack.h"
#include "analytics.h"
#include "features.h"

using namespace std;

// Прибирає пробіли на початку й в кінці рядка
static string trim(const string& s) {
    size_t b = s.find_first_not_of(" \t");
    if (b == string::npos) return "";
    size_t e = s.find_last_not_of(" \t");
    return s.substr(b, e - b + 1);
}

static void printMenu() {
    cout << "\n          МЕНЮ:            \n"
         << "1. Додати витрату (по полях)\n"
         << "2. Додати витрату (одним рядком)\n"
         << "3. Показати всі витрати\n"
         << "4. Витрати по категоріях\n"
         << "5. Пошук витрати за приміткою\n"
         << "6. Найбільша витрата\n"
         << "7. Місячний бюджет\n"
         << "8. Витрати за період днів (від A до B)\n"
         << "9. Видалити витрату за номером\n"
         << "10. Скасувати останню дію\n"
         << "0. Вихід\n"
         << "\n";
}

int main() {
    ExpenseArray expenses;
    ActionStack history;

    initExpenses(expenses);
    initStack(history);

    cout << fixed << setprecision(2);

    bool isRunning = true;
    while (isRunning) {
        printMenu();
        // readInt питає знову, доки не буде ціле число від 0 до 10
        int choice = readInt("Оберіть пункт меню (0-10): ", 0, 10);

        switch (choice) {
            case 1: {
                Expense exp;
                exp.day = readInt("Введіть день місяця (1-31): ", 1, 31);

                string catStr = trim(readLine("Введіть категорію (FOOD, TRANSPORT, STUDY, FUN, OTHER): "));
                if (!parseCategory(catStr, exp.category)) {
                    cout << "Помилка. Невідома категорія: \"" << catStr << "\".\n";
                    break;
                }

                exp.amount = readDouble("Введіть суму (більше 0): ", 0.01);

                exp.note = trim(readLine("Введіть примітку (латиницею): "));
                if (exp.note.empty()) {
                    cout << "Помилка. Примітка не може бути порожньою.\n";
                    break;
                }

                if (addExpense(expenses, history, exp)) {
                    cout << "Витрату успішно додано.\n";
                } else {
                    cout << "Помилка. Не вдалося додати витрату.\n";
                }
                break;
            }

            case 2: {
                string line = readLine("Введіть рядок (формат: день категорія сума примітка):\n> ");

                Expense exp;
                string errorMsg;
                if (!parseExpenseLine(line, exp, errorMsg)) {
                    cout << "[Помилка] " << errorMsg << "\n";
                } else if (addExpense(expenses, history, exp)) {
                    cout << "Витрату успішно додано.\n";
                } else {
                    cout << "Помилка. Не вдалося додати витрату.\n";
                }
                break;
            }

            case 3:
                printAllExpenses(expenses);
                break;

            case 4:
                printCategorySummary(expenses);
                break;

            case 5: {
                string query = trim(readLine("Введіть текст для пошуку в примітці (латиницею): "));
                if (query.empty()) {
                    cout << "Помилка. Пошуковий запит не може бути порожнім.\n";
                } else {
                    searchByNote(expenses, query);
                }
                break;
            }

            case 6:
                printMaxExpense(expenses);
                break;

            case 7: {
                double limit = readDouble("Введіть місячний ліміт бюджету: ", 0.0);
                double total = getTotalExpenses(expenses);
                // порівнюємо в копійках, щоб 0.1 + 0.2 не давало «перевищення»
                long long diff = llround(limit * 100.0) - llround(total * 100.0);

                if (expenses.size == 0) {
                    cout << "Витрат ще немає.\n";
                }
                cout << "Бюджет:            " << limit << "\n"
                     << "Всього витрачено:  " << total << "\n";
                if (diff >= 0) {
                    cout << "Статус: у межах бюджету. Залишок: " << diff / 100.0 << "\n";
                } else {
                    cout << "УВАГА: перевищення бюджету на " << -diff / 100.0 << "\n";
                }
                break;
            }

            case 8: {
                int dayA = readInt("Введіть початковий день (1-31): ", 1, 31);
                int dayB = readInt("Введіть кінцевий день (1-31): ", 1, 31);
                if (dayA > dayB) {
                    cout << "Помилка. Початковий день не може бути більшим за кінцевий.\n";
                    break;
                }

                printExpensesInPeriod(expenses, dayA, dayB);
                double periodSum = getPeriodSumRecursive(expenses, dayA, dayB, 0);
                cout << "Загальна сума за дні " << dayA << "-" << dayB << ": " << periodSum << "\n";
                break;
            }

            case 9: {
                if (expenses.size == 0) {
                    cout << "Витрат ще немає.\n";
                    break;
                }
                printAllExpenses(expenses);
                int num = readInt("Введіть номер витрати для видалення: ", 1, expenses.size);

                if (deleteExpenseByNumber(expenses, history, num)) {
                    cout << "Витрату №" << num << " видалено.\n";
                } else {
                    cout << "Помилка. Витрату №" << num << " не знайдено.\n";
                }
                break;
            }

            case 10:
                if (undoLastAction(expenses, history)) {
                    cout << "Останню дію скасовано.\n";
                } else {
                    cout << "Немає дій для скасування.\n";
                }
                break;

            case 0:
                cout << "Закінчення програми\n";
                isRunning = false;
                break;

            default:
                break;  // недосяжно: readInt вже обмежив діапазон
        }
    }

    freeExpenses(expenses);
    freeStack(history);
    return 0;
}
