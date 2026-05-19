#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
Generate Python lessons XML with REAL content.
Structure per lesson: Theory + Video + Quiz(5) + Practice + MiniGame(fill-blank)
"""
import html

OUTPUT = r"C:\Projects\Hi Script!\Debug\Content\lessons_python.xml"

def esc(t): return html.escape(str(t), quote=True)

CHAPTERS = [
    {
        "title": "Введение в Python",
        "icon": "🐍",
        "lessons": [
            {
                "title": "Hello World и print",
                "theory": "# Первая программа\n\n```python\nprint(\"Hello, World!\")\n```\n\n- `print()` — выводит текст на экран\n- Строки заключаются в кавычки `\"\"` или `''`\n- Python не требует точки с запятой\n- Отступы важны!",
                "video": ("rfscVS0vtbw", "Python Full Course"),
                "quiz": [
                    {"q": "Как вывести текст в Python?", "opts": ["print()", "cout <<", "echo", "console.log()"], "ans": 0},
                    {"q": "Нужна ли точка с запятой в конце строки?", "opts": ["Нет", "Да", "Иногда", "Только в циклах"], "ans": 0},
                    {"q": "Что выведет print(2 + 3)?", "opts": ["5", "2 + 3", "23", "Ошибку"], "ans": 0},
                    {"q": "Какие кавычки допустимы для строк?", "opts": ["Одинарные и двойные", "Только двойные", "Только одинарные", "Обратные"], "ans": 0},
                    {"q": "Что важно для блоков кода в Python?", "opts": ["Отступы", "Скобки {}", "begin/end", "Точки с запятой"], "ans": 0},
                ],
                "practice": {
                    "desc": "Выведите 'Hello, Python!' на экран.",
                    "starter": "# Ваш код здесь\n",
                    "solution": "print(\"Hello, Python!\")",
                    "expected": "Hello, Python!",
                },
                "minigame": {
                    "type": "fill_blank",
                    "code": "___('Hello, World!')",
                    "blank": "print",
                    "options": ["print", "echo", "cout", "puts"],
                },
            },
            {
                "title": "Переменные и типы",
                "theory": "# Переменные\n\nВ Python не нужно указывать тип — он определяется автоматически.\n\n```python\nname = \"Alice\"   # str\nage = 25         # int\npi = 3.14        # float\nactive = True    # bool\n```\n\n- `type(x)` — узнать тип\n- Имена: буквы, цифры, `_` (не начинать с цифры)",
                "video": ("_uQrJ0TkZlc", "Python Variables"),
                "quiz": [
                    {"q": "Нужно ли объявлять тип переменной?", "opts": ["Нет", "Да", "Только для int", "Только для str"], "ans": 0},
                    {"q": "Какой тип у 3.14?", "opts": ["float", "int", "double", "decimal"], "ans": 0},
                    {"q": "Как узнать тип переменной?", "opts": ["type(x)", "typeof(x)", "x.type", "gettype(x)"], "ans": 0},
                    {"q": "Какой тип у True?", "opts": ["bool", "int", "str", "boolean"], "ans": 0},
                    {"q": "Допустимое имя переменной?", "opts": ["my_var", "2var", "my-var", "class"], "ans": 0},
                ],
                "practice": {
                    "desc": "Создайте переменную age = 20 и выведите её.",
                    "starter": "# Создайте переменную и выведите\n",
                    "solution": "age = 20\nprint(age)",
                    "expected": "20",
                },
                "minigame": {
                    "type": "fill_blank",
                    "code": "x = 42\nprint(___(x)) # <class 'int'>",
                    "blank": "type",
                    "options": ["type", "typeof", "class", "kind"],
                },
            },
            {
                "title": "Арифметика",
                "theory": "# Операции\n\n```python\na, b = 20, 3\nprint(a + b)   # 23\nprint(a - b)   # 17\nprint(a * b)   # 60\nprint(a / b)   # 6.666...\nprint(a // b)  # 6 (целочисленное)\nprint(a % b)   # 2 (остаток)\nprint(a ** b)  # 8000 (степень)\n```",
                "video": ("kqtD5dpn9C8", "Python Operators"),
                "quiz": [
                    {"q": "Что делает //?", "opts": ["Целочисленное деление", "Обычное деление", "Остаток", "Степень"], "ans": 0},
                    {"q": "Что делает **?", "opts": ["Возведение в степень", "Умножение", "Корень", "Деление"], "ans": 0},
                    {"q": "Результат 7 / 2?", "opts": ["3.5", "3", "4", "3.0"], "ans": 0},
                    {"q": "Результат 7 // 2?", "opts": ["3", "3.5", "4", "3.0"], "ans": 0},
                    {"q": "Результат 10 % 3?", "opts": ["1", "3", "0", "3.33"], "ans": 0},
                ],
                "practice": {
                    "desc": "Выведите результат 2 в степени 10.",
                    "starter": "# Степень\n",
                    "solution": "print(2 ** 10)",
                    "expected": "1024",
                },
                "minigame": {
                    "type": "fill_blank",
                    "code": "print(10 ___ 3)  # 1 (остаток)",
                    "blank": "%",
                    "options": ["%", "//", "/", "**"],
                },
            },
        ],
    },
    {
        "title": "Управление потоком",
        "icon": "🔀",
        "lessons": [
            {
                "title": "Условия if-elif-else",
                "theory": "# Условия\n\n```python\nage = 18\n\nif age >= 18:\n    print(\"Взрослый\")\nelif age >= 14:\n    print(\"Подросток\")\nelse:\n    print(\"Ребёнок\")\n```\n\n- Двоеточие `:` после условия\n- Отступ 4 пробела для блока\n- `elif` вместо `else if`",
                "video": ("x7X9w_GIm1s", "Python If Else"),
                "quiz": [
                    {"q": "Как пишется 'иначе если' в Python?", "opts": ["elif", "else if", "elseif", "elsif"], "ans": 0},
                    {"q": "Что ставится после условия?", "opts": ["Двоеточие :", "Скобки {}", "then", "Ничего"], "ans": 0},
                    {"q": "Сколько пробелов в отступе?", "opts": ["4", "2", "1", "8"], "ans": 0},
                    {"q": "Результат: 10 == 10?", "opts": ["True", "False", "1", "Ошибка"], "ans": 0},
                    {"q": "Логическое И в Python?", "opts": ["and", "&&", "AND", "&"], "ans": 0},
                ],
                "practice": {
                    "desc": "Проверьте число 15: если делится на 3 — выведите 'Fizz'.",
                    "starter": "n = 15\n# Проверка\n",
                    "solution": "n = 15\nif n % 3 == 0:\n    print(\"Fizz\")",
                    "expected": "Fizz",
                },
                "minigame": {
                    "type": "fill_blank",
                    "code": "if x > 0:\n    print('positive')\n___:\n    print('negative')",
                    "blank": "else",
                    "options": ["else", "elif", "otherwise", "default"],
                },
            },
            {
                "title": "Цикл for",
                "theory": "# Цикл for\n\n```python\nfor i in range(5):\n    print(i)  # 0 1 2 3 4\n\nfor ch in \"Hello\":\n    print(ch)  # H e l l o\n\nfor item in [10, 20, 30]:\n    print(item)\n```\n\n- `range(n)` — от 0 до n-1\n- `range(a, b)` — от a до b-1\n- `range(a, b, step)` — с шагом",
                "video": ("9Os0o3wzS_I", "Python For Loop"),
                "quiz": [
                    {"q": "Что выведет range(3)?", "opts": ["0, 1, 2", "1, 2, 3", "0, 1, 2, 3", "3"], "ans": 0},
                    {"q": "Как перебрать символы строки?", "opts": ["for ch in s:", "for i in len(s):", "foreach s:", "s.each()"], "ans": 0},
                    {"q": "range(2, 5) даёт?", "opts": ["2, 3, 4", "2, 3, 4, 5", "3, 4, 5", "2, 5"], "ans": 0},
                    {"q": "Как сделать шаг 2?", "opts": ["range(0, 10, 2)", "range(0, 10, step=2)", "range(0, 10).step(2)", "for i+=2"], "ans": 0},
                    {"q": "Что делает break?", "opts": ["Прерывает цикл", "Пропускает итерацию", "Завершает программу", "Ничего"], "ans": 0},
                ],
                "practice": {
                    "desc": "Выведите сумму чисел от 1 до 10.",
                    "starter": "# Сумма 1..10\n",
                    "solution": "s = 0\nfor i in range(1, 11):\n    s += i\nprint(s)",
                    "expected": "55",
                },
                "minigame": {
                    "type": "fill_blank",
                    "code": "for i in ___(5):\n    print(i)",
                    "blank": "range",
                    "options": ["range", "count", "seq", "iter"],
                },
            },
            {
                "title": "Цикл while",
                "theory": "# Цикл while\n\n```python\nn = 5\nwhile n > 0:\n    print(n)\n    n -= 1\n# 5 4 3 2 1\n```\n\n- `break` — выход из цикла\n- `continue` — пропуск итерации\n- `while True:` — бесконечный цикл (нужен break)",
                "video": ("eWRfhZUzrAc", "Python While"),
                "quiz": [
                    {"q": "Когда while завершается?", "opts": ["Когда условие False", "После 10 раз", "Никогда", "Когда n=0"], "ans": 0},
                    {"q": "Что делает continue?", "opts": ["Пропускает итерацию", "Прерывает цикл", "Завершает программу", "Ничего"], "ans": 0},
                    {"q": "while True: — что это?", "opts": ["Бесконечный цикл", "Ошибка", "Один раз", "Условие"], "ans": 0},
                    {"q": "n = 0; while n: print(n) — сколько раз?", "opts": ["0 раз", "1 раз", "Бесконечно", "Ошибка"], "ans": 0},
                    {"q": "Как выйти из бесконечного цикла?", "opts": ["break", "exit", "stop", "return"], "ans": 0},
                ],
                "practice": {
                    "desc": "Используя while, выведите числа от 5 до 1.",
                    "starter": "n = 5\n# while\n",
                    "solution": "n = 5\nwhile n > 0:\n    print(n)\n    n -= 1",
                    "expected": "5\n4\n3\n2\n1",
                },
                "minigame": {
                    "type": "fill_blank",
                    "code": "n = 10\nwhile n ___ 0:\n    print(n)\n    n -= 1",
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
                "title": "Определение функций",
                "theory": "# Функции\n\n```python\ndef greet(name):\n    return f\"Hello, {name}!\"\n\nprint(greet(\"Alice\"))  # Hello, Alice!\n```\n\n- `def` — ключевое слово\n- `return` — возвращает значение\n- Без return функция возвращает `None`\n- Параметры по умолчанию: `def f(x=10):`",
                "video": ("9Os0o3wzS_I", "Python Functions"),
                "quiz": [
                    {"q": "Ключевое слово для функции?", "opts": ["def", "function", "func", "fn"], "ans": 0},
                    {"q": "Что возвращает функция без return?", "opts": ["None", "0", "\"\"", "Ошибку"], "ans": 0},
                    {"q": "def add(a, b=5): — что такое b=5?", "opts": ["Значение по умолчанию", "Присваивание", "Сравнение", "Ошибка"], "ans": 0},
                    {"q": "Как вызвать функцию f?", "opts": ["f()", "call f", "f", "run f()"], "ans": 0},
                    {"q": "Что такое *args?", "opts": ["Произвольное число аргументов", "Указатель", "Умножение", "Комментарий"], "ans": 0},
                ],
                "practice": {
                    "desc": "Напишите функцию factorial(n) и выведите factorial(5).",
                    "starter": "# Функция factorial\n",
                    "solution": "def factorial(n):\n    if n <= 1:\n        return 1\n    return n * factorial(n - 1)\n\nprint(factorial(5))",
                    "expected": "120",
                },
                "minigame": {
                    "type": "fill_blank",
                    "code": "___ add(a, b):\n    return a + b",
                    "blank": "def",
                    "options": ["def", "function", "func", "fn"],
                },
            },
        ],
    },
    {
        "title": "Списки и кортежи",
        "icon": "📋",
        "lessons": [
            {
                "title": "Списки",
                "theory": "# Списки (list)\n\n```python\nnums = [10, 20, 30, 40]\nprint(nums[0])   # 10\nprint(len(nums)) # 4\n\nnums.append(50)  # добавить\nnums.pop()       # удалить последний\nnums.sort()      # сортировка\n```\n\n- Индексация с 0\n- Срезы: `nums[1:3]` → [20, 30]\n- Отрицательные индексы: `nums[-1]` → последний",
                "video": ("W8KRzm-HUcc", "Python Lists"),
                "quiz": [
                    {"q": "Как добавить элемент в список?", "opts": ["append()", "add()", "push()", "insert()"], "ans": 0},
                    {"q": "Что вернёт nums[-1]?", "opts": ["Последний элемент", "Первый", "Ошибку", "-1"], "ans": 0},
                    {"q": "Как узнать длину списка?", "opts": ["len(lst)", "lst.length", "lst.size()", "count(lst)"], "ans": 0},
                    {"q": "Что делает pop()?", "opts": ["Удаляет последний", "Добавляет", "Сортирует", "Очищает"], "ans": 0},
                    {"q": "[1,2,3][1:3] вернёт?", "opts": ["[2, 3]", "[1, 2]", "[1, 2, 3]", "[2]"], "ans": 0},
                ],
                "practice": {
                    "desc": "Найдите максимум в списке [10, 30, 40, 60, 20] и выведите.",
                    "starter": "nums = [10, 30, 40, 60, 20]\n# Максимум\n",
                    "solution": "nums = [10, 30, 40, 60, 20]\nprint(max(nums))",
                    "expected": "60",
                },
                "minigame": {
                    "type": "fill_blank",
                    "code": "nums = [1, 2, 3]\nnums.___(4)\nprint(nums)  # [1, 2, 3, 4]",
                    "blank": "append",
                    "options": ["append", "add", "push", "insert"],
                },
            },
        ],
    },
    {
        "title": "Строки",
        "icon": "🧵",
        "lessons": [
            {
                "title": "Методы строк",
                "theory": "# Строки\n\n```python\ns = \"Hello World\"\nprint(s.upper())      # HELLO WORLD\nprint(s.lower())      # hello world\nprint(s.split())      # ['Hello', 'World']\nprint(s.replace('H', 'J'))  # Jello World\nprint(len(s))         # 11\nprint(s[0:5])         # Hello\n```\n\n- f-строки: `f\"Name: {name}\"`\n- Строки неизменяемы",
                "video": ("rfscVS0vtbw", "Python Strings"),
                "quiz": [
                    {"q": "Как перевести в верхний регистр?", "opts": ["s.upper()", "s.toUpper()", "upper(s)", "s.UP"], "ans": 0},
                    {"q": "Что делает split()?", "opts": ["Разбивает на список", "Соединяет", "Удаляет пробелы", "Копирует"], "ans": 0},
                    {"q": "Строки изменяемы?", "opts": ["Нет", "Да", "Только через append", "Зависит"], "ans": 0},
                    {"q": "Что такое f-строка?", "opts": ["Форматированная строка", "Файловая строка", "Функция", "Фильтр"], "ans": 0},
                    {"q": "len('Hi') вернёт?", "opts": ["2", "3", "1", "Hi"], "ans": 0},
                ],
                "practice": {
                    "desc": "Выведите количество слов в строке 'Python is awesome'.",
                    "starter": "s = 'Python is awesome'\n# Количество слов\n",
                    "solution": "s = 'Python is awesome'\nprint(len(s.split()))",
                    "expected": "3",
                },
                "minigame": {
                    "type": "fill_blank",
                    "code": "s = 'hello'\nprint(s.___())  # HELLO",
                    "blank": "upper",
                    "options": ["upper", "toUpper", "capitalize", "UP"],
                },
            },
        ],
    },
    {
        "title": "ООП",
        "icon": "🏗️",
        "lessons": [
            {
                "title": "Классы и объекты",
                "theory": "# Классы\n\n```python\nclass Dog:\n    def __init__(self, name):\n        self.name = name\n\n    def bark(self):\n        return f\"{self.name}: Woof!\"\n\ndog = Dog(\"Rex\")\nprint(dog.bark())  # Rex: Woof!\n```\n\n- `__init__` — конструктор\n- `self` — ссылка на объект\n- Все методы принимают `self` первым",
                "video": ("ZDa-Z5JzLYM", "Python OOP"),
                "quiz": [
                    {"q": "Как называется конструктор?", "opts": ["__init__", "constructor", "__new__", "init"], "ans": 0},
                    {"q": "Что такое self?", "opts": ["Ссылка на текущий объект", "Класс", "Модуль", "Переменная"], "ans": 0},
                    {"q": "Как создать объект класса Cat?", "opts": ["Cat()", "new Cat()", "create Cat", "Cat.new()"], "ans": 0},
                    {"q": "Как обозначить наследование?", "opts": ["class B(A):", "class B extends A:", "class B : A", "class B < A:"], "ans": 0},
                    {"q": "Что такое метод?", "opts": ["Функция внутри класса", "Переменная", "Модуль", "Файл"], "ans": 0},
                ],
                "practice": {
                    "desc": "Создайте класс Rectangle(w, h) с методом area(). Выведите площадь 5x3.",
                    "starter": "# Класс Rectangle\n",
                    "solution": "class Rectangle:\n    def __init__(self, w, h):\n        self.w = w\n        self.h = h\n    def area(self):\n        return self.w * self.h\n\nprint(Rectangle(5, 3).area())",
                    "expected": "15",
                },
                "minigame": {
                    "type": "fill_blank",
                    "code": "class Dog:\n    def ___(self, name):\n        self.name = name",
                    "blank": "__init__",
                    "options": ["__init__", "constructor", "init", "__new__"],
                },
            },
        ],
    },
    {
        "title": "Словари и множества",
        "icon": "🗂️",
        "lessons": [
            {
                "title": "Словари dict",
                "theory": "# Словари\n\n```python\nuser = {\"name\": \"Alice\", \"age\": 25}\nprint(user[\"name\"])   # Alice\nuser[\"email\"] = \"a@b.c\"  # добавить\n\nfor key, val in user.items():\n    print(key, val)\n```\n\n- Ключ: значение\n- `keys()`, `values()`, `items()`\n- `get(key, default)` — безопасный доступ",
                "video": ("daefaLgNkw0", "Python Dictionaries"),
                "quiz": [
                    {"q": "Как получить значение по ключу?", "opts": ["d[key]", "d.get[key]", "d->key", "d.key"], "ans": 0},
                    {"q": "Что вернёт get() если ключа нет?", "opts": ["None (или default)", "Ошибку", "0", "False"], "ans": 0},
                    {"q": "Как перебрать ключи и значения?", "opts": ["d.items()", "d.each()", "d.pairs()", "d.all()"], "ans": 0},
                    {"q": "Можно ли использовать список как ключ?", "opts": ["Нет", "Да", "Только пустой", "Только из int"], "ans": 0},
                    {"q": "Как удалить ключ?", "opts": ["del d[key]", "d.remove(key)", "d.delete(key)", "d -= key"], "ans": 0},
                ],
                "practice": {
                    "desc": "Создайте словарь с ключами 'a':1, 'b':2, 'c':3. Выведите сумму значений.",
                    "starter": "# Словарь\n",
                    "solution": "d = {'a': 1, 'b': 2, 'c': 3}\nprint(sum(d.values()))",
                    "expected": "6",
                },
                "minigame": {
                    "type": "fill_blank",
                    "code": "d = {'x': 10}\nprint(d.___('y', 0))  # 0",
                    "blank": "get",
                    "options": ["get", "find", "fetch", "access"],
                },
            },
        ],
    },
]

# ============ GENERATE XML ============
def build_xml():
    xml = '<?xml version="1.0" encoding="utf-8"?>\n'
    xml += '<Language id="python" name="Python" icon="Python" color="#3776AB">'

    for ch_idx, ch in enumerate(CHAPTERS):
        ch_id = f"py_m{ch_idx:02d}"
        xml += f'<Chapter id="{ch_id}" title="{esc(ch["title"])}" icon="{ch["icon"]}" xpReward="100">'

        for ls_idx, ls in enumerate(ch["lessons"]):
            ls_id = f"py_m{ch_idx:02d}_t{ls_idx:02d}_l{ls_idx:02d}"
            xml += f'<Lesson id="{ls_id}" title="{esc(ls["title"])}">'

            xml += f'<Theory><![CDATA[{ls["theory"]}]]></Theory>'

            yt = ls["video"]
            xml += f'<YouTubeVideo id="{esc(yt[0])}" title="{esc(yt[1])}"/>'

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

            p = ls["practice"]
            xml += '<Practice xpReward="60" timeLimit="600">'
            xml += f'<Title>{esc("Практика: " + ls["title"])}</Title>'
            xml += f'<Description>{esc(p["desc"])}</Description>'
            xml += f'<StarterCode>{esc(p["starter"])}</StarterCode>'
            xml += f'<ExpectedOutput>{esc(p["expected"])}</ExpectedOutput>'
            xml += f'<Solution>{esc(p["solution"])}</Solution>'
            xml += '<Hints><Hint>Используйте знания из теории</Hint></Hints>'
            xml += '</Practice>'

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
    print(f"Python generated: {len(CHAPTERS)} chapters, {total} lessons")
    print(f"Output: {OUTPUT}")

if __name__ == "__main__":
    build_xml()
