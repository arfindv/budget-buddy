// Owner: Core
#include <iostream>
#include <string>
#include "expense.h"
#include "input.h"
#include "expense_array.h"
#include "action_stack.h"
#include "features.h"
using namespace std;

void addManual(ExpenseArray& expenses, ActionStack& history) {
    Expense exp;
    exp.day = readInt("Введіть день місяця (1-31): ", 1, 31);

    string catStr = readLine("Введіть категорію (FOOD, TRANSPORT, STUDY, FUN, OTHER): ");
    if (!parseCategory(catStr, exp.category)) {
        cout << "Помилка. Невідома категорія: \"" << catStr << "\".\n";
        return;
    }

    exp.amount = readDouble("Введіть суму (більше 0): ", 0.01);

    exp.note = readLine("Введіть примітку (латиницею): ");
    if (exp.note == "") {
        cout << "Помилка. Примітка не може бути порожньою.\n";
        return;
    }

    if (addExpense(expenses, history, exp)) {
        cout << "Витрату успішно додано.\n";
    } else {
        cout << "Помилка. Не вдалося додати витрату.\n";
    }
}