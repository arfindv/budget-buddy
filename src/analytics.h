// Owner: Analytics
#pragma once
#include "expense_array.h"   

void printCategorySummary(const ExpenseArray& list);
double getTotalExpenses(const ExpenseArray& list);
double getPeriodSumRecursive(const ExpenseArray& list, int dayA, int dayB, int index);
void printExpensesInPeriod(const ExpenseArray& list, int dayA, int dayB);