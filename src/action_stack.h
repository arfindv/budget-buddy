// Owner: Data Structures
#pragma once
#include "expense.h"

enum class ActionType{Add, Delete};
struct Action{ActionType type; Expense expense; int index;};
struct Node{Action value; Node *next;};
struct ActionStack{Node *top;};

void initStack(ActionStack &history);
void freeStack(ActionStack &history);
void pushAction(ActionStack &history, ActionType type, const Expense &e, int index);
bool popAction(ActionStack &history, Action &a);
