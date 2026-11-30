# Evidence Table: змінні та функції

Таблиця складена за кодом гілки `main` (папка `src/`). Колонка «Рядки» вказує, де саме в файлі це знаходиться.

## 1. Типи даних і структури

| Назва | Вид | Файл (рядки) | Для чого |
|---|---|---|---|
| `Category` | `enum` | `expense.h` (7) | Категорії витрат: `FOOD`, `TRANSPORT`, `STUDY`, `FUN`, `OTHER`. |
| `Expense` | `struct` | `expense.h` (9–14) | Одна витрата. Поля: `day`, `category`, `amount`, `note`. |
| `ExpenseArray` | `struct` | `expense_array.h` (6–8) | Власний динамічний масив витрат: вказівник `data`, поточний `size`, місткість `capacity`. |
| `ActionType` | `enum class` | `action_stack.h` (5) | Тип дії для скасування: `Add` або `Delete`. |
| `Action` | `struct` | `action_stack.h` (6) | Запис в історії: тип дії, копія витрати, позиція в масиві (`index`). |
| `Node` | `struct` | `action_stack.h` (7) | Вузол зв'язного списку: значення `value` і вказівник `next` на наступний вузол. |
| `ActionStack` | `struct` | `action_stack.h` (8) | Стек історії дій: містить лише вказівник `top` на верхній вузол. |

## 2. Ключові змінні та константи

| Назва | Тип | Файл (рядки) | Для чого |
|---|---|---|---|
| `Expense::day` | `int` | `expense.h` (10) | День місяця (1–31). |
| `Expense::category` | `Category` | `expense.h` (11) | Категорія витрати. |
| `Expense::amount` | `double` | `expense.h` (12) | Сума витрати (більше 0). |
| `Expense::note` | `string` | `expense.h` (13) | Примітка (опис) до витрати. |
| `ExpenseArray::data` | `Expense*` | `expense_array.h` (7) | Вказівник на масив у купі (`new[]`). |
| `ExpenseArray::size` | `int` | `expense_array.h` (7) | Кількість витрат, які зараз збережені. |
| `ExpenseArray::capacity` | `int` | `expense_array.h` (7) | Скільки місця виділено; коли `size == capacity`, масив збільшується вдвічі. |
| `start_cap` | `const int` (= 4) | `expense_array.cpp` (5) | Початкова місткість масиву. |
| `newCap`, `newData` | `int`, `Expense*` | `expense_array.cpp` (23–24) | Нова місткість (×2) і новий масив у `growExpenses`, куди копіюються старі дані. |
| `Node::next` | `Node*` | `action_stack.h` (7) | Посилання на попередній (нижчий) елемент стека. |
| `ActionStack::top` | `Node*` | `action_stack.h` (8) | Вершина стека; `nullptr`, якщо історія порожня. |
| `CATEGORY_COUNT` | `static const int` (= 5) | `analytics.cpp` (6) | Кількість категорій для масиву сум. |
| `sums[CATEGORY_COUNT]` | `double[5]` | `analytics.cpp` (24) | Сума витрат окремо по кожній категорії. |
| `total` | `double` | `analytics.cpp` (25) | Загальна сума всіх витрат (для обчислення відсотків). |
| `percent` | `double` | `analytics.cpp` (52) | Частка категорії від загальної суми у %. |
| `oldFlags`, `oldPrecision` | `ios::fmtflags`, `streamsize` | `analytics.cpp` (43–44, 92–93) | Зберігають налаштування `cout`, щоб повернути їх після форматованого виводу. |
| `dayA`, `dayB` | `int` | `main.cpp` (27–28), `analytics.cpp` (76) | Початок і кінець періоду (дні місяця). |
| `periodSum` | `double` | `main.cpp` (35) | Результат рекурсивної суми за період. |
| `expenses` | `ExpenseArray` | `main.cpp` (41) | Головний масив усіх витрат програми. |
| `history` | `ActionStack` | `main.cpp` (44) | Стек історії для пункту «Скасувати». |
| `choice` | `int` | `main.cpp` (50) | Обраний пункт меню (0–10). |
| `limit` | `double` | `budget.cpp` (20) | Місячний ліміт, який вводить користувач. |
| `difference` | `long long` | `budget.cpp` (25) | Різниця «ліміт − витрачено» в копійках (щоб уникнути похибок `double`). |
| `choice`, `index`, `removed` | `int`, `int`, `Expense` | `delete.cpp` (16, 21, 22) | Номер від користувача, відповідний індекс масиву та копія видаленої витрати (для undo). |
| `maxIndex` | `int` | `display.cpp` (32) | Індекс найбільшої витрати при лінійному пошуку. |
| `categories[5]` | `const Category[5]` | `search.cpp` (20) | Список категорій для меню пошуку. |
| `query`, `lowerQuery` | `string` | `search.cpp` (52, 59) | Текст пошуку й його копія в нижньому регістрі. |
| `found` | `int` | `search.cpp` (36, 61), `analytics.cpp` (97) | Лічильник знайдених записів. |
| `dayText`, `categoryText`, `amountText`, `note` | `string` | `parser.cpp` (24–30) | Частини рядка, розібрані парсером. |
| `pos` | `size_t` | `parser.cpp` (23) | Поточна позиція в рядку під час розбору. |
| `dots` | `int` | `parser.cpp` (70) | Лічильник крапок у сумі (більше 1 означає помилку). |

