// Owner: Parser
#pragma once
#include <string>
#include "expense.h"
#include "expense_array.h"
#include "action_stack.h"

bool parseExpenseLine(const std::string& line, Expense& out, std::string& error);
void addFromLine(ExpenseArray& arr, ActionStack& history);