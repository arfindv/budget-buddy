// Owner: Data Structures
#include "expense_array.h"
#include "action_stack.h"

//10. скасувати останню дію
 bool undoLastAction(ExpenseArray &list, ActionStack &history){
    Action a = {};
    if(!popAction(history, a)) return false;
    if(a.type == ActionType::Add) return removeExpenseAt(list, a.index);

    return insertExpenseAt(list, a.index, a.expense);
}