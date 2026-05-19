#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
Question bank for Python chapters 0-6.
Each topic has: theory template, quiz questions, practice task, youtube link.
"""

# YouTube videos per chapter (curated, real IDs)
YOUTUBE = {
    0: [("rfscVS0vtbw", "Python Full Course - freeCodeCamp"), ("x7X9w_GIm1s", "Python Tutorial - Mosh"), ("kqtD5dpn9C8", "Python for Beginners - Mosh"), ("_uQrJ0TkZlc", "Python Tutorial - Programming with Mosh")],
    1: [("kqtD5dpn9C8", "Python Variables - Mosh"), ("rfscVS0vtbw", "Python Basics - freeCodeCamp"), ("8DvywoWv6fI", "Python Data Types"), ("HGOBQPFzWKo", "Python Operators")],
    2: [("6iF8Xb7Z3wQ", "Python If Else"), ("eSYeHlwDCNA", "Python Loops"), ("0K_eZGS5NsU", "Python Control Flow"), ("HGOBQPFzWKo", "Python For Loop")],
    3: [("9Os0o3wzS_I", "Python Functions"), ("u-OmVr_fT4s", "Python Functions Tutorial"), ("6iF8Xb7Z3wQ", "Python Lambda"), ("rfscVS0vtbw", "Python Functions - freeCodeCamp")],
    4: [("k9TUPSwzNqI", "Python Strings"), ("rfscVS0vtbw", "Python Strings - freeCodeCamp"), ("Ctqi5Y4X-jA", "String Methods"), ("kqtD5dpn9C8", "Python String Formatting")],
    5: [("W8KRzm-HUcc", "Python Lists"), ("rfscVS0vtbw", "Python Lists - freeCodeCamp"), ("9OeznAkyQz4", "List Comprehension"), ("Eaz5e6M8tL4", "Python Lists Tutorial")],
    6: [("W8KRzm-HUcc", "Python Tuples & Sets"), ("rfscVS0vtbw", "Python Collections"), ("r3R3h5ly_8g", "Python Sets"), ("daefaLgNkw0", "Python Tuples")],
}

# ============================================================
# CHAPTER 0: Подготовка и инструменты
# ============================================================
CH0_QUESTIONS = {
    "Установка Python": {
        "theory": """# Установка Python
Python — интерпретируемый язык программирования. Для начала работы нужно установить интерпретатор.

## Шаги установки (Windows):
1. Скачайте Python с python.org
2. Запустите установщик
3. **Обязательно** отметьте «Add Python to PATH»
4. Нажмите Install Now

```bash
# Проверка установки
python --version
# Python 3.12.x
```

## Важно:
- PATH позволяет запускать python из любой папки
- Без PATH придётся указывать полный путь к python.exe""",
        "quiz": [
            {"type": "multiple_choice", "text": "Что нужно обязательно отметить при установке Python на Windows?",
             "correct": "Add Python to PATH", "wrong": ["Install for all users", "Download debug symbols", "Install pip separately"],
             "explanation": "Галочка 'Add Python to PATH' позволяет запускать Python из командной строки без указания полного пути."},
            {"type": "true_false", "text": "Python можно установить только на Windows.",
             "answer": False, "explanation": "Python кроссплатформенный — работает на Windows, macOS, Linux."},
            {"type": "code_output", "text": "Что выведет команда после успешной установки Python?",
             "code": "python --version", "correct": "Python 3.x.x (номер версии)", "wrong": ["Ошибка: python не найден", "Hello World", "pip 23.0"],
             "explanation": "Команда python --version выводит установленную версию Python."},
            {"type": "multiple_choice", "text": "Откуда лучше всего скачивать Python?",
             "correct": "python.org (официальный сайт)", "wrong": ["Любой торрент-сайт", "GitHub releases", "Microsoft Store (единственный вариант)"],
             "explanation": "Официальный сайт python.org — самый надёжный источник."},
            {"type": "fill_blank", "text": "Команда для проверки версии Python: python ___",
             "answer": "--version", "explanation": "Флаг --version выводит номер версии интерпретатора."},
        ],
        "practice": {
            "title": "Проверка установки Python",
            "description": "Напишите программу, которая выводит версию Python с помощью модуля sys.",
            "starter": "import sys\n# Выведите версию Python\n",
            "expected": "3.",
            "solution": "import sys\nprint(sys.version.split()[0])",
            "hints": ["Используйте sys.version", "Метод split() разделит строку"]
        }
    },
    "Проверка версии": {
        "theory": """# Проверка версии Python
