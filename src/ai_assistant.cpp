// Owner: Data Structures
// Бонус, пункт 11: ШІ-асистент.
#include <string>
#include "features.h"
#include "parser.h"
#include "input.h"
#include "ai_client.h"

// Інструкція для ШІ в режимі "питання про витрати"
static const char* ASSISTANT_RULES =
    "You are a helpful financial assistant for a small console expense tracker. "
    "Base your answers ONLY on the expense records and summary provided by the user; never invent non-existent expenses. "
    "Days are days of ONE month (1-31); the currency is not specified. "
    "Use the TOTAL / BY CATEGORY / BY WEEK / BY DAY lines as a reference, and feel free to perform your own exact arithmetic calculations (such as differences, averages, percentages, or comparisons) directly from the expense entries. "
    "If the question is about a period and its length is not given, compare the weeks and name the best fit. "
    "When asked for financial advice, savings tips, or to identify unnecessary/impulsive expenses, analyze the descriptions, categories, and amounts in the list to give practical, grounded recommendations. "
    "Reply in the same language as the question, in at most 7 short sentences. "
    "Plain text only: no markdown, no bullet lists, no tables, no emoji. "
    "If the provided data is empty or truly insufficient to answer, politely say so.Answer like a human";

// Інструкція для ШІ в режимі "розумний парсер"
static const char* PARSER_RULES =
    "You convert ONE free-form expense description, written in any language, into ONE line for a program. "
    "Output format, exactly: DAY CATEGORY AMOUNT NOTE. "
    "DAY = integer 1-31 (day of month). "
    "CATEGORY = exactly one of FOOD, TRANSPORT, STUDY, FUN, OTHER. "
    "AMOUNT = positive number, dot as decimal separator, no currency, no spaces. "
    "NOTE = short description in English: Latin letters, digits and spaces only. "
    "If the day or the amount is missing, or the text is not an expense, output only the word ERROR. "
    "Output nothing except that single line: no quotes, no explanations. "
    "Example: '12-го числа піца з друзями 99,5 грн' -> 12 FOOD 99.50 Pizza with friends";

// Сума → текст із двома знаками після крапки (без <sstream>): 120.5 -> "120.50"
static std::string money(double value) {
    long long cents = static_cast<long long>(value * 100.0 + 0.5);  // рахуємо в копійках, округлюємо
    long long fraction = cents % 100;
    std::string text = std::to_string(cents / 100) + ".";
    if (fraction < 10) text += "0";                                 // 5 копійок → ".05", а не ".5"
    text += std::to_string(fraction);
    return text;
}

// Збирає з масиву витрат текст для ШІ: усі рядки + готові підсумки (щоб ШІ не рахував сам і не помилявся)
static std::string buildDataContext(const ExpenseArray& arr) {
    double byCategory[5] = {0, 0, 0, 0, 0};   // сума по кожній категорії
    double byWeek[5] = {0, 0, 0, 0, 0};       // дні 1-7, 8-14, 15-21, 22-28, 29-31
    double byDay[32] = {0};                   // byDay[d] — сума за d-те число
    double total = 0.0;

    std::string text = "EXPENSES (day of month; category; amount; note):\n";
    for (int i = 0; i < arr.size; ++i) {
        const Expense& e = arr.data[i];
        text += std::to_string(i + 1) + ") day " + std::to_string(e.day) + "; " +
                categoryToString(e.category) + "; " + money(e.amount) + "; " + e.note + "\n";

        int c = static_cast<int>(e.category);
        if (c >= 0 && c < 5) byCategory[c] += e.amount;
        if (e.day >= 1 && e.day <= 31) {
            byDay[e.day] += e.amount;
            byWeek[(e.day - 1) / 7] += e.amount;
        }
        total += e.amount;
    }

    text += "TOTAL: " + money(total) + "\n";

    text += "BY CATEGORY:";
    for (int c = 0; c < 5; ++c) {
        text += " " + categoryToString(static_cast<Category>(c)) + "=" + money(byCategory[c]) + ";";
    }

    text += "\nBY WEEK:";
    for (int w = 0; w < 5; ++w) {
        int from = w * 7 + 1;
        int to = (w == 4) ? 31 : from + 6;
        text += " days " + std::to_string(from) + "-" + std::to_string(to) + "=" + money(byWeek[w]) + ";";
    }

    text += "\nBY DAY (only days with expenses):";
    for (int d = 1; d <= 31; ++d) {
        if (byDay[d] > 0.0) {
            text += " day " + std::to_string(d) + "=" + money(byDay[d]) + ";";
        }
    }
    text += "\n";
    return text;
}

