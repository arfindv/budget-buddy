// Owner: Docs/UX
#pragma once
#include <string>
#include "expense.h"
#include "expense_array.h"
#include "action_stack.h"

// Є в src/, але ще не оголошені в жодному заголовку:
bool addExpense(ExpenseArray& list, ActionStack& history, const Expense& exp);  // expense_array.cpp
bool undoLastAction(ExpenseArray& list, ActionStack& history);                  // undo.cpp

// Ще не написані:
bool parseExpenseLine(const std::string& line, Expense& outExp, std::string& errorMsg);  // parser.cpp
void printAllExpenses(const ExpenseArray& list);                                          // display.cpp
void printMaxExpense(const ExpenseArray& list);                                           // display.cpp
void searchByNote(const ExpenseArray& list, const std::string& query);                   // search.cpp
bool deleteExpenseByNumber(ExpenseArray& list, ActionStack& history, int number);        // delete.cpp
