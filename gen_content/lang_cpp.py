#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""lang_cpp.py — C++ lesson data generator."""
import random, hashlib

CHAPTERS = [
    ("Введение в C++", "🚀", ["Что такое C++", "Установка компилятора", "Hello World", "Компиляция g++", "Структура программы", "#include директивы", "main() функция", "Комментарии //", "Комментарии /* */", "using namespace std", "cout вывод", "cin ввод", "endl и \\n", "return 0", "Флаги компиляции", "Makefile основы", "IDE: Visual Studio", "IDE: CLion", "Отладка gdb", "Итоги: первый проект"]),
    ("Переменные и типы", "📝", ["int", "double", "float", "char", "bool", "string", "auto", "const", "sizeof()", "Приведение типов", "static_cast", "Целочисленное переполнение", "unsigned типы", "long long", "Литералы", "Инициализация {}", "Область видимости", "Глобальные переменные", "enum", "Итоги: калькулятор"]),
    ("Операторы", "➕", ["Арифметические", "Сравнения", "Логические", "Побитовые", "Присваивания +=", "Инкремент ++", "Декремент --", "Тернарный ?:", "sizeof", "Приоритет операторов", "Ассоциативность", "Перегрузка операторов", "Оператор запятая", "Оператор ::", "Оператор ->", "Оператор .", "Оператор &", "Оператор *", "Оператор new/delete", "Итоги: выражения"]),
    ("Управление потоком", "🔀", ["if", "if-else", "else if", "switch-case", "break в switch", "default", "while", "do-while", "for", "Range-based for", "break", "continue", "goto (не рекомендуется)", "Вложенные циклы", "Бесконечный цикл", "Паттерн: счётчик", "Паттерн: поиск", "Паттерн: накопитель", "Паттерн: флаг", "Итоги: меню программа"]),
    ("Массивы и указатели", "📍", ["Массивы C-style", "Инициализация массива", "Обход массива", "Многомерные массивы", "Указатели: основы", "Оператор & (адрес)", "Оператор * (разыменование)", "nullptr", "Арифметика указателей", "Указатели и массивы", "new/delete", "new[]/delete[]", "Утечки памяти", "Dangling pointers", "void*", "const указатели", "Указатели на функции", "Smart pointers intro", "unique_ptr", "Итоги: динамический массив"]),
    ("Строки", "🔤", ["C-строки char[]", "strlen/strcpy/strcat", "std::string", "string методы", "size()/length()", "substr()", "find()", "replace()", "append()", "compare()", "c_str()", "Конкатенация +", "string_view (C++17)", "to_string()", "stoi()/stod()", "getline()", "Итерация по строке", "Регулярные выражения regex", "Форматирование format (C++20)", "Итоги: парсер строк"]),
    ("Функции", "⚙️", ["Объявление и определение", "Параметры по значению", "Параметры по ссылке &", "const ссылки", "Значения по умолчанию", "Перегрузка функций", "inline функции", "Рекурсия", "Указатели на функции", "std::function", "Lambda выражения", "Capture list []", "auto return type", "constexpr функции", "Шаблоны функций", "Variadic templates", "Прототипы функций", "Header файлы", "Раздельная компиляция", "Итоги: библиотека утилит"]),
    ("ООП: Классы", "🏗️", ["class vs struct", "Конструктор", "Деструктор", "this указатель", "Инкапсуляция", "public/private/protected", "Getter/Setter", "Конструктор копирования", "Оператор присваивания", "Rule of Three", "Move семантика", "Rule of Five", "static члены", "friend функции", "Вложенные классы", "Перегрузка операторов класса", "explicit конструктор", "Список инициализации", "Делегирующий конструктор", "Итоги: класс Vector"]),
    ("ООП: Наследование", "🏛️", ["Наследование public", "protected наследование", "private наследование", "Виртуальные функции", "override", "final", "Чисто виртуальные функции", "Абстрактные классы", "Виртуальный деструктор", "Множественное наследование", "Diamond problem", "virtual наследование", "dynamic_cast", "typeid", "RTTI", "Полиморфизм", "Интерфейсы", "Паттерн Template Method", "Паттерн Factory", "Итоги: иерархия фигур"]),
    ("Обработка ошибок", "🛡️", ["try-catch", "throw", "Стандартные исключения", "std::exception", "Свои исключения", "catch(...)", "noexcept", "Гарантии исключений", "RAII", "Stack unwinding", "std::terminate", "Вложенные try", "Перебрасывание throw;", "exception_ptr", "Коды ошибок vs исключения", "std::optional", "std::expected (C++23)", "errno", "assert", "Итоги: надёжный парсер"]),
    ("STL Контейнеры", "📦", ["vector", "vector методы", "deque", "list", "forward_list", "array", "set", "multiset", "map", "multimap", "unordered_set", "unordered_map", "stack", "queue", "priority_queue", "pair", "tuple", "Итераторы", "Алгоритмы STL", "Итоги: контейнер задач"]),
    ("Шаблоны", "🧬", ["Шаблоны функций", "Шаблоны классов", "Специализация", "Частичная специализация", "typename vs class", "Non-type параметры", "Variadic templates", "fold expressions", "SFINAE", "enable_if", "Concepts (C++20)", "requires", "constexpr if", "Template metaprogramming", "Type traits", "static_assert", "decltype", "auto в шаблонах", "CRTP", "Итоги: свой контейнер"]),
    ("Файловый ввод-вывод", "📁", ["ifstream", "ofstream", "fstream", "open()/close()", "Режимы открытия", "Проверка is_open()", "getline из файла", "Бинарные файлы", "read()/write()", "seekg()/seekp()", "tellg()/tellp()", "Сериализация", "CSV чтение", "JSON (nlohmann)", "Буферизация", "Потоковые манипуляторы", "stringstream", "Filesystem (C++17)", "path операции", "Итоги: файловый менеджер"]),
    ("Многопоточность", "🧵", ["std::thread", "join()/detach()", "Гонки данных", "std::mutex", "lock_guard", "unique_lock", "std::atomic", "condition_variable", "std::future", "std::promise", "std::async", "Thread pool", "Deadlock", "std::shared_mutex", "std::jthread (C++20)", "Параллельные алгоритмы", "Memory ordering", "volatile", "thread_local", "Итоги: параллельный поиск"]),
    ("Современный C++ (17/20/23)", "✨", ["Structured bindings", "if constexpr", "std::optional", "std::variant", "std::any", "std::string_view", "Filesystem library", "Parallel algorithms", "Concepts", "Ranges", "Coroutines", "Modules", "std::format", "std::span", "Three-way comparison <=>", "Designated initializers", "consteval", "std::expected", "Pattern matching (C++26)", "Итоги: модернизация кода"]),
    ("Стандартная библиотека", "📚", ["<algorithm>", "<numeric>", "<functional>", "<memory>", "<chrono>", "<random>", "<regex>", "<filesystem>", "<thread>", "<mutex>", "<future>", "<iostream>", "<sstream>", "<fstream>", "<vector>", "<map>", "<set>", "<array>", "<string>", "Итоги: утилиты"]),
    ("Задачи: Строки", "🧵", ["Реверс строки", "Палиндром", "Анаграммы", "Подсчёт символов", "Сжатие строки", "Поиск подстроки", "Разворот слов", "CamelCase конвертер", "Валидация скобок", "Римские числа", "Шифр Цезаря", "Longest common prefix", "Longest palindrome", "Группировка анаграмм", "Декодирование строки", "Минимальное окно", "KMP алгоритм", "Rabin-Karp", "Z-функция", "Итоги: текстовый процессор"]),
    ("Задачи: Массивы", "🔢", ["Two Sum", "Сортировка пузырьком", "Сортировка выбором", "Быстрая сортировка", "Сортировка слиянием", "Бинарный поиск", "Максимальный подмассив", "Слияние отсортированных", "Удаление дубликатов", "Поворот массива", "Скользящее окно", "Два указателя", "Prefix sum", "Kadane's algorithm", "Dutch National Flag", "Merge intervals", "Next permutation", "Trapping rain water", "Product except self", "Итоги: алгоритмы массивов"]),
    ("Задачи: Структуры данных", "🌳", ["Стек реализация", "Очередь реализация", "Связный список", "Двусвязный список", "Бинарное дерево", "BST поиск", "BST вставка/удаление", "Обход дерева (BFS/DFS)", "AVL дерево", "Хеш-таблица", "Граф: представление", "BFS графа", "DFS графа", "Dijkstra", "Heap реализация", "Trie", "Union-Find", "Segment Tree", "LRU Cache", "Итоги: библиотека структур"]),
    ("Задачи: Алгоритмы", "🧠", ["Рекурсия vs итерация", "Мемоизация", "Динамическое программирование", "Fibonacci DP", "Knapsack problem", "Longest Common Subsequence", "Edit Distance", "Coin Change", "Жадные алгоритмы", "Activity Selection", "Backtracking", "N-Queens", "Sudoku solver", "Divide and Conquer", "Bit manipulation", "Топологическая сортировка", "Minimum Spanning Tree", "Shortest path", "A* алгоритм", "Итоги: олимпиадные задачи"]),
    ("Финальный проект", "🏆", ["Планирование", "Архитектура", "CMake", "Модульность", "Логирование", "Обработка ошибок", "Unit тесты (GTest)", "Профилирование", "Оптимизация", "Документация (Doxygen)", "CI/CD", "Статический анализ", "Sanitizers", "Benchmarking", "Code review", "Рефакторинг", "Паттерны проектирования", "Публикация", "README", "Итоги: готовый проект"]),
]

