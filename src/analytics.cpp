// Owner: Analytics
#include "analytics.h"
#include <iostream>
#include <iomanip>      

static const int CATEGORY_COUNT = 5;

static int countOf(const ExpenseArray& list) {
    return list.size;
}

static const Expense& itemAt(const ExpenseArray& list, int index) {
    return list.data[index];
}

void printCategorySummary(const ExpenseArray& list) {
    int n = countOf(list);

    if (n == 0) {
        std::cout << "Витрат ще немає\n";
        return;
    }

    double sums[CATEGORY_COUNT] = {0, 0, 0, 0, 0};
    double total = 0.0;

    
    for (int i = 0; i < n; ++i) {
        const Expense& e = itemAt(list, i);
        int c = static_cast<int>(e.category);        
        if (c >= 0 && c < CATEGORY_COUNT) {          
            sums[c] += e.amount;
            total += e.amount;
        }
    }

    if (total <= 0.0) {                              
        std::cout << "Витрат ще немає\n";
        return;
    }

    
    std::ios::fmtflags oldFlags = std::cout.flags();
    std::streamsize oldPrecision = std::cout.precision();
    std::cout << std::fixed << std::setprecision(2); 
    
    
    std::cout << "\nКатегорія            Сума       %\n";
    std::cout << "---------------------------------\n";

    for (int c = 0; c < CATEGORY_COUNT; ++c) {
        double percent = sums[c] / total * 100.0;    
        std::cout << std::left  << std::setw(15) << categoryToString(static_cast<Category>(c))
                  << std::right << std::setw(10) << sums[c]
                  << std::setw(7) << percent << "%\n";
    }

    std::cout << "---------------------------------\n";
    std::cout << "Разом          "                   
              << std::right << std::setw(10) << total
              << std::setw(7) << 100.0 << "%\n";

    std::cout.flags(oldFlags);                       
    std::cout.precision(oldPrecision);
}

double getTotalExpenses(const ExpenseArray& list) {
    double total = 0.0;
    for (int i = 0; i < countOf(list); ++i) {
        total += itemAt(list, i).amount;
    }
    return total;
}


double getPeriodSumRecursive(const ExpenseArray& list, int dayA, int dayB, int index) {

    if (index >= countOf(list)) {
        return 0.0;
    }

    const Expense& e = itemAt(list, index);
    double current = 0.0;
    if (e.day >= dayA && e.day <= dayB) {
        current = e.amount;
    }

    return current + getPeriodSumRecursive(list, dayA, dayB, index + 1);
}

void printExpensesInPeriod(const ExpenseArray& list, int dayA, int dayB) {
    std::ios::fmtflags oldFlags = std::cout.flags();
    std::streamsize oldPrecision = std::cout.precision();
    std::cout << std::fixed << std::setprecision(2);

    bool headerPrinted = false;   
    int found = 0;

    for (int i = 0; i < countOf(list); ++i) {
        const Expense& e = itemAt(list, i);
        if (e.day < dayA || e.day > dayB) continue;   
        
        if (!headerPrinted) {
            std::cout << "\nДень  Категорія         Сума  Примітка\n";
            std::cout << "------------------------------------------\n";
            headerPrinted = true;
        }
        std::cout << std::left  << std::setw(6)  << e.day
                  << std::left  << std::setw(12) << categoryToString(e.category)
                  << std::right << std::setw(10) << e.amount
                  << "  " << e.note << "\n";
        ++found;
    }

    if (found == 0) {
        std::cout << "У цьому періоді витрат немає\n";
    }

    std::cout.flags(oldFlags);
    std::cout.precision(oldPrecision);
}