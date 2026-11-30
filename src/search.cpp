// Owner: Docs/UX
#include <iostream>
#include <string>

#include "features.h"
#include "expense.h"
#include "input.h"

static std::string toLowerAscii(const std::string& text) {
    std::string result = text;
    for (std::string::size_type i = 0; i < result.size(); ++i) {
        if (result[i] >= 'A' && result[i] <= 'Z') {
            result[i] = static_cast<char>(result[i] - 'A' + 'a');
        }
    }
    return result;
}

static void searchByCategory(const ExpenseArray& arr) {
    const Category categories[5] = {
        FOOD,
        TRANSPORT,
        STUDY,
        FUN,
        OTHER
    };

    std::cout << "\nОберіть категорію:\n";
    for (int i = 0; i < 5; ++i) {
        std::cout << (i + 1) << ". " << categoryToString(categories[i]) << "\n";
    }

    int catChoice = readInt("Номер категорії (1-5): ", 1, 5);
    Category target = categories[catChoice - 1];

    int found = 0;
    for (int i = 0; i < arr.size; ++i) {
        if (arr.data[i].category == target) {
            std::cout << arr.data[i] << "\n";
            ++found;
        }
    }

    if (found == 0) {
        std::cout << "Нічого не знайдено.\n";
    } else {
        std::cout << "Знайдено витрат: " << found << "\n";
    }
}

static void searchByDescription(const ExpenseArray& arr) {
    std::string query = readLine("Введіть текст для пошуку в описі: ");

    if (query.empty()) {
        std::cout << "Помилка: текст для пошуку не може бути порожнім.\n";
        return;
    }

    std::string lowerQuery = toLowerAscii(query);

    int found = 0;
    for (int i = 0; i < arr.size; ++i) {
        std::string lowerNote = toLowerAscii(arr.data[i].note);
        if (lowerNote.find(lowerQuery) != std::string::npos) {
            std::cout << arr.data[i] << "\n";
            ++found;
        }
    }

    if (found == 0) {
        std::cout << "Нічого не знайдено.\n";
    } else {
        std::cout << "Знайдено витрат: " << found << "\n";
    }
}

void searchExpenses(const ExpenseArray& arr) {
    if (arr.size == 0) {
        std::cout << "Витрат ще немає.\n";
        return;
    }

    std::cout << "\n--- Пошук витрат ---\n"
              << "1. За категорією\n"
              << "2. За текстом в описі\n"
              << "0. Назад\n";

    int choice = readInt("Оберіть спосіб пошуку (0-2): ", 0, 2);

    if (choice == 1) {
        searchByCategory(arr);
    } else if (choice == 2) {
        searchByDescription(arr);
    }
}