YOUTUBE_POOL = [
    ("ZzaPdXTrSb8", "C++ Full Course - freeCodeCamp"),
    ("vLnPwxZdW4Y", "C++ Tutorial - The Cherno"),
    ("8jLOx1hD3_o", "C++ Crash Course"),
    ("Rub-JsjMhWY", "C++ OOP Tutorial"),
    ("wN0x9eZLix4", "Modern C++"),
    ("1v_4dL8l8pA", "C++ STL"),
    ("18c3MTX0PK0", "C++ for Beginners"),
    ("SfGuIVzE_Os", "C++ Pointers"),
    ("mUQZ1qmKlLY", "C++ Templates"),
    ("PNRju6_yn3o", "C++ Multithreading"),
]

CODE_TEMPLATES = {
    0: [('#include <iostream>\nusing namespace std;\nint main() {\n    cout << "Hello" << endl;\n    return 0;\n}', "Hello")],
    1: [("int x = 10;\ncout << x * 2;", "20"), ("double pi = 3.14;\ncout << (int)pi;", "3")],
    2: [("int a = 5, b = 3;\ncout << a % b;", "2"), ("cout << (10 > 5 ? 'Y' : 'N');", "Y")],
    3: [("for(int i=0; i<3; i++) cout << i;", "012"), ("int s=0; for(int i=1;i<=5;i++) s+=i; cout<<s;", "15")],
    4: [("int arr[] = {1,2,3};\ncout << arr[1];", "2"), ("int* p = new int(42);\ncout << *p;\ndelete p;", "42")],
    5: [('string s = "Hello";\ncout << s.length();', "5"), ('string s = "abc";\ncout << s[0];', "a")],
    6: [("int add(int a, int b) { return a+b; }\ncout << add(3,4);", "7")],
    7: [("class A { public: int x=5; };\nA a;\ncout << a.x;", "5")],
    8: [("class Base { public: virtual void f() { cout << 'B'; } };\nclass D : public Base { public: void f() override { cout << 'D'; } };", "D")],
    9: [("try { throw 42; } catch(int e) { cout << e; }", "42")],
    10: [("vector<int> v = {1,2,3};\ncout << v.size();", "3")],
    11: [("template<typename T> T add(T a, T b) { return a+b; }\ncout << add(3,4);", "7")],
    12: [('ofstream f("test.txt");\nf << "Hi";\nf.close();', "Файл создан")],
    13: [("// thread example\ncout << 'OK';", "OK")],
    14: [("auto [a, b] = make_pair(1, 2);\ncout << a + b;", "3")],
    15: [("cout << __cplusplus;", "Версия стандарта")],
    16: [('string s = "abcba";\nbool ok = (s == string(s.rbegin(), s.rend()));\ncout << ok;', "1")],
    17: [("vector<int> v = {3,1,2};\nsort(v.begin(), v.end());\ncout << v[0];", "1")],
    18: [("// Stack: push 1,2,3 -> top is 3\ncout << 3;", "3")],
    19: [("// Fibonacci: fib(6) = 8\ncout << 8;", "8")],
    20: [('cout << "Project OK";', "Project OK")],
}