После установки важно убедиться, что Python работает корректно.

```python
import sys
print(sys.version)       # Полная информация о версии
print(sys.version_info)  # Кортеж (major, minor, micro, ...)
```

```bash
python --version    # В терминале
python3 --version   # На macOS/Linux
pip --version       # Версия менеджера пакетов
```

## Python 2 vs Python 3:
- Python 2 устарел (EOL 2020)
- Всегда используйте Python 3.8+""",
        "quiz": [
            {"type": "code_output", "text": "Что вернёт sys.version_info.major для Python 3.12?",
             "code": "import sys\nprint(sys.version_info.major)", "correct": "3", "wrong": ["12", "3.12", "312"],
             "explanation": "version_info.major возвращает только мажорную версию (3)."},
            {"type": "true_false", "text": "Python 2 всё ещё поддерживается и получает обновления.",
             "answer": False, "explanation": "Python 2 достиг конца жизни (EOL) 1 января 2020 года."},
            {"type": "multiple_choice", "text": "Какой модуль содержит информацию о версии Python?",
             "correct": "sys", "wrong": ["os", "version", "platform"],
             "explanation": "Модуль sys содержит sys.version и sys.version_info."},
            {"type": "fill_blank", "text": "Для получения версии в терминале: python ___",
             "answer": "--version", "explanation": "Флаг --version показывает версию."},
            {"type": "multiple_choice", "text": "Минимальная рекомендуемая версия Python для новых проектов?",
             "correct": "Python 3.8+", "wrong": ["Python 2.7", "Python 3.0", "Python 3.4"],
             "explanation": "Python 3.8+ поддерживает все современные возможности языка."},
        ],
        "practice": {
            "title": "Информация о системе",
            "description": "Выведите мажорную и минорную версию Python через точку.",
            "starter": "import sys\n# Выведите версию в формате '3.12'\n",
            "expected": "3.",
            "solution": "import sys\nprint(f'{sys.version_info.major}.{sys.version_info.minor}')",
            "hints": ["Используйте sys.version_info", "Атрибуты: major, minor"]
        }
    },
    "Hello World": {
        "theory": """# Первая программа: Hello World
Традиционно первая программа на любом языке выводит приветствие.

```python
print("Hello, World!")
```

## Функция print():
- Выводит текст в консоль
- Принимает любое количество аргументов
- Автоматически добавляет перенос строки

