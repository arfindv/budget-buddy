// Owner: Core
#include "expense.h"
#include <iomanip>

string categoryToString(Category c) {
    if (c == FOOD) {
        return "FOOD";
    } else if (c == TRANSPORT) {
        return "TRANSPORT";
    } else if (c == STUDY) {
        return "STUDY";
    } else if (c == FUN) {
        return "FUN";
    } else {
        return "OTHER";
    }
}

bool parseCategory(const string& input, Category& outCategory) {
    string word = input;

    int n = word.length();
    for (int i = 0; i < n; i++) {
        if (word[i] >= 'a' && word[i] <= 'z') {
            word[i] = word[i] - 32;
        }
    }

    if (word == "FOOD") {
        outCategory = FOOD;
        return true;
    } else if (word == "TRANSPORT") {
        outCategory = TRANSPORT;
        return true;
    } else if (word == "STUDY") {
        outCategory = STUDY;
        return true;
    } else if (word == "FUN") {
        outCategory = FUN;
        return true;
    } else if (word == "OTHER") {
        outCategory = OTHER;
        return true;
    } else {
        return false;
    }
}

bool isValidDay(int day) {
    if (day >= 1 && day <= 31) {
        return true;
    }
    return false;
}

bool isValidAmount(double amount) {
    if (amount > 0) {
        return true;
    }
    return false;
}

ostream& operator<<(ostream& out, const Expense& e) {
    out << e.day << " " << categoryToString(e.category) << " " << fixed << setprecision(2) << e.amount << " " << e.note;
    return out;
}