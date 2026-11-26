// Owner: Core
#pragma once
#include <iostream>
#include <string>
using namespace std;

enum Category { FOOD, TRANSPORT, STUDY, FUN, OTHER };

struct Expense {
    int day;
    Category category;
    double amount;
    string note;
};

string categoryToString(Category c);
bool parseCategory(const string& input, Category& outCategory);
bool isValidDay(int day);
bool isValidAmount(double amount);
ostream& operator<<(ostream& out, const Expense& e);