## 3. Функції

| Функція | Файл (рядки) | Пункт меню | Для чого |
|---|---|---|---|
| `categoryToString(Category)` | `expense.cpp` (5) | — | Перетворює категорію на текст (`FOOD` → `"FOOD"`). |
| `parseCategory(input, out)` | `expense.cpp` (19) | 1, 2 | Перетворює текст на `Category` (регістр не важливий). Повертає `false`, якщо категорія невідома. |
| `isValidDay(day)` | `expense.cpp` (49) | 2 | Перевіряє, що день у межах 1–31. |
| `isValidAmount(amount)` | `expense.cpp` (56) | 2 | Перевіряє, що сума більша за 0. |
| `operator<<(ostream&, Expense&)` | `expense.cpp` (63) | 5, 9 | Перевантаження виводу: друкує витрату як `день КАТЕГОРІЯ сума примітка`. |
| `readInt(prompt, min, max)` | `input.cpp` (5) | 1, 5, 8, 9, меню | Безпечне введення цілого числа: питає знову, доки не введуть число в межах. |
| `readDouble(prompt, min)` | `input.cpp` (24) | 1, 7 | Безпечне введення дробового числа не менше `min`. |
| `readLine(prompt)` | `input.cpp` (43) | 1, 2, 5 | Читає цілий рядок через `getline`. |
| `initExpenses(list)` | `expense_array.cpp` (8) | старт | Створює масив: `size = 0`, `capacity = 4`, `new Expense[...]`. |
| `freeExpenses(list)` | `expense_array.cpp` (14) | 0 | Звільняє пам'ять `delete[]` і обнуляє поля. |
| `growExpenses(list)` | `expense_array.cpp` (22) | внутрішня | Збільшує місткість вдвічі, копіює дані, видаляє старий масив. |
| `pushExpense(list, e)` | `expense_array.cpp` (31) | 1, 2 | Додає витрату в кінець (з автоматичним `grow`). |
| `insertExpenseAt(list, index, e)` | `expense_array.cpp` (40) | 10 | Вставляє витрату на позицію зі зсувом елементів вправо (повернення видаленої). |
| `removeExpenseAt(list, index)` | `expense_array.cpp` (50) | 9, 10 | Видаляє елемент зі зсувом вліво. Повертає `false`, якщо індекс поза межами. |
| `addExpense(list, history, exp)` | `expense_array.cpp` (59) | 1 | Додає витрату й одразу записує дію `Add` в історію. |
| `initStack(history)` | `action_stack.cpp` (4) | старт | Робить стек порожнім (`top = nullptr`). |
| `freeStack(history)` | `action_stack.cpp` (8) | 0 | Проходить по списку й видаляє всі вузли. |
| `pushAction(history, type, e, index)` | `action_stack.cpp` (16) | 1, 2, 9 | Кладе нову дію на вершину стека (`new Node`). |
| `popAction(history, a)` | `action_stack.cpp` (21) | 10 | Знімає верхню дію зі стека. Повертає `false`, якщо стек порожній. |
| `undoLastAction(list, history)` | `undo.cpp` (6) | 10 | Скасовує останню дію: `Add` → `removeExpenseAt`, `Delete` → `insertExpenseAt`. |
| `addManual(expenses, history)` | `add_manual.cpp` (11) | 1 | Додає витрату по полях: день, категорія, сума, примітка. |
| `nextWord(line, pos)` | `parser.cpp` (8), `static` | 2 | Допоміжна: пропускає пробіли й повертає наступне слово (через `find` і `substr`). |
| `parseExpenseLine(line, out, error)` | `parser.cpp` (22) | 2 | Розбирає рядок «день категорія сума примітка» з перевірками. При помилці пише текст у `error`. |
| `addFromLine(arr, history)` | `parser.cpp` (121) | 2 | Читає рядок, парсить його, додає витрату й записує в історію. |
| `showTable(list)` | `display.cpp` (8) | 3 | Друкує таблицю всіх витрат з вирівняними колонками. |
| `showLargest(list)` | `display.cpp` (26) | 6 | Знаходить і показує найбільшу витрату (лінійний прохід). |
| `printCategorySummary(list)` | `analytics.cpp` (16) | 4 | Таблиця сум і відсотків за категоріями; порожній масив → «Витрат ще немає». |
| `getTotalExpenses(list)` | `analytics.cpp` (67) | — | Повертає загальну суму всіх витрат. |
| `getPeriodSumRecursive(list, dayA, dayB, index)` | `analytics.cpp` (76) | 8 | **Рекурсія**: база — `index >= size` → 0; крок — поточна сума (якщо день у періоді) + виклик для `index + 1`. |
| `printExpensesInPeriod(list, dayA, dayB)` | `analytics.cpp` (91) | 8 | Друкує витрати, що потрапили в період. |
| `countOf(list)`, `itemAt(list, i)` | `analytics.cpp` (8, 12), `static` | 4, 8 | Допоміжні: кількість елементів і доступ до елемента за індексом. |
| `checkBudget(arr)` | `budget.cpp` (19) | 7 | Питає ліміт, показує залишок або попередження про перевищення. |
| `toCents(value)` | `budget.cpp` (9), `static` | 7 | Перетворює суму в копійки (ціле число) для точного порівняння. |
| `totalAmount(arr)` | `budget.cpp` (12), `static` | 7 | Сумує всі витрати. |
| `deleteExpense(arr, history)` | `delete.cpp` (8) | 9 | Показує список, питає номер, видаляє витрату й записує `Delete` в історію. |
| `searchExpenses(arr)` | `search.cpp` (77) | 5 | Підменю пошуку: за категорією або за текстом. |
| `searchByCategory(arr)` | `search.cpp` (19), `static` | 5 | Показує витрати обраної категорії. |
| `searchByDescription(arr)` | `search.cpp` (51), `static` | 5 | Шукає текст у примітці через `find` (без урахування регістру). |
| `toLowerAscii(text)` | `search.cpp` (9), `static` | 5 | Переводить латиницю в нижній регістр. |
| `printMenu()` | `main.cpp` (11), `static` | меню | Друкує головне меню. |
| `handlePeriodSum(expenses)` | `main.cpp` (26), `static` | 8 | Питає дні, за потреби міняє їх місцями, викликає рекурсію й друкує суму. |
| `main()` | `main.cpp` (40) | — | Ініціалізує дані, у циклі `while(true)` + `switch` викликає пункти меню; `0` звільняє пам'ять і виходить. |
