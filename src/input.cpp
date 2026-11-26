// Owner: Core
#include "input.h"
#include <iostream>

int readInt(const string& prompt, int minValue, int maxValue) {
    int value;
    while (true) {
        cout << prompt;
        cin >> value;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Помилка. Введіть ціле число.\n";
        } else {
            cin.ignore(1000, '\n');
            if (value >= minValue && value <= maxValue) {
                return value;
            }
            cout << "Помилка. Число має бути від " << minValue << " до " << maxValue << ".\n";
        }
    }
}

double readDouble(const string& prompt, double minValue) {
    double value;
    while (true) {
        cout << prompt;
        cin >> value;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Помилка. Введіть число.\n";
        } else {
            cin.ignore(1000, '\n');
            if (value >= minValue) {
                return value;
            }
            cout << "Помилка. Число має бути не менше " << minValue << ".\n";
        }
    }
}

string readLine(const string& prompt) {
    cout << prompt;
    string line;
    getline(cin, line);
    return line;
}