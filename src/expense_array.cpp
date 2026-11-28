// Owner: Data Structures
#include "expense_array.h"
#include "action_stack.h"

const int start_cap = 4;

//масив витрат і дії з ним
 void initExpenses(ExpenseArray &list){
    list.size = 0;
    list.capacity = start_cap;
    list.data = new Expense[list.capacity];
 }

 void freeExpenses(ExpenseArray &list){
    if(list.data == nullptr) return;
    delete[] list.data;
    list.data = nullptr;
    list.size = 0;
    list.capacity = 0;
 }

 void growExpenses(ExpenseArray &list){
    int newCap = list.capacity * 2;
    Expense *newData = new Expense[newCap];
    for(int i = 0; i < list.size; i++) newData[i] = list.data[i];
    delete[] list.data;
    list.data = newData;
    list.capacity = newCap;
 }

 bool pushExpense(ExpenseArray &list, const Expense &e){
    if(list.data == nullptr) return false;

    if(list.size == list.capacity) growExpenses(list);
    list.data[list.size] = e;
    list.size++;
    return true;
 }
 //вставка витрати за index
 bool insertExpenseAt(ExpenseArray &list, int index, const Expense &e){
    if(list.data == nullptr || index < 0 || index > list.size) return false;

    if(list.size == list.capacity) growExpenses(list);
    for(int i = list.size; i > index; i--) list.data[i] = list.data[i - 1];
    list.data[index] = e;
    list.size++;
    return true;
 }
 //видалення витрати з позиції за index
 bool removeExpenseAt(ExpenseArray &list, int index){
    if(list.data == nullptr || index < 0 || index >= list.size) return false;

    for(int i = index; i < list.size - 1; i++) list.data[i] = list.data[i + 1];
    list.size--;
    return true;
 }

//додати витрату
 bool addExpense(ExpenseArray &list, ActionStack &history, const Expense &exp){
  if(!pushExpense(list, exp)) return false;

  pushAction(history, ActionType::Add, exp, list.size - 1);
  return true;
 }
