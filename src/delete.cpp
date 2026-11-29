// Owner: QA Lead
#include <iostream>
#include "features.h"
#include "input.h"

using namespace std;

void deleteExpense(ExpenseArray& arr, ActionStack& history) {
    if (arr.size == 0) {
        cout << "Витрат ще немає." << endl;
        return;
    }
    for (int i=0; i<arr.size; i++) {
        cout << (i+1) << ". " << arr.data[i] << endl;
    }
    int choice = readInt("Введіть номер витрати для видалення (0 = скасувати): ", 0, arr.size);
    if (choice == 0) {
        cout << "Видалення скасовано." << endl;
        return;
    }
    int index = choice - 1;
    Expense removed = arr.data[index];
    if (!removeExpenseAt(arr, index)) {
        cout << "Помилка: не вдалося видалити витрату." << endl;
        return;
    }
    pushAction(history, ActionType::Delete, removed, index);
    cout << "Видалено: " << removed << endl;
}