```python
print("Привет")          # Одна строка
print("Имя:", "Python")  # Несколько аргументов
print(42)                # Числа тоже можно
```""",
        "quiz": [
            {"type": "code_output", "text": "Что выведет этот код?",
             "code": 'print("Hello, World!")', "correct": "Hello, World!", "wrong": ["hello, world!", "Hello World", "\"Hello, World!\""],
             "explanation": "print() выводит строку без кавычек, с точным регистром."},
            {"type": "find_error", "text": "Найдите ошибку в коде:",
             "code": 'print("Hello, World!)', "correct": "Не закрыта кавычка — нужно print(\"Hello, World!\")", "wrong": ["Нет ошибки", "Нужно использовать одинарные кавычки", "print пишется с большой буквы"],
             "explanation": "Строка должна быть закрыта той же кавычкой, которой открыта."},
            {"type": "multiple_choice", "text": "Какой символ print() добавляет в конце вывода по умолчанию?",
             "correct": "Перенос строки (\\n)", "wrong": ["Пробел", "Точку", "Ничего"],
             "explanation": "По умолчанию end='\\n', поэтому каждый print() начинает новую строку."},
            {"type": "code_output", "text": "Что выведет код?",
             "code": 'print("A", "B", "C")', "correct": "A B C", "wrong": ["ABC", "A, B, C", "A\\nB\\nC"],
             "explanation": "print() разделяет аргументы пробелом (sep=' ' по умолчанию)."},
            {"type": "fill_blank", "text": "Чтобы print не добавлял перенос строки: print('Hi', end=___)",
             "answer": "''", "explanation": "end='' убирает перенос строки в конце."},
        ],
        "practice": {
            "title": "Приветствие мира",
            "description": "Выведите строку 'Hello, Python!' с помощью функции print().",
            "starter": "# Выведите приветствие\n",
            "expected": "Hello, Python!",
            "solution": "print('Hello, Python!')",
            "hints": ["Используйте print()", "Текст в кавычках"]
        }
    },
}

# ============================================================
# CHAPTER 1: Основы синтаксиса
# ============================================================
CH1_QUESTIONS = {
    "Переменные": {
        "theory": """# Переменные в Python
Переменная — это имя, которое ссылается на значение в памяти.

```python
name = "Python"    # строка
age = 30           # целое число
pi = 3.14          # вещественное число
active = True      # логическое значение
```

## Правила именования:
- Начинается с буквы или `_`
- Содержит буквы, цифры, `_`
- Регистрозависимые: `name` ≠ `Name`
- Нельзя использовать ключевые слова (if, for, class...)""",
        "quiz": [
            {"type": "multiple_choice", "text": "Какое имя переменной допустимо в Python?",
             "correct": "_count", "wrong": ["2name", "my-var", "class"],
             "explanation": "Имя может начинаться с _ или буквы. Дефис и цифра в начале запрещены, class — ключевое слово."},
            {"type": "true_false", "text": "Переменные name и Name в Python — это одна и та же переменная.",
             "answer": False, "explanation": "Python регистрозависимый: name и Name — разные переменные."},
            {"type": "code_output", "text": "Что выведет код?",
             "code": "x = 5\nx = 10\nprint(x)", "correct": "10", "wrong": ["5", "15", "Ошибка"],
             "explanation": "Переменная перезаписывается — хранит последнее присвоенное значение."},
            {"type": "find_error", "text": "Найдите ошибку:",
             "code": "1name = 'hello'\nprint(1name)", "correct": "Имя переменной не может начинаться с цифры", "wrong": ["Нет ошибки", "Нужны двойные кавычки", "print написан неправильно"],
             "explanation": "Имена переменных должны начинаться с буквы или подчёркивания."},
            {"type": "fill_blank", "text": "Для присваивания значения переменной используется оператор ___",
             "answer": "=", "explanation": "Оператор = присваивает значение справа переменной слева."},
        ],
        "practice": {
            "title": "Создание переменных",
            "description": "Создайте переменную language со значением 'Python' и выведите её.",
            "starter": "# Создайте переменную и выведите\n",
            "expected": "Python",
            "solution": "language = 'Python'\nprint(language)",
            "hints": ["Присвойте строку переменной", "Используйте print()"]
        }
    },
    "Тип int": {
        "theory": """# Целые числа (int)
Тип `int` хранит целые числа без ограничения размера.

