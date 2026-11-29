// Owner: Docs/UX
#include <iostream>
#include <string>

#include "features.h"
#include "expense.h"
#include "input.h"

// Пошук усіх витрат із вибраною категорією
static void searchByCategory(const ExpenseArray& arr) {
    // Звичайний масив усіх 6 категорій для вибору за номером 1-6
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
        // categoryToString перетворює значення enum на текст (напр. "Food")
        std::cout << (i + 1) << ". " << categoryToString(categories[i]) << "\n";
    }

    int catChoice = readInt("Номер категорії (1-6): ", 1, 6);
    // Віднімаємо 1, бо індекси в масиві починаються з 0
    Category target = categories[catChoice - 1];

    int found = 0; // Лічильник знайдених витрат
    for (int i = 0; i < arr.size(); ++i) {
        if (arr[i].category == target) {
            // Виводимо витрату через перевантажений operator<< із expense.h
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

// Пошук витрат, опис яких містить введений текст
static void searchByDescription(const ExpenseArray& arr) {
    std::string query = readLine("Введіть текст для пошуку в описі: ");

    // Захист від порожнього пошукового запиту
    if (query.empty()) {
        std::cout << "Помилка: текст для пошуку не може бути порожнім.\n";
        return;
    }

    int found = 0; // Лічильник знайдених витрат
    for (int i = 0; i < arr.size(); ++i) {
        // find повертає індекс першого входження або std::string::npos, якщо тексту немає
        if (arr[i].description.find(query) != std::string::npos) {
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
    // Уніфіковане повідомлення для порожнього списку витрат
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
