// Owner: Team Lead
#include <iostream>
#include <iomanip>
#include "features.h"

using namespace std;

void showTable(const ExpenseArray& list) {
    if (list.size == 0) {
        cout << "Витрат ще немає." << endl;
        return;
    }

    cout << fixed << setprecision(2);
    cout << "№  | День | Категорія | Сума    | Примітка" << endl;
    for (int i = 0; i < list.size; i++) {
        const Expense& e = list.data[i];
        cout << setw(2) << i + 1 << " | "
             << setw(4) << e.day << " | "
             << setw(9) << categoryToString(e.category) << " | "
             << setw(7) << e.amount << " | "
             << e.note << endl;
    }
}

void showLargest(const ExpenseArray& list) {
    if (list.size == 0) {
        cout << "Витрат ще немає." << endl;
        return;
    }

    int maxIndex = 0;
    for (int i = 1; i < list.size; i++) {
        if (list.data[i].amount > list.data[maxIndex].amount) {
            maxIndex = i;
        }
    }

    cout << fixed << setprecision(2);
    cout << "Найбільша витрата: " << list.data[maxIndex].amount
         << ", " << list.data[maxIndex].note << endl;
}