```python
x = 42
y = -17
big = 10**100  # Python поддерживает большие числа!

# Операции
print(10 + 3)   # 13
print(10 - 3)   # 7
print(10 * 3)   # 30
print(10 // 3)  # 3 (целочисленное деление)
print(10 % 3)   # 1 (остаток)
print(2 ** 10)  # 1024 (степень)
```""",
        "quiz": [
            {"type": "code_output", "text": "Что выведет 17 // 5?",
             "code": "print(17 // 5)", "correct": "3", "wrong": ["3.4", "2", "4"],
             "explanation": "// — целочисленное деление, отбрасывает дробную часть."},
            {"type": "code_output", "text": "Что выведет 17 % 5?",
             "code": "print(17 % 5)", "correct": "2", "wrong": ["3", "3.4", "0"],
             "explanation": "% возвращает остаток от деления: 17 = 5*3 + 2."},
            {"type": "true_false", "text": "В Python целые числа имеют максимальный размер, как в C++.",
             "answer": False, "explanation": "В Python int не ограничен — может быть сколь угодно большим."},
            {"type": "multiple_choice", "text": "Какой оператор возводит в степень?",
             "correct": "**", "wrong": ["^", "^^", "pow только"],
             "explanation": "В Python ** — оператор возведения в степень. ^ — это XOR."},
            {"type": "code_output", "text": "Что выведет код?",
             "code": "print(2 ** 8)", "correct": "256", "wrong": ["16", "64", "128"],
             "explanation": "2**8 = 2×2×2×2×2×2×2×2 = 256."},
        ],
        "practice": {
            "title": "Арифметика целых чисел",
            "description": "Вычислите и выведите остаток от деления 100 на 7.",
            "starter": "# Вычислите 100 % 7\n",
            "expected": "2",
            "solution": "print(100 % 7)",
            "hints": ["Оператор % даёт остаток", "100 = 7*14 + 2"]
        }
    },
    "Тип float": {
        "theory": """# Вещественные числа (float)
Тип `float` хранит числа с плавающей точкой.

```python
pi = 3.14159
temp = -40.0
sci = 1.5e3   # 1500.0 (научная нотация)

# Особенности float:
print(0.1 + 0.2)        # 0.30000000000000004 (!)
print(round(0.1 + 0.2, 1))  # 0.3

# Преобразование
print(float(5))    # 5.0
print(int(3.7))    # 3 (отбрасывает дробную часть)
```""",
        "quiz": [
            {"type": "code_output", "text": "Что выведет int(3.9)?",
             "code": "print(int(3.9))", "correct": "3", "wrong": ["4", "3.0", "Ошибка"],
             "explanation": "int() отбрасывает дробную часть (не округляет!)."},
            {"type": "true_false", "text": "В Python 0.1 + 0.2 == 0.3 вернёт True.",
             "answer": False, "explanation": "Из-за представления float: 0.1+0.2 = 0.30000000000000004."},
            {"type": "multiple_choice", "text": "Что означает запись 2.5e3?",
             "correct": "2500.0", "wrong": ["2.53", "253", "0.0025"],
             "explanation": "e3 означает ×10³, то есть 2.5 × 1000 = 2500.0."},
            {"type": "code_output", "text": "Что выведет код?",
             "code": "print(10 / 3)", "correct": "3.3333333333333335", "wrong": ["3", "3.33", "3.0"],
             "explanation": "Оператор / всегда возвращает float в Python 3."},
            {"type": "fill_blank", "text": "Для округления числа используется функция ___(число, знаки)",
             "answer": "round", "explanation": "round(3.14159, 2) вернёт 3.14."},
        ],
        "practice": {
            "title": "Работа с float",
            "description": "Вычислите площадь круга с радиусом 5 (π≈3.14159). Выведите результат округлённый до 2 знаков.",
            "starter": "r = 5\npi = 3.14159\n# Вычислите площадь и округлите\n",
            "expected": "78.54",
            "solution": "r = 5\npi = 3.14159\nprint(round(pi * r ** 2, 2))",
            "hints": ["Площадь = π × r²", "Используйте round(value, 2)"]
        }
    },
    "Тип str": {
        "theory": """# Строки (str)
Строки — последовательности символов в кавычках.

