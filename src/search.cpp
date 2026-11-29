// Owner: Docs/UX
#include <iostream>
#include <string>

#include "features.h"
#include "expense.h"
#include "input.h"

// Перетворює великі латинські літери (A-Z) на малі (a-z) для пошуку без урахування регістру
static std::string toLowerAscii(const std::string& text) {
    std::string result = text;
    // std::string::size_type — беззнаковий тип для індексів рядка (уникає warning при -Wextra)
    for (std::string::size_type i = 0; i < result.size(); ++i) {
        if (result[i] >= 'A' && result[i] <= 'Z') {
            // У таблиці ASCII зсув від великої до малої літери однаковий для всього алфавіту
            result[i] = static_cast<char>(result[i] - 'A' + 'a');
        }
    }
    return result;
}

// Пошук усіх витрат із вибраною категорією
static void searchByCategory(const ExpenseArray& arr) {
    // Звичайний масив усіх 6 категорій згідно з expense.h
    const Category categories[6] = {
        Category::Food,
        Category::Transport,
        Category::Housing,
        Category::Entertainment,
        Category::Health,
        Category::Other
    };

    std::cout << "\nОберіть категорію:\n";
    for (int i = 0; i < 6; ++i) {
        std::cout << (i + 1) << ". " << categoryToString(categories[i]) << "\n";
    }

    int catChoice = readInt("Номер категорії (1-6): ", 1, 6);
    Category target = categories[catChoice - 1];

    int found = 0;
    for (int i = 0; i < arr.size(); ++i) {
        if (arr[i].category == target) {
            std::cout << arr[i] << "\n";
            ++found;
        }
    }

    if (found == 0) {
        std::cout << "Нічого не знайдено.\n";
    } else {
        std::cout << "Знайдено витрат: " << found << "\n";
    }
}

// Пошук витрат за частиною опису без урахування регістру (напр., "PIZZA" знайде "Pizza night")
static void searchByDescription(const ExpenseArray& arr) {
    std::string query = readLine("Введіть текст для пошуку в описі: ");

    if (query.empty()) {
        std::cout << "Помилка: текст для пошуку не може бути порожнім.\n";
        return;
    }

    // Приводимо запит до нижнього регістру один раз перед циклом
    std::string lowerQuery = toLowerAscii(query);

    int found = 0;
    for (int i = 0; i < arr.size(); ++i) {
        // Приводимо опис поточної витрати до нижнього регістру і шукаємо підрядок
        std::string lowerDesc = toLowerAscii(arr[i].description);
        if (lowerDesc.find(lowerQuery) != std::string::npos) {
            std::cout << arr[i] << "\n";
            ++found;
        }
    }

    if (found == 0) {
        std::cout << "Нічого не знайдено.\n";
    } else {
        std::cout << "Знайдено витрат: " << found << "\n";
    }
}

// Пункт 5 меню: підменю пошуку
void searchExpenses(const ExpenseArray& arr) {
    if (arr.size() == 0) {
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
