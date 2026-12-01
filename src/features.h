// Owner: Docs/UX
#pragma once

#include "expense_array.h"
#include "action_stack.h"

// Оголошення функцій пунктів меню (реалізація кожної — у власному .cpp файлі команди)
void addManual(ExpenseArray& arr, ActionStack& history);      // п.1 Core (add_manual.cpp)
void addFromLine(ExpenseArray& arr, ActionStack& history);    // п.2 Parser (parser.cpp)
void showTable(const ExpenseArray& arr);                      // п.3 Team Lead.(display.cpp)
void searchExpenses(const ExpenseArray& arr);                 // п.5 Docs/UX (search.cpp)
void showLargest(const ExpenseArray& arr);                    // п.6 Team Lead (display.cpp)
void checkBudget(const ExpenseArray& arr);                    // п.7 QA Lead (budget.cpp)
void deleteExpense(ExpenseArray& arr, ActionStack& history);  // п.9 QA Lead (delete.cpp)
bool undoLastAction(ExpenseArray& arr, ActionStack& history);       // п.10 Data Structures (undo.cpp)
void aiAssistantMenu(ExpenseArray& arr, ActionStack& history);     // п.11 Data Structures (ai_assistant.cpp)
