#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
Generate C++ lessons XML with REAL content from internet sources.
Structure per lesson: Theory + Video + Quiz(5) + Practice + MiniGame(fill-blank)
Source: PYnative.com exercises, LinkedIn quiz, Exercism
"""
import xml.etree.ElementTree as ET
import os, re, html

OUTPUT = r"C:\Projects\Hi Script!\Debug\Content\lessons_cpp.xml"

def esc(t): return html.escape(str(t), quote=True)

# ============ CHAPTERS WITH REAL CONTENT ============
CHAPTERS = [
    {
        "title": "Ввод-вывод и переменные",
        "icon": "📝",
        "lessons": [
            {
                "title": "Hello World и cout",
                "theory": "# Первая программа на C++\n\nКаждая программа на C++ начинается с функции main().\nДля вывода текста используется cout из библиотеки iostream.\n\n```cpp\n#include <iostream>\nusing namespace std;\n\nint main() {\n    cout << \"Hello, World!\" << endl;\n    return 0;\n}\n```\n\n- `#include <iostream>` — подключает библиотеку ввода-вывода\n- `cout <<` — выводит текст на экран\n- `endl` — перенос строки\n- `return 0` — программа завершилась успешно",
                "video": ("ZzaPdXTrSb8", "C++ Full Course"),
                "quiz": [
                    {"q": "Какая функция является точкой входа в программу C++?", "opts": ["main()", "start()", "begin()", "run()"], "ans": 0},
                    {"q": "Какой оператор используется для вывода в C++?", "opts": ["cout <<", "print()", "echo", "printf()"], "ans": 0},
                    {"q": "Что делает #include <iostream>?", "opts": ["Подключает библиотеку ввода-вывода", "Создаёт переменную", "Запускает программу", "Объявляет функцию"], "ans": 0},
                    {"q": "Что выведет: cout << 5 + 3;", "opts": ["8", "5 + 3", "53", "Ошибку"], "ans": 0},
                    {"q": "Чем заканчивается каждый оператор в C++?", "opts": ["Точкой с запятой ;", "Точкой .", "Двоеточием :", "Запятой ,"], "ans": 0},
                ],
                "practice": {
                    "desc": "Напишите программу, которая выводит 'Hello, C++!' на экран.",
                    "starter": '#include <iostream>\nusing namespace std;\n\nint main() {\n    // Ваш код здесь\n    return 0;\n}',
                    "solution": '#include <iostream>\nusing namespace std;\n\nint main() {\n    cout << "Hello, C++!" << endl;\n    return 0;\n}',
                    "expected": "Hello, C++!",
                },
                "minigame": {
                    "type": "fill_blank",
                    "code": '#include <iostream>\nusing namespace std;\n\nint main() {\n    ___ << "Hello" << endl;\n    return 0;\n}',
                    "blank": "cout",
                    "options": ["cout", "cin", "print", "echo"],
                },
            },
            {
                "title": "Переменные и типы данных",
                "theory": "# Переменные в C++\n\nПеременная — именованная область памяти для хранения данных.\n\n```cpp\nint age = 20;        // целое число\ndouble pi = 3.14;    // дробное число\nchar grade = 'A';    // символ\nstring name = \"Hi\";  // строка\nbool active = true;  // логическое\n```\n\n## Основные типы:\n| Тип | Размер | Пример |\n|-----|--------|--------|\n| int | 4 байта | 42 |\n| double | 8 байт | 3.14 |\n| char | 1 байт | 'A' |\n| bool | 1 байт | true |\n| string | ? | \"text\" |",
                "video": ("vLnPwxZdW4Y", "C++ Variables"),
                "quiz": [
                    {"q": "Какой тип данных хранит целые числа?", "opts": ["int", "double", "char", "string"], "ans": 0},
                    {"q": "Сколько байт занимает int?", "opts": ["4", "1", "8", "2"], "ans": 0},
                    {"q": "Какой тип для дробных чисел?", "opts": ["double", "int", "char", "bool"], "ans": 0},
                    {"q": "Что хранит тип bool?", "opts": ["true или false", "Числа", "Символы", "Строки"], "ans": 0},
                    {"q": "Как объявить переменную x со значением 10?", "opts": ["int x = 10;", "x = 10", "var x = 10;", "let x = 10;"], "ans": 0},
                ],
                "practice": {
                    "desc": "Объявите переменную age = 20 и выведите её значение.",
                    "starter": '#include <iostream>\nusing namespace std;\n\nint main() {\n    // Объявите переменную и выведите\n    return 0;\n}',
                    "solution": '#include <iostream>\nusing namespace std;\n\nint main() {\n    int age = 20;\n    cout << age << endl;\n    return 0;\n}',
                    "expected": "20",
                },
                "minigame": {
                    "type": "fill_blank",
                    "code": '___ x = 42;\ncout << x;',
                    "blank": "int",
                    "options": ["int", "str", "var", "num"],
                },
            },
            {
                "title": "Арифметические операции",
                "theory": "# Арифметика в C++\n\n```cpp\nint a = 20, b = 10;\ncout << a + b;  // 30 (сложение)\ncout << a - b;  // 10 (вычитание)\ncout << a * b;  // 200 (умножение)\ncout << a / b;  // 2 (деление)\ncout << a % b;  // 0 (остаток)\n```\n\n## Важно:\n- При делении двух int результат тоже int: `7/2 = 3`\n- Для дробного результата используйте double: `7.0/2 = 3.5`\n- `%` работает только с целыми числами",
                "video": ("8jLOx1hD3_o", "C++ Operators"),
                "quiz": [
                    {"q": "Что выведет: cout << 20 / 3;", "opts": ["6", "6.67", "7", "Ошибку"], "ans": 0},
                    {"q": "Что делает оператор %?", "opts": ["Возвращает остаток от деления", "Делит числа", "Умножает", "Возводит в степень"], "ans": 0},
                    {"q": "Результат 7 / 2 (оба int)?", "opts": ["3", "3.5", "4", "3.0"], "ans": 0},
                    {"q": "Как получить дробный результат деления?", "opts": ["Использовать double: 7.0/2", "7/2.0 не поможет", "Использовать int", "Невозможно"], "ans": 0},
                    {"q": "Что выведет: cout << 10 % 3;", "opts": ["1", "3", "0", "3.33"], "ans": 0},
                ],
                "practice": {
                    "desc": "Вычислите и выведите сумму, разность и произведение чисел 20 и 10.",
                    "starter": '#include <iostream>\nusing namespace std;\n\nint main() {\n    int a = 20, b = 10;\n    // Выведите сумму, разность, произведение\n    return 0;\n}',
                    "solution": '#include <iostream>\nusing namespace std;\n\nint main() {\n    int a = 20, b = 10;\n    cout << a+b << endl;\n    cout << a-b << endl;\n    cout << a*b << endl;\n    return 0;\n}',
                    "expected": "30\n10\n200",
                },
                "minigame": {
                    "type": "fill_blank",
                    "code": 'int result = 10 ___ 3; // остаток от деления\ncout << result; // 1',
                    "blank": "%",
                    "options": ["%", "/", "*", "-"],
                },
            },
        ],
    },
    {
        "title": "Управление потоком",
        "icon": "🔀",
        "lessons": [
            {
                "title": "Условие if-else",
                "theory": "# Условные операторы\n\n```cpp\nint age = 18;\n\nif (age >= 18) {\n    cout << \"Совершеннолетний\";\n} else {\n    cout << \"Несовершеннолетний\";\n}\n```\n\n## Операторы сравнения:\n- `==` равно\n- `!=` не равно\n- `>` `<` `>=` `<=`\n\n## Логические операторы:\n- `&&` И (оба условия)\n- `||` ИЛИ (хотя бы одно)\n- `!` НЕ (отрицание)",
                "video": ("ZzaPdXTrSb8", "C++ If Else"),
                "quiz": [
                    {"q": "Что выведет if(5 > 3) cout << \"Yes\";?", "opts": ["Yes", "No", "Ничего", "Ошибку"], "ans": 0},
                    {"q": "Какой оператор означает 'равно'?", "opts": ["==", "=", "!=", "==="], "ans": 0},
                    {"q": "Что означает &&?", "opts": ["Логическое И", "Логическое ИЛИ", "Не равно", "Присваивание"], "ans": 0},
                    {"q": "Когда выполняется блок else?", "opts": ["Когда условие if ложно", "Всегда", "Когда условие if истинно", "Никогда"], "ans": 0},
                    {"q": "Результат: 10 % 2 == 0?", "opts": ["true (10 чётное)", "false", "0", "Ошибка"], "ans": 0},
                ],
                "practice": {
                    "desc": "Проверьте, является ли число 10 чётным. Выведите 'even' или 'odd'.",
                    "starter": '#include <iostream>\nusing namespace std;\n\nint main() {\n    int n = 10;\n    // Проверьте чётность\n    return 0;\n}',
                    "solution": '#include <iostream>\nusing namespace std;\n\nint main() {\n    int n = 10;\n    if(n % 2 == 0) cout << "even";\n    else cout << "odd";\n    return 0;\n}',
                    "expected": "even",
                },
                "minigame": {
                    "type": "fill_blank",
                    "code": 'if (age ___ 18) {\n    cout << "Взрослый";\n}',
                    "blank": ">=",
                    "options": [">=", "==", "<=", "!="],
                },
            },
            {
                "title": "Цикл for",
                "theory": "# Цикл for\n\nПовторяет блок кода заданное количество раз.\n\n```cpp\nfor (int i = 1; i <= 5; i++) {\n    cout << i << \" \";\n}\n// Вывод: 1 2 3 4 5\n```\n\n## Структура:\n```\nfor (начало; условие; шаг) {\n    // тело цикла\n}\n```\n\n- **начало**: `int i = 1` — начальное значение\n- **условие**: `i <= 5` — пока истинно, цикл работает\n- **шаг**: `i++` — увеличение после каждой итерации",
                "video": ("vLnPwxZdW4Y", "C++ Loops"),
                "quiz": [
                    {"q": "Сколько раз выполнится: for(int i=0; i<3; i++)?", "opts": ["3", "4", "2", "Бесконечно"], "ans": 0},
                    {"q": "Что делает i++?", "opts": ["Увеличивает i на 1", "Уменьшает i на 1", "Умножает на 2", "Ничего"], "ans": 0},
                    {"q": "Что выведет: for(int i=1;i<=3;i++) cout<<i;", "opts": ["123", "1 2 3", "012", "321"], "ans": 0},
                    {"q": "Когда цикл for завершается?", "opts": ["Когда условие становится false", "После 10 итераций", "Никогда", "Когда i = 0"], "ans": 0},
                    {"q": "Как сделать цикл от 5 до 1?", "opts": ["for(int i=5; i>=1; i--)", "for(int i=1; i<=5; i++)", "for(int i=5; i>1; i++)", "Невозможно"], "ans": 0},
                ],
                "practice": {
                    "desc": "Выведите сумму чисел от 1 до 10.",
                    "starter": '#include <iostream>\nusing namespace std;\n\nint main() {\n    int sum = 0;\n    // Цикл для суммы 1..10\n    return 0;\n}',
                    "solution": '#include <iostream>\nusing namespace std;\n\nint main() {\n    int sum = 0;\n    for(int i=1; i<=10; i++) sum += i;\n    cout << sum << endl;\n    return 0;\n}',
                    "expected": "55",
                },
                "minigame": {
                    "type": "fill_blank",
                    "code": 'for (int i = 0; i < 5; ___) {\n    cout << i;\n}',
                    "blank": "i++",
                    "options": ["i++", "i--", "i+1", "++1"],
                },
            },
            {
                "title": "Цикл while",
                "theory": "# Цикл while\n\nВыполняет блок кода пока условие истинно.\n\n```cpp\nint n = 5;\nwhile (n > 0) {\n    cout << n << \" \";\n    n--;\n}\n// Вывод: 5 4 3 2 1\n```\n\n## Отличие от for:\n- `for` — когда известно количество итераций\n- `while` — когда условие выхода зависит от логики\n\n⚠️ Не забывайте изменять условие внутри цикла, иначе — бесконечный цикл!",
                "video": ("8jLOx1hD3_o", "C++ While Loop"),
                "quiz": [
                    {"q": "Что выведет: int x=3; while(x>0){cout<<x;x--;}?", "opts": ["321", "123", "3 2 1", "Бесконечный цикл"], "ans": 0},
                    {"q": "Когда while завершается?", "opts": ["Когда условие false", "После 10 раз", "Никогда", "Когда x=0"], "ans": 0},
                    {"q": "Что будет если забыть x-- в while(x>0)?", "opts": ["Бесконечный цикл", "Ошибка компиляции", "Цикл не выполнится", "x станет 0"], "ans": 0},
                    {"q": "while(false) { cout<<1; } — сколько раз выполнится?", "opts": ["0 раз", "1 раз", "Бесконечно", "Ошибка"], "ans": 0},
                    {"q": "Как прервать цикл досрочно?", "opts": ["break;", "stop;", "exit;", "end;"], "ans": 0},
                ],
                "practice": {
                    "desc": "Используя while, выведите числа от 5 до 1.",
                    "starter": '#include <iostream>\nusing namespace std;\n\nint main() {\n    int n = 5;\n    // while цикл\n    return 0;\n}',
                    "solution": '#include <iostream>\nusing namespace std;\n\nint main() {\n    int n = 5;\n    while(n > 0) { cout << n << endl; n--; }\n    return 0;\n}',
                    "expected": "5\n4\n3\n2\n1",
                },
                "minigame": {
                    "type": "fill_blank",
                    "code": 'int n = 10;\nwhile (n ___ 0) {\n    cout << n;\n    n--;\n}',
                    "blank": ">",
                    "options": [">", "<", "==", ">="],
                },
            },
        ],
    },
    {
        "title": "Функции",
        "icon": "⚙️",
        "lessons": [
            {
                "title": "Создание функций",
                "theory": "# Функции в C++\n\nФункция — блок кода, который можно вызывать многократно.\n\n```cpp\nint add(int a, int b) {\n    return a + b;\n}\n\nint main() {\n    cout << add(3, 5); // 8\n    return 0;\n}\n```\n\n## Структура:\n```\nтип_возврата имя(параметры) {\n    // тело\n    return значение;\n}\n```\n\n- `void` — функция ничего не возвращает\n- `return` — возвращает результат и завершает функцию",
                "video": ("ZzaPdXTrSb8", "C++ Functions"),
                "quiz": [
                    {"q": "Что возвращает функция void?", "opts": ["Ничего", "0", "null", "Ошибку"], "ans": 0},
                    {"q": "Как вызвать функцию add(int a, int b)?", "opts": ["add(3, 5)", "add 3 5", "call add(3,5)", "int add = 3+5"], "ans": 0},
                    {"q": "Что делает return?", "opts": ["Возвращает значение и завершает функцию", "Печатает значение", "Создаёт переменную", "Ничего"], "ans": 0},
                    {"q": "Можно ли вызвать функцию несколько раз?", "opts": ["Да", "Нет", "Только 2 раза", "Только в main"], "ans": 0},
                    {"q": "int square(int n){return n*n;} — что вернёт square(4)?", "opts": ["16", "8", "4", "44"], "ans": 0},
                ],
                "practice": {
                    "desc": "Напишите функцию factorial(n), вычисляющую факториал. Выведите factorial(5).",
                    "starter": '#include <iostream>\nusing namespace std;\n\n// Напишите функцию factorial\n\nint main() {\n    cout << factorial(5) << endl;\n    return 0;\n}',
                    "solution": '#include <iostream>\nusing namespace std;\n\nlong long factorial(int n) {\n    if(n<=1) return 1;\n    return n * factorial(n-1);\n}\n\nint main() {\n    cout << factorial(5) << endl;\n    return 0;\n}',
                    "expected": "120",
                },
                "minigame": {
                    "type": "fill_blank",
                    "code": 'int multiply(int a, int b) {\n    ___ a * b;\n}',
                    "blank": "return",
                    "options": ["return", "print", "cout", "give"],
                },
            },
        ],
    },
    {
        "title": "Массивы",
        "icon": "📋",
        "lessons": [
            {
                "title": "Основы массивов",
                "theory": "# Массивы в C++\n\nМассив — набор элементов одного типа.\n\n```cpp\nint arr[5] = {10, 20, 30, 40, 50};\n\ncout << arr[0]; // 10 (первый элемент)\ncout << arr[4]; // 50 (последний)\n\n// Перебор массива\nfor(int i = 0; i < 5; i++) {\n    cout << arr[i] << \" \";\n}\n```\n\n## Важно:\n- Индексация начинается с 0\n- `arr[5]` — ошибка! (выход за границы)\n- Размер массива фиксирован при объявлении",
                "video": ("vLnPwxZdW4Y", "C++ Arrays"),
                "quiz": [
                    {"q": "Какой индекс у первого элемента массива?", "opts": ["0", "1", "-1", "Любой"], "ans": 0},
                    {"q": "int arr[3] = {5,10,15}; Что такое arr[2]?", "opts": ["15", "10", "5", "Ошибка"], "ans": 0},
                    {"q": "Можно ли изменить размер массива после объявления?", "opts": ["Нет", "Да", "Только увеличить", "Только уменьшить"], "ans": 0},
                    {"q": "Что произойдёт при arr[10] если массив из 5 элементов?", "opts": ["Неопределённое поведение", "Ошибка компиляции", "Вернёт 0", "Программа остановится"], "ans": 0},
                    {"q": "Как узнать размер массива int arr[5]?", "opts": ["sizeof(arr)/sizeof(arr[0])", "arr.size()", "arr.length", "len(arr)"], "ans": 0},
                ],
                "practice": {
                    "desc": "Найдите и выведите максимальный элемент массива {10, 30, 40, 60, 20}.",
                    "starter": '#include <iostream>\nusing namespace std;\n\nint main() {\n    int arr[5] = {10, 30, 40, 60, 20};\n    // Найдите максимум\n    return 0;\n}',
                    "solution": '#include <iostream>\nusing namespace std;\n\nint main() {\n    int arr[5] = {10, 30, 40, 60, 20};\n    int mx = arr[0];\n    for(int i=1;i<5;i++) if(arr[i]>mx) mx=arr[i];\n    cout << mx << endl;\n    return 0;\n}',
                    "expected": "60",
                },
                "minigame": {
                    "type": "fill_blank",
                    "code": 'int arr[3] = {5, 10, 15};\ncout << arr[___]; // выведет 10',
                    "blank": "1",
                    "options": ["1", "0", "2", "10"],
                },
            },
        ],
    },
    {
        "title": "Строки",
        "icon": "🧵",
        "lessons": [
            {
                "title": "Строки string",
                "theory": "# Строки в C++\n\nДля работы со строками используется класс `string` из `<string>`.\n\n```cpp\n#include <string>\nusing namespace std;\n\nstring name = \"Hello\";\ncout << name.length(); // 5\ncout << name[0];       // 'H'\n\nstring full = name + \" World\"; // конкатенация\n```\n\n## Основные методы:\n- `length()` / `size()` — длина\n- `substr(pos, len)` — подстрока\n- `find(str)` — поиск\n- `append(str)` — добавление",
                "video": ("vLnPwxZdW4Y", "C++ Strings"),
                "quiz": [
                    {"q": "Как получить длину строки s?", "opts": ["s.length()", "len(s)", "s.len", "strlen(s)"], "ans": 0},
                    {"q": "Что вернёт \"Hello\"[1]?", "opts": ["'e'", "'H'", "'l'", "'o'"], "ans": 0},
                    {"q": "Как соединить две строки?", "opts": ["s1 + s2", "s1.add(s2)", "concat(s1,s2)", "s1 & s2"], "ans": 0},
                    {"q": "Что делает find()?", "opts": ["Ищет подстроку", "Удаляет символ", "Сортирует", "Копирует"], "ans": 0},
                    {"q": "Какой заголовок нужен для string?", "opts": ["<string>", "<iostream>", "<cstring>", "<text>"], "ans": 0},
                ],
                "practice": {
                    "desc": "Создайте строку 'Hello' и выведите её длину.",
                    "starter": '#include <iostream>\n#include <string>\nusing namespace std;\n\nint main() {\n    // Ваш код\n    return 0;\n}',
                    "solution": '#include <iostream>\n#include <string>\nusing namespace std;\n\nint main() {\n    string s = "Hello";\n    cout << s.length() << endl;\n    return 0;\n}',
                    "expected": "5",
                },
                "minigame": {
                    "type": "fill_blank",
                    "code": 'string s = "Hello";\ncout << s.___(); // 5',
                    "blank": "length",
                    "options": ["length", "count", "len", "chars"],
                },
            },
            {
                "title": "Методы строк",
                "theory": "# Методы строк\n\n```cpp\nstring s = \"Hello World\";\ncout << s.substr(0, 5); // \"Hello\"\nint pos = s.find(\"World\"); // 6\ns.replace(0, 5, \"Hi\"); // \"Hi World\"\ns.insert(2, \"!\"); // \"Hi! World\"\ns.erase(2, 1); // \"Hi World\"\n```\n\n- `stoi(s)` — строка в число\n- `to_string(n)` — число в строку",
                "video": ("ZzaPdXTrSb8", "C++ String Methods"),
                "quiz": [
                    {"q": "Что вернёт \"Hello\".substr(1, 3)?", "opts": ["\"ell\"", "\"Hel\"", "\"llo\"", "\"el\""], "ans": 0},
                    {"q": "Что вернёт find() если не найдено?", "opts": ["string::npos", "-1", "0", "null"], "ans": 0},
                    {"q": "Что делает erase(2, 3)?", "opts": ["Удаляет 3 символа с позиции 2", "Удаляет символ 2", "Очищает строку", "Удаляет до позиции 3"], "ans": 0},
                    {"q": "Как преобразовать строку в число?", "opts": ["stoi(s)", "int(s)", "toInt(s)", "parse(s)"], "ans": 0},
                    {"q": "Как число в строку?", "opts": ["to_string(n)", "str(n)", "string(n)", "n.toString()"], "ans": 0},
                ],
                "practice": {
                    "desc": "Найдите позицию 'World' в 'Hello World' и выведите.",
                    "starter": '#include <iostream>\n#include <string>\nusing namespace std;\n\nint main() {\n    string s = "Hello World";\n    // Найдите позицию\n    return 0;\n}',
                    "solution": '#include <iostream>\n#include <string>\nusing namespace std;\n\nint main() {\n    string s = "Hello World";\n    cout << s.find("World") << endl;\n    return 0;\n}',
                    "expected": "6",
                },
                "minigame": {
                    "type": "fill_blank",
                    "code": 'string s = "Hello World";\ncout << s.___(0, 5); // "Hello"',
                    "blank": "substr",
                    "options": ["substr", "slice", "sub", "cut"],
                },
            },
            {
                "title": "Ввод строк и getline",
                "theory": "# Ввод строк\n\n`cin >>` читает до пробела. `getline()` — всю строку.\n\n```cpp\nstring line;\ngetline(cin, line); // читает всю строку\n```\n\n## Сравнение:\n```cpp\nstring a = \"abc\", b = \"abd\";\nif (a == b) cout << \"равны\";\nif (a < b)  cout << \"a меньше\";\n```",
                "video": ("8jLOx1hD3_o", "C++ Input Strings"),
                "quiz": [
                    {"q": "Что прочитает cin >> s из 'Hello World'?", "opts": ["\"Hello\"", "\"Hello World\"", "\"World\"", "Ошибку"], "ans": 0},
                    {"q": "Какая функция читает всю строку?", "opts": ["getline(cin, s)", "cin.readLine()", "readline(s)", "cin.getAll()"], "ans": 0},
                    {"q": "Как сравнить строки?", "opts": ["s1 == s2", "s1.equals(s2)", "strcmp(s1,s2)", "s1 is s2"], "ans": 0},
                    {"q": "Что означает s1 < s2?", "opts": ["Лексикографическое сравнение", "Длина s1 меньше", "Ошибка", "Адреса"], "ans": 0},
                    {"q": "Как очистить строку?", "opts": ["s.clear()", "s = 0", "delete s", "s.empty()"], "ans": 0},
                ],
                "practice": {
                    "desc": "Выведите длину строки 'C++ Programming'.",
                    "starter": '#include <iostream>\n#include <string>\nusing namespace std;\n\nint main() {\n    string s = "C++ Programming";\n    return 0;\n}',
                    "solution": '#include <iostream>\n#include <string>\nusing namespace std;\n\nint main() {\n    string s = "C++ Programming";\n    cout << s.length() << endl;\n    return 0;\n}',
                    "expected": "15",
                },
                "minigame": {
                    "type": "fill_blank",
                    "code": 'string line;\n___(cin, line); // всю строку',
                    "blank": "getline",
                    "options": ["getline", "readline", "input", "read"],
                },
            },
        ],
    },
    {
        "title": "ООП: Классы и объекты",
        "icon": "🏗️",
        "lessons": [
            {
                "title": "Классы и объекты",
                "theory": "# ООП в C++\n\nКласс — шаблон для создания объектов.\n\n```cpp\nclass Car {\npublic:\n    string brand;\n    int speed;\n    void drive() {\n        cout << brand << \" едет \" << speed << \" км/ч\";\n    }\n};\n\nCar myCar;\nmyCar.brand = \"BMW\";\nmyCar.speed = 200;\nmyCar.drive();\n```",
                "video": ("ZzaPdXTrSb8", "C++ OOP"),
                "quiz": [
                    {"q": "Что такое класс?", "opts": ["Шаблон для объектов", "Переменная", "Функция", "Массив"], "ans": 0},
                    {"q": "Как создать объект класса Car?", "opts": ["Car myCar;", "new Car()", "Car = new;", "create Car"], "ans": 0},
                    {"q": "Что означает public:?", "opts": ["Доступ извне класса", "Только внутри", "Только наследники", "Константа"], "ans": 0},
                    {"q": "Как вызвать метод объекта?", "opts": ["obj.method()", "obj->method", "method(obj)", "call obj"], "ans": 0},
                    {"q": "Чем заканчивается объявление класса?", "opts": ["};", "}", "end", ";"], "ans": 0},
                ],
                "practice": {
                    "desc": "Создайте класс Dog с методом bark() выводящим 'Woof!'. Вызовите его.",
                    "starter": '#include <iostream>\nusing namespace std;\n\n// Класс Dog\n\nint main() {\n    return 0;\n}',
                    "solution": '#include <iostream>\nusing namespace std;\n\nclass Dog {\npublic:\n    void bark() { cout << "Woof!" << endl; }\n};\n\nint main() {\n    Dog d;\n    d.bark();\n    return 0;\n}',
                    "expected": "Woof!",
                },
                "minigame": {
                    "type": "fill_blank",
                    "code": '___ Car {\npublic:\n    string brand;\n};',
                    "blank": "class",
                    "options": ["class", "struct", "object", "type"],
                },
            },
            {
                "title": "Конструкторы",
                "theory": "# Конструкторы\n\nКонструктор вызывается при создании объекта.\n\n```cpp\nclass Player {\npublic:\n    string name;\n    int hp;\n    Player(string n, int h) : name(n), hp(h) {}\n};\n\nPlayer p(\"Hero\", 100);\ncout << p.hp; // 100\n```\n\n- Имя = имя класса, нет типа возврата",
                "video": ("vLnPwxZdW4Y", "C++ Constructors"),
                "quiz": [
                    {"q": "Как называется конструктор класса Box?", "opts": ["Box()", "constructor()", "init()", "create()"], "ans": 0},
                    {"q": "Когда вызывается конструктор?", "opts": ["При создании объекта", "При удалении", "Вручную", "Никогда"], "ans": 0},
                    {"q": "Есть ли у конструктора тип возврата?", "opts": ["Нет", "void", "int", "bool"], "ans": 0},
                    {"q": "Player p(\"A\", 50); — что это?", "opts": ["Создание объекта", "Вызов функции", "Массив", "Ошибка"], "ans": 0},
                    {"q": "Что такое деструктор?", "opts": ["Вызывается при удалении объекта", "Конструктор копии", "Статический метод", "Оператор"], "ans": 0},
                ],
                "practice": {
                    "desc": "Создайте класс Rectangle(w,h) с методом area(). Выведите площадь 5x3.",
                    "starter": '#include <iostream>\nusing namespace std;\n\n// Rectangle\n\nint main() {\n    return 0;\n}',
                    "solution": '#include <iostream>\nusing namespace std;\n\nclass Rectangle {\npublic:\n    int w, h;\n    Rectangle(int w, int h) : w(w), h(h) {}\n    int area() { return w * h; }\n};\n\nint main() {\n    Rectangle r(5, 3);\n    cout << r.area() << endl;\n    return 0;\n}',
                    "expected": "15",
                },
                "minigame": {
                    "type": "fill_blank",
                    "code": 'class Box {\npublic:\n    int size;\n    ___(int s) { size = s; }\n};',
                    "blank": "Box",
                    "options": ["Box", "constructor", "init", "void"],
                },
            },
            {
                "title": "Наследование",
                "theory": "# Наследование\n\n```cpp\nclass Animal {\npublic:\n    string name;\n    void eat() { cout << name << \" ест\"; }\n};\n\nclass Dog : public Animal {\npublic:\n    void bark() { cout << \"Гав!\"; }\n};\n\nDog d;\nd.name = \"Rex\";\nd.eat();  // от Animal\nd.bark(); // свой\n```\n\n- `: public Base` — наследование\n- `virtual` — для полиморфизма",
                "video": ("8jLOx1hD3_o", "C++ Inheritance"),
                "quiz": [
                    {"q": "Как наследовать от Base?", "opts": [": public Base", "extends Base", "inherits Base", "<Base>"], "ans": 0},
                    {"q": "Что наследует потомок?", "opts": ["public и protected члены", "Только методы", "Ничего", "Только поля"], "ans": 0},
                    {"q": "Может ли потомок добавлять методы?", "opts": ["Да", "Нет", "Только поля", "Только конструкторы"], "ans": 0},
                    {"q": "Что такое полиморфизм?", "opts": ["Один интерфейс, разные реализации", "Множественное наследование", "Скрытие данных", "Перегрузка"], "ans": 0},
                    {"q": "Ключевое слово для виртуального метода?", "opts": ["virtual", "abstract", "override", "poly"], "ans": 0},
                ],
                "practice": {
                    "desc": "Создайте Animal с методом speak() и Dog наследующий Animal с bark() выводящим 'Woof'. Вызовите bark().",
                    "starter": '#include <iostream>\nusing namespace std;\n\n// Animal и Dog\n\nint main() {\n    return 0;\n}',
                    "solution": '#include <iostream>\nusing namespace std;\n\nclass Animal {\npublic:\n    void speak() { cout << "..."; }\n};\n\nclass Dog : public Animal {\npublic:\n    void bark() { cout << "Woof" << endl; }\n};\n\nint main() {\n    Dog d;\n    d.bark();\n    return 0;\n}',
                    "expected": "Woof",
                },
                "minigame": {
                    "type": "fill_blank",
                    "code": 'class Dog ___ public Animal {\npublic:\n    void bark() {}\n};',
                    "blank": ":",
                    "options": [":", "extends", "->", "inherits"],
                },
            },
        ],
    },
    {
        "title": "Указатели и память",
        "icon": "📍",
        "lessons": [
            {
                "title": "Указатели",
                "theory": "# Указатели\n\nУказатель хранит адрес переменной.\n\n```cpp\nint x = 42;\nint* ptr = &x;\ncout << *ptr; // 42\n*ptr = 100;\ncout << x;    // 100\n```\n\n- `&x` — адрес\n- `*ptr` — разыменование\n- `nullptr` — нулевой указатель",
                "video": ("ZzaPdXTrSb8", "C++ Pointers"),
                "quiz": [
                    {"q": "Что хранит указатель?", "opts": ["Адрес переменной", "Значение", "Тип данных", "Имя"], "ans": 0},
                    {"q": "Что делает &?", "opts": ["Возвращает адрес", "Разыменовывает", "Складывает", "Сравнивает"], "ans": 0},
                    {"q": "Что делает *ptr?", "opts": ["Значение по адресу", "Умножает", "Создаёт указатель", "Удаляет"], "ans": 0},
                    {"q": "int* p = &x; — что такое p?", "opts": ["Указатель на x", "Копия x", "Ссылка", "Массив"], "ans": 0},
                    {"q": "Что такое nullptr?", "opts": ["Нулевой указатель", "Ноль", "Пустая строка", "Ошибка"], "ans": 0},
                ],
                "practice": {
                    "desc": "Создайте x=10, указатель на неё, измените через указатель на 20, выведите x.",
                    "starter": '#include <iostream>\nusing namespace std;\n\nint main() {\n    int x = 10;\n    // Указатель\n    return 0;\n}',
                    "solution": '#include <iostream>\nusing namespace std;\n\nint main() {\n    int x = 10;\n    int* ptr = &x;\n    *ptr = 20;\n    cout << x << endl;\n    return 0;\n}',
                    "expected": "20",
                },
                "minigame": {
                    "type": "fill_blank",
                    "code": 'int x = 5;\nint* ptr = ___x; // адрес x',
                    "blank": "&",
                    "options": ["&", "*", "@", "#"],
                },
            },
            {
                "title": "Динамическая память",
                "theory": "# new и delete\n\n```cpp\nint* p = new int(42);\ncout << *p; // 42\ndelete p;\n\nint* arr = new int[5];\narr[0] = 10;\ndelete[] arr;\n```\n\n⚠️ Каждому `new` — свой `delete`!",
                "video": ("vLnPwxZdW4Y", "C++ Dynamic Memory"),
                "quiz": [
                    {"q": "Что делает new int(5)?", "opts": ["Выделяет память со значением 5", "Массив из 5", "Переменную", "Ничего"], "ans": 0},
                    {"q": "Как освободить память?", "opts": ["delete ptr", "free(ptr)", "remove ptr", "ptr = 0"], "ans": 0},
                    {"q": "Как удалить массив?", "opts": ["delete[] arr", "delete arr", "free(arr)", "arr.clear()"], "ans": 0},
                    {"q": "Что такое утечка памяти?", "opts": ["Забыли delete", "Переполнение стека", "Ошибка компиляции", "Деление на 0"], "ans": 0},
                    {"q": "Где выделяется new?", "opts": ["В куче (heap)", "В стеке", "В регистрах", "На диске"], "ans": 0},
                ],
                "practice": {
                    "desc": "Выделите массив {10,20,30}, выведите сумму, освободите.",
                    "starter": '#include <iostream>\nusing namespace std;\n\nint main() {\n    // new массив\n    return 0;\n}',
                    "solution": '#include <iostream>\nusing namespace std;\n\nint main() {\n    int* a = new int[3]{10,20,30};\n    cout << a[0]+a[1]+a[2] << endl;\n    delete[] a;\n    return 0;\n}',
                    "expected": "60",
                },
                "minigame": {
                    "type": "fill_blank",
                    "code": 'int* p = ___ int(42);\ndelete p;',
                    "blank": "new",
                    "options": ["new", "malloc", "alloc", "create"],
                },
            },
            {
                "title": "Ссылки",
                "theory": "# Ссылки\n\nСсылка — альтернативное имя переменной.\n\n```cpp\nint x = 10;\nint& ref = x;\nref = 20;\ncout << x; // 20\n```\n\n## Передача по ссылке:\n```cpp\nvoid doubleIt(int& n) { n *= 2; }\nint val = 5;\ndoubleIt(val); // val = 10\n```",
                "video": ("8jLOx1hD3_o", "C++ References"),
                "quiz": [
                    {"q": "Что такое int& ref = x?", "opts": ["Ссылка на x", "Указатель", "Копия", "Адрес"], "ans": 0},
                    {"q": "Передача по ссылке меняет оригинал?", "opts": ["Да", "Нет", "Только массивы", "Зависит"], "ans": 0},
                    {"q": "void f(int x) — как передаётся?", "opts": ["По значению (копия)", "По ссылке", "По указателю", "Глобально"], "ans": 0},
                    {"q": "Можно ли переназначить ссылку?", "opts": ["Нет", "Да", "Один раз", "Только int"], "ans": 0},
                    {"q": "Зачем const&?", "opts": ["Эффективность без копирования", "Для изменения", "Для удаления", "Нет смысла"], "ans": 0},
                ],
                "practice": {
                    "desc": "Напишите swap(int& a, int& b). Поменяйте 5 и 10, выведите оба.",
                    "starter": '#include <iostream>\nusing namespace std;\n\n// swap\n\nint main() {\n    int a=5, b=10;\n    return 0;\n}',
                    "solution": '#include <iostream>\nusing namespace std;\n\nvoid mySwap(int& a, int& b){int t=a;a=b;b=t;}\n\nint main() {\n    int a=5, b=10;\n    mySwap(a,b);\n    cout<<a<<endl<<b<<endl;\n    return 0;\n}',
                    "expected": "10\n5",
                },
                "minigame": {
                    "type": "fill_blank",
                    "code": 'void doubleIt(int___ n) {\n    n *= 2;\n}',
                    "blank": "&",
                    "options": ["&", "*", "**", ""],
                },
            },
        ],
    },
]

# ============ GENERATE XML ============
def build_xml():
    xml = '<?xml version="1.0" encoding="utf-8"?>\n'
    xml += '<Language id="cpp" name="C++" icon="Cpp" color="#00599C">'
    
    for ch_idx, ch in enumerate(CHAPTERS):
        ch_id = f"cpp_m{ch_idx:02d}"
        xml += f'<Chapter id="{ch_id}" title="{esc(ch["title"])}" icon="{ch["icon"]}" xpReward="100">'
        
        for ls_idx, ls in enumerate(ch["lessons"]):
            ls_id = f"cpp_m{ch_idx:02d}_t{ls_idx:02d}_l{ls_idx:02d}"
            xml += f'<Lesson id="{ls_id}" title="{esc(ls["title"])}">'
            
            # Theory
            xml += f'<Theory><![CDATA[{ls["theory"]}]]></Theory>'
            
            # Video
            yt = ls["video"]
            xml += f'<YouTubeVideo id="{esc(yt[0])}" title="{esc(yt[1])}"/>'
            
            # Quiz (5 questions, 4 options each)
            xml += '<Quiz xpReward="80" timeLimit="300">'
            for q in ls["quiz"]:
                xml += '<Question type="multiple_choice">'
                xml += f'<Text>{esc(q["q"])}</Text>'
                xml += '<Options>'
                for oi, opt in enumerate(q["opts"]):
                    c = "true" if oi == q["ans"] else "false"
                    xml += f'<Option correct="{c}">{esc(opt)}</Option>'
                xml += '</Options>'
                xml += f'<Explanation>Правильный ответ: {esc(q["opts"][q["ans"]])}</Explanation>'
                xml += '</Question>'
            xml += '</Quiz>'
            
            # Practice
            p = ls["practice"]
            xml += '<Practice xpReward="60" timeLimit="600">'
            xml += f'<Title>{esc("Практика: " + ls["title"])}</Title>'
            xml += f'<Description>{esc(p["desc"])}</Description>'
            xml += f'<StarterCode>{esc(p["starter"])}</StarterCode>'
            xml += f'<ExpectedOutput>{esc(p["expected"])}</ExpectedOutput>'
            xml += f'<Solution>{esc(p["solution"])}</Solution>'
            xml += '<Hints><Hint>Используйте знания из теории</Hint></Hints>'
            xml += '</Practice>'
            
            # MiniGame (fill-in-the-blank)
            mg = ls["minigame"]
            xml += '<MiniGame type="fill_blank">'
            xml += f'<Code>{esc(mg["code"])}</Code>'
            xml += f'<Blank>{esc(mg["blank"])}</Blank>'
            xml += '<Options>'
            for opt in mg["options"]:
                xml += f'<Option>{esc(opt)}</Option>'
            xml += '</Options>'
            xml += '</MiniGame>'
            
            xml += '</Lesson>'
        xml += '</Chapter>'
    xml += '</Language>'
    
    with open(OUTPUT, 'w', encoding='utf-8-sig') as f:
        f.write(xml)
    
    total = sum(len(ch["lessons"]) for ch in CHAPTERS)
    print(f"C++ generated: {len(CHAPTERS)} chapters, {total} lessons")
    print(f"Each lesson: Theory + Video + 5 Quiz + Practice + MiniGame")
    print(f"Output: {OUTPUT}")

if __name__ == "__main__":
    build_xml()
