// Owner: Data Structures
#include "action_stack.h"
//стек дій
 void initStack(ActionStack &history){
  history.top = nullptr;
 }

 void freeStack(ActionStack &history){
  while(history.top != nullptr){
    Node *p = history.top->next;
    delete history.top;
    history.top = p;
  }
 }

 void pushAction(ActionStack &history, ActionType type, const Expense &e, int index){
  Action a = {type, e, index};
  history.top = new Node{a, history.top};
 }

 bool popAction(ActionStack &history, Action &a){
  if(history.top == nullptr) return false;

  Node *p = history.top;
  a = p->value;
  history.top = p->next;
  delete p;
  return true;
 }