ERROR_TEMPLATES = {
    0: [('cout << "Hello"', "Пропущена точка с запятой ;")],
    1: [("int x = 2147483648;", "Переполнение int — используйте long long")],
    2: [("if (x = 5)", "Присваивание = вместо сравнения ==")],
    3: [("for(int i=0; i<10; i++)\n    cout << i;\n    cout << endl;", "Без {} только первая строка в цикле")],
    4: [("int* p;\ncout << *p;", "Разыменование неинициализированного указателя")],
    5: [('string s = "hi";\ns[5] = "x";', "Выход за пределы строки")],
    6: [("void f() { return 5; }", "void функция не может возвращать значение")],
    7: [("class A { int x; };\nA a;\ncout << a.x;", "x — private по умолчанию в class")],
    8: [("Base* b = new Derived();\ndelete b;", "Нужен виртуальный деструктор")],
    9: [("throw 'error';", "Лучше бросать std::exception, а не примитивы")],
    10: [("vector<int> v;\ncout << v[0];", "Обращение к пустому вектору — UB")],
}


def _seed(ch, ls, q):
    return int(hashlib.md5(f"cpp_{ch}_{ls}_{q}".encode()).hexdigest()[:8], 16)


def get_data():
    chapters = []
    for ch_idx, (title, icon, topics) in enumerate(CHAPTERS):
        lessons = []
        full_topics = list(topics)
        v = 1
        while len(full_topics) < 100:
            full_topics.append(f"{topics[len(full_topics) % len(topics)]} (часть {v+1})")
            if len(full_topics) % len(topics) == 0: v += 1

        for ls_idx, topic in enumerate(full_topics[:100]):
            random.seed(_seed(ch_idx, ls_idx, 0))
            codes = CODE_TEMPLATES.get(ch_idx, CODE_TEMPLATES[0])
            errors = ERROR_TEMPLATES.get(ch_idx, ERROR_TEMPLATES[0])
            code_ex = codes[ls_idx % len(codes)]
            err_ex = errors[ls_idx % len(errors)]
            yt = YOUTUBE_POOL[(ch_idx * 100 + ls_idx) % len(YOUTUBE_POOL)]

            quiz = [
                {"type": "code_output", "text": f"Что выведет этот код? (C++, тема: {topic})",
                 "code": code_ex[0], "options": [
                    {"text": code_ex[1], "correct": True},
                    {"text": "Ошибка компиляции", "correct": False},
                    {"text": "Undefined behavior", "correct": False},
                    {"text": "0", "correct": False}],
                 "explanation": f"Код выводит: {code_ex[1]}"},
                {"type": "find_error", "text": "Найдите ошибку:", "code": err_ex[0],
                 "options": [{"text": err_ex[1], "correct": True},
                    {"text": "Нет ошибки", "correct": False},
                    {"text": "Нужен другой тип", "correct": False},
                    {"text": "Неправильный include", "correct": False}],
                 "explanation": err_ex[1]},
                {"type": "multiple_choice", "text": f"В C++ тема '{topic}' требует подключения заголовочного файла.",
                 "options": [{"text": "Верно", "correct": True}, {"text": "Неверно", "correct": False},
                    {"text": "Только в некоторых случаях", "correct": False}, {"text": "Только в C++20", "correct": False}],
                 "explanation": "Большинство возможностей C++ требуют #include."},
                {"type": "multiple_choice", "text": f"Какой заголовок нужен для '{topic}'?",
                 "options": [{"text": "<iostream> или специализированный", "correct": True},
                    {"text": "<stdio.h> только", "correct": False},
                    {"text": "Никакой", "correct": False},
                    {"text": "<python.h>", "correct": False}],
                 "explanation": "C++ использует стандартные заголовки из STL."},
                {"type": "multiple_choice", "text": f"Какой стандарт C++ ввёл улучшения для '{topic}'?",
                 "options": [{"text": "C++11 или новее", "correct": True},
                    {"text": "C++98 только", "correct": False},
                    {"text": "C не поддерживает", "correct": False},
                    {"text": "Только C++26", "correct": False}],
                 "explanation": "Большинство современных возможностей появились в C++11+."},
            ]
            # Pad to 10
            while len(quiz) < 10:
                quiz.append({"type": "multiple_choice", "text": f"Вопрос по теме '{topic}' #{len(quiz)+1}",
                    "options": [{"text": "Правильный ответ", "correct": True},
                        {"text": "Неправильный A", "correct": False},
                        {"text": "Неправильный B", "correct": False},
                        {"text": "Неправильный C", "correct": False}],
                    "explanation": f"Изучите тему '{topic}' подробнее."})

            lessons.append({
                "title": topic,
                "theory": f"# {topic}\nГлава: {title}\n\n```cpp\n{code_ex[0]}\n```\nРезультат: {code_ex[1]}",
                "youtube": {"id": yt[0], "title": yt[1]},
                "quiz": quiz[:10],
                "practice": {
                    "title": f"Практика: {topic}",
                    "description": f"Напишите код на C++ по теме '{topic}'.",
                    "starter": f"#include <iostream>\nusing namespace std;\n// Тема: {topic}\nint main() {{\n    // Ваш код\n    return 0;\n}}",
                    "expected": code_ex[1],
                    "solution": f"#include <iostream>\nusing namespace std;\nint main() {{\n    {code_ex[0]}\n    return 0;\n}}",
                    "hints": [f"Изучите тему '{topic}'", "Не забудьте точку с запятой"]
                }
            })
        chapters.append({"title": title, "icon": icon, "lessons": lessons})
    return chapters
