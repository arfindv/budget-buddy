// Owner: Analytics
#pragma once
#include "expense_array.h"   // тут оголошено ExpenseArray (Data Structures); він підключає expense.h

// Сигнатури збігаються з оголошеннями в src/main.cpp. Не змінювати без Team Lead.

// п.4: таблиця "категорія | сума | %"
void printCategorySummary(const ExpenseArray& list);

// Загальна сума всіх витрат (використовує п.7 у main.cpp)
double getTotalExpenses(const ExpenseArray& list);

// п.8: РЕКУРСИВНО рахує суму витрат, день яких у межах [dayA, dayB].
// index — з якої витрати починаємо (при першому виклику передаємо 0).
double getPeriodSumRecursive(const ExpenseArray& list, int dayA, int dayB, int index);

// п.8: друкує таблицю витрат за дні [dayA, dayB] (дні вже перевірені в main.cpp)
void printExpensesInPeriod(const ExpenseArray& list, int dayA, int dayB);