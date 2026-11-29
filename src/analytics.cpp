// Owner: Analytics
#include "analytics.h"
#include <iostream>
#include <iomanip>      // setw, setprecision, fixed, left, right

// Скільки категорій в enum class Category: Food, Transport, Study, Fun, Other
// static = ця назва видима лише в цьому файлі
static const int CATEGORY_COUNT = 5;

// Скільки витрат у списку (допоміжна, видима лише в цьому файлі)
static int countOf(const ExpenseArray& list) {
    return list.size;
}

// Витрата з номером index (рахуємо з 0) (допоміжна, видима лише в цьому файлі)
static const Expense& itemAt(const ExpenseArray& list, int index) {
    return list.data[index];
}

// ---------------------------------------------------------------- п.4
void printCategorySummary(const ExpenseArray& list) {
    int n = countOf(list);

    // Порожній список: виходимо одразу, щоб не ділити на нуль
    if (n == 0) {
        std::cout << "Витрат ще немає\n";
        return;
    }

    // sums[0] — сума для Food, sums[1] — Transport, ... (порядок як в enum)
    double sums[CATEGORY_COUNT] = {0, 0, 0, 0, 0};
    double total = 0.0;

    // Один прохід по всіх витратах
    for (int i = 0; i < n; ++i) {
        const Expense& e = itemAt(list, i);
        int c = static_cast<int>(e.category);        // enum class -> число 0..4
        if (c >= 0 && c < CATEGORY_COUNT) {          // захист від виходу за межі масиву
            sums[c] += e.amount;
            total += e.amount;
        }
    }

    if (total <= 0.0) {                              // на всяк випадок: ділити на 0 не можна
        std::cout << "Витрат ще немає\n";
        return;
    }

    // Запам'ятовуємо налаштування cout, щоб повернути їх в кінці
    std::ios::fmtflags oldFlags = std::cout.flags();
    std::streamsize oldPrecision = std::cout.precision();
    std::cout << std::fixed << std::setprecision(2); // два знаки після коми

    // setw рахує БАЙТИ, а українські літери займають по 2 байти,
    // тому в рядках з українським текстом пробіли виставлено вручну.
    std::cout << "\nКатегорія            Сума       %\n";
    std::cout << "---------------------------------\n";

    for (int c = 0; c < CATEGORY_COUNT; ++c) {
        double percent = sums[c] / total * 100.0;    // частка категорії від усіх витрат
        std::cout << std::left  << std::setw(15) << categoryToString(static_cast<Category>(c))
                  << std::right << std::setw(10) << sums[c]
                  << std::setw(7) << percent << "%\n";
    }

    std::cout << "---------------------------------\n";
    std::cout << "Разом          "                   // "Разом" + 10 пробілів
              << std::right << std::setw(10) << total
              << std::setw(7) << 100.0 << "%\n";

    std::cout.flags(oldFlags);                       // повертаємо налаштування
    std::cout.precision(oldPrecision);
}

// ------------------------------------------------------- допоміжна для п.7
double getTotalExpenses(const ExpenseArray& list) {
    double total = 0.0;
    for (int i = 0; i < countOf(list); ++i) {
        total += itemAt(list, i).amount;
    }
    return total;
}

// ---------------------------------------------------------------- п.8
// РЕКУРСІЯ: функція викликає сама себе для наступної витрати.
double getPeriodSumRecursive(const ExpenseArray& list, int dayA, int dayB, int index) {
    // БАЗОВИЙ ВИПАДОК: витрати закінчились — додавати нічого, повертаємо 0.
    // Без нього функція викликала б себе нескінченно (переповнення стека).
    if (index >= countOf(list)) {
        return 0.0;
    }

    // Поточна витрата враховується, тільки якщо її день у межах [dayA, dayB] (межі входять)
    const Expense& e = itemAt(list, index);
    double current = 0.0;
    if (e.day >= dayA && e.day <= dayB) {
        current = e.amount;
    }

    // РЕКУРСИВНИЙ КРОК: ця витрата + сума всіх наступних
    return current + getPeriodSumRecursive(list, dayA, dayB, index + 1);
}

void printExpensesInPeriod(const ExpenseArray& list, int dayA, int dayB) {
    std::ios::fmtflags oldFlags = std::cout.flags();
    std::streamsize oldPrecision = std::cout.precision();
    std::cout << std::fixed << std::setprecision(2);

    bool headerPrinted = false;   // заголовок друкуємо тільки якщо є що показати
    int found = 0;

    for (int i = 0; i < countOf(list); ++i) {
        const Expense& e = itemAt(list, i);
        if (e.day < dayA || e.day > dayB) continue;   // не в періоді — пропускаємо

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