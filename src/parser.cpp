// Owner: Parser
#include "parser.h"
#include "input.h"
#include <iostream>
#include <stdexcept>
using namespace std;

static string nextWord(const string& line, size_t& pos) {
    while (pos < line.size() && line[pos] == ' ')
        pos++;

    size_t end = line.find(' ', pos);

    if (end == string::npos)
        end = line.size();

    string word = line.substr(pos, end - pos);
    pos = end;
    return word;
}

bool parseExpenseLine(const string& line, Expense& out, string& error) {
    size_t pos = 0;
    string dayText = nextWord(line, pos);
    string categoryText = nextWord(line, pos);
    string amountText = nextWord(line, pos);
    while (pos < line.size() && line[pos] == ' ')
        pos++;

    string note = line.substr(pos);

    if (dayText.empty()) {
        error = "Порожній рядок.";
        return false;
    }

    if (categoryText.empty() || amountText.empty() || note.empty()) {
        error = "Введіть день, категорію, суму та примітку.";
        return false;
    }

    int day = 0;

    for (char c : dayText) {
        if (c < '0' || c > '9') {
            error = "День має бути цілим числом.";
            return false;
        }

        day = day * 10 + c - '0';

        if (day > 31) {
            error = "День має бути від 1 до 31.";
            return false;
        }
    }

    if (!isValidDay(day)) {
        error = "День має бути від 1 до 31.";
        return false;
    }

    Category category;

    if (!parseCategory(categoryText, category)) {
        error = "Невідома категорія.";
        return false;
    }

    int dots = 0;

    for (char c : amountText) {
        if (c == '.')
            dots++;
        else if (c < '0' || c > '9') {
            error = "Сума має бути додатним числом.";
            return false;
        }
    }

    if (dots > 1) {
        error = "Некоректна сума.";
        return false;
    }

    double amount;

    try {
        amount = stod(amountText);
    }
    catch (const invalid_argument&) {
        error = "Некоректна сума.";
        return false;
    }
    catch (const out_of_range&) {
        error = "Занадто велика або мала сума.";
        return false;
    }

    if (!isValidAmount(amount)) {
        error = "Сума має бути більшою за нуль.";
        return false;
    }

    for (char c : note) {
        if (c < ' ' || c > '~') {
            error = "Введіть примітку латиницею.";
            return false;
        }
    }

    out.day = day;
    out.category = category;
    out.amount = amount;
    out.note = note;

    error.clear();
    return true;
}

void addFromLine(ExpenseArray& arr, ActionStack& history) {
    string line = readLine("Введіть день, категорію, суму та примітку: ");
    Expense expense;
    string error;
    if (!parseExpenseLine(line, expense, error)) {
        cout << error << endl;
        return;
    }
    if (!pushExpense(arr, expense)) {
        cout << "Не вдалося додати витрату." << endl;
        return;
    }
    pushAction(history, ActionType::Add, expense, arr.size - 1);
    cout << "Витрату успішно додано." << endl;
}