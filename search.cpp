// Owner: Docs/UX
#include <iostream>
#include <string>

#include "features.h"

using namespace std;

// Перетворює рядок на малі літери (<algorithm> заборонено, тому вручну)
static string toLowerText(const string& text) {
    string result = text;
    for (size_t i = 0; i < result.size(); i++) {
        if (result[i] >= 'A' && result[i] <= 'Z') {
            result[i] = result[i] - 'A' + 'a';   // 'P' -> 'p'
        }
    }
    return result;
}

// Пункт 5: пошук за частиною примітки без урахування регістру.
// Номер перед витратою такий самий, як у таблиці (п.3), тому його можна
// використати для видалення (п.9).
void searchByNote(const ExpenseArray& list, const string& query) {
    if (list.size == 0) {
        cout << "Витрат ще немає.\n";
        return;
    }

    string needle = toLowerText(query);
    int found = 0;

    for (int i = 0; i < list.size; i++) {
        string note = toLowerText(list.data[i].note);
        // find повертає string::npos, якщо підрядка немає
        if (note.find(needle) != string::npos) {
            cout << (i + 1) << ". " << list.data[i] << "\n";
            found++;
        }
    }

    if (found == 0) {
        cout << "Нічого не знайдено за запитом \"" << query << "\".\n";
    } else {
        cout << "Знайдено: " << found << "\n";
    }
}