// Прибирає з країв рядка пробіли, лапки й зворотні апострофи 
static std::string stripEdges(const std::string& s) {
    const std::string junk = " \t\r\"'`";
    std::string::size_type begin = s.find_first_not_of(junk);
    if (begin == std::string::npos) return "";
    std::string::size_type end = s.find_last_not_of(junk);
    return s.substr(begin, end - begin + 1);
}

// Бере перший непорожній рядок відповіді
static std::string firstLine(const std::string& text) {
    std::string::size_type start = 0;
    while (start < text.size()) {
        std::string::size_type end = text.find('\n', start);
        if (end == std::string::npos) end = text.size();
        std::string line = stripEdges(text.substr(start, end - start));
        if (!line.empty()) return line;
        start = end + 1;
    }
    return "";
}

// Режим 1: питання про витрати
static void askQuestion(const ExpenseArray& arr) {
    if (arr.size == 0) {
        std::cout << "Витрат ще немає.\n";
        return;
    }

    std::string question = readLine("Ваше питання про витрати: ");
    if (question.empty()) {
        std::cout << "Помилка. Питання не може бути порожнім.\n";
        return;
    }

    std::string message = buildDataContext(arr) + "\nQUESTION: " + question;
    std::string answer;
    std::string error;
    std::cout << "Аналізую дані...\n";
    if (!askAI(ASSISTANT_RULES, message, answer, error)) {
        std::cout << "ШІ недоступний: " << error << "\n";
        return;
    }
    std::cout << "\n=== Відповідь ШІ ===\n" << answer << "\n====================\n";
}

// Режим 2: вільний текст → витрата
static void addFromText(ExpenseArray& arr, ActionStack& history) {
    std::string text = readLine("Опишіть витрату своїми словами (будь-якою мовою, вкажіть число місяця): ");
    if (text.empty()) {
        std::cout << "Помилка. Текст не може бути порожнім.\n";
        return;
    }

    std::string answer;
    std::string error;
    std::cout << "Розбираю текст...\n";
    if (!askAI(PARSER_RULES, text, answer, error)) {
        std::cout << "ШІ недоступний: " << error << "\n";
        return;
    }

    std::string line = firstLine(answer);

    // Правильний рядок витрати завжди починається з цифри (день). Інакше ШІ відповів ERROR або щось дивне.
    if (line.empty() || line[0] < '0' || line[0] > '9') {
        std::cout << "ШІ не зміг розпізнати витрату (потрібні число місяця, сума й опис).\n";
        return;
    }

    // ШІ можна помилитися, тому його рядок перевіряє той самий ручний парсер, що й у пункті 2
    Expense expense;
    std::string parseError;
    if (!parseExpenseLine(line, expense, parseError)) {
        std::cout << "ШІ повернув некоректний рядок \"" << line << "\": " << parseError << "\n";
        return;
    }

    std::cout << "Розпізнано: " << expense << "\n";
    std::string answerYesNo = readLine("Додати цю витрату? (y/n): ");
    if (answerYesNo != "y" && answerYesNo != "Y") {
        std::cout << "Скасовано.\n";
        return;
    }

    // addExpense додає витрату і записує дію в стек історії, тож "10. Скасувати" теж працюватиме
    if (addExpense(arr, history, expense)) {
        std::cout << "Витрату успішно додано.\n";
    } else {
        std::cout << "Помилка. Не вдалося додати витрату.\n";
    }
}

// Пункт 11: підменю ШІ-асистента
void aiAssistantMenu(ExpenseArray& arr, ActionStack& history) {
    std::cout << "\n--- ШІ-асистент ---\n"
    << "1. Запитати ШІ про мої витрати\n"
    << "2. Додати витрату вільним текстом (будь-якою мовою)\n"
    << "0. Назад\n";

    int choice = readInt("Оберіть спосіб (0-2): ", 0, 2);
    if (choice == 1) {
        askQuestion(arr);
    } else if (choice == 2) {
        addFromText(arr, history);
    }
}
