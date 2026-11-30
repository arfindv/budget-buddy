// Owner: Data Structures
#pragma once
#include "expense.h"
#include "action_stack.h"

struct ExpenseArray{
    Expense *data; int size; int capacity;
};

void initExpenses(ExpenseArray &list);
void freeExpenses(ExpenseArray &list);
bool pushExpense(ExpenseArray &list, const Expense &e);
bool insertExpenseAt(ExpenseArray &list, int index, const Expense &e);
bool removeExpenseAt(ExpenseArray &list, int index);
bool addExpense(ExpenseArray &list, ActionStack &history, const Expense &exp);