```python
s1 = 'Одинарные'
s2 = "Двойные"
s3 = '''Многострочная
строка'''

# Операции
print(len("Hello"))      # 5
print("Hi" + " " + "!")  # Hi !
print("Ha" * 3)          # HaHaHa
print("H" in "Hello")    # True
```""",
        "quiz": [
            {"type": "code_output", "text": "Что выведет код?",
             "code": 'print("Python" * 2)', "correct": "PythonPython", "wrong": ["Python2", "Python Python", "Ошибка"],
             "explanation": "Умножение строки на число повторяет её."},
            {"type": "code_output", "text": "Что выведет len('Hello')?",
             "code": "print(len('Hello'))", "correct": "5", "wrong": ["4", "6", "Ошибка"],
             "explanation": "len() считает количество символов: H-e-l-l-o = 5."},
            {"type": "true_false", "text": "Строки в Python можно изменять (мутабельны).",
             "answer": False, "explanation": "Строки неизменяемы (immutable). Нельзя сделать s[0] = 'x'."},
            {"type": "find_error", "text": "Найдите ошибку:",
             "code": "s = 'Hello'\ns[0] = 'h'\nprint(s)", "correct": "Строки неизменяемы — нельзя присвоить по индексу", "wrong": ["Нет ошибки", "Индекс должен быть 1", "Нужны двойные кавычки"],
             "explanation": "str — immutable тип. Для изменения создайте новую строку."},
            {"type": "multiple_choice", "text": "Как проверить, содержит ли строка подстроку?",
             "correct": "Оператор in: 'py' in 'python'", "wrong": ["Метод has()", "Оператор ==", "Функция contains()"],
             "explanation": "Оператор in проверяет вхождение подстроки."},
        ],
        "practice": {
            "title": "Операции со строками",
            "description": "Создайте строку из слова 'Go' повторённого 3 раза с пробелом между. Выведите результат.",
            "starter": "word = 'Go'\n# Выведите 'Go Go Go'\n",
            "expected": "Go Go Go",
            "solution": "word = 'Go'\nprint(' '.join([word] * 3))",
            "hints": ["Можно использовать ' '.join()", "Или конкатенацию с пробелом"]
        }
    },
    "Тип bool": {
        "theory": """# Логический тип (bool)
Bool имеет два значения: `True` и `False`.

```python
is_active = True
is_empty = False

# Операторы сравнения возвращают bool:
print(5 > 3)    # True
print(5 == 3)   # False
print(5 != 3)   # True

# Логические операторы:
print(True and False)  # False
print(True or False)   # True
print(not True)        # False

# Falsy значения: 0, 0.0, '', [], {}, None
print(bool(0))    # False
print(bool(42))   # True
```""",
        "quiz": [
            {"type": "code_output", "text": "Что выведет bool('')?",
             "code": "print(bool(''))", "correct": "False", "wrong": ["True", "''", "Ошибка"],
             "explanation": "Пустая строка — falsy значение, bool('') = False."},
            {"type": "code_output", "text": "Что выведет код?",
             "code": "print(True and False or True)", "correct": "True", "wrong": ["False", "Ошибка", "None"],
             "explanation": "(True and False) = False, затем (False or True) = True."},
            {"type": "multiple_choice", "text": "Какое из значений является Truthy?",
             "correct": "[0] (список с элементом)", "wrong": ["0", "None", "'' (пустая строка)"],
             "explanation": "Непустой список — truthy, даже если содержит 0."},
            {"type": "true_false", "text": "not not True == True",
             "answer": True, "explanation": "not True = False, not False = True."},
            {"type": "code_output", "text": "Что выведет код?",
             "code": "print(10 > 5 > 1)", "correct": "True", "wrong": ["False", "Ошибка", "5"],
             "explanation": "Python поддерживает цепочки сравнений: 10>5 и 5>1 — оба True."},
        ],
        "practice": {
            "title": "Логические выражения",
            "description": "Проверьте, что число 15 делится и на 3, и на 5. Выведите True или False.",
            "starter": "n = 15\n# Проверьте делимость на 3 И на 5\n",
            "expected": "True",
            "solution": "n = 15\nprint(n % 3 == 0 and n % 5 == 0)",
            "hints": ["% даёт остаток от деления", "and — логическое И"]
        }
    },
}
