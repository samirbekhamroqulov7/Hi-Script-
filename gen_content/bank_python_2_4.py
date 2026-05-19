#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
Question bank for Python chapters 2-4 (Control flow, Functions, Strings).
"""

CH2_QUESTIONS = {
    "if условие": {
        "theory": """# Условный оператор if
Выполняет блок кода только если условие истинно.

```python
age = 18
if age >= 18:
    print("Совершеннолетний")

# Отступ (4 пробела) обязателен!
temperature = 35
if temperature > 30:
    print("Жарко!")
    print("Включите кондиционер")
```""",
        "quiz": [
            {"type": "code_output", "text": "Что выведет код?",
             "code": "x = 7\nif x > 5:\n    print('Да')", "correct": "Да", "wrong": ["Нет", "7", "Ничего"],
             "explanation": "7 > 5 — True, поэтому выполняется print('Да')."},
            {"type": "find_error", "text": "Найдите ошибку:",
             "code": "if x > 5\n    print('big')", "correct": "Пропущено двоеточие после условия if", "wrong": ["Нет ошибки", "Нужны скобки вокруг условия", "print написан неправильно"],
             "explanation": "После условия if обязательно ставится двоеточие (:)."},
            {"type": "true_false", "text": "В Python обязательно использовать фигурные скобки {} для блока if.",
             "answer": False, "explanation": "Python использует отступы вместо фигурных скобок."},
            {"type": "multiple_choice", "text": "Сколько пробелов рекомендуется для отступа в Python?",
             "correct": "4", "wrong": ["2", "1 табуляция", "8"],
             "explanation": "PEP 8 рекомендует 4 пробела для отступа."},
            {"type": "code_output", "text": "Что выведет код?",
             "code": "x = 3\nif x > 5:\n    print('A')\nprint('B')", "correct": "B", "wrong": ["A", "A\\nB", "Ничего"],
             "explanation": "x=3 не > 5, поэтому 'A' не выводится. 'B' вне блока if — выводится всегда."},
        ],
        "practice": {
            "title": "Проверка возраста",
            "description": "Если переменная age >= 18, выведите 'Доступ разрешён'.",
            "starter": "age = 20\n# Проверьте возраст\n",
            "expected": "Доступ разрешён",
            "solution": "age = 20\nif age >= 18:\n    print('Доступ разрешён')",
            "hints": ["Используйте if с условием >=", "Не забудьте двоеточие"]
        }
    },
    "if-else": {
        "theory": """# Конструкция if-else
Выполняет один блок если условие True, другой — если False.

```python
age = 15
if age >= 18:
    print("Взрослый")
else:
    print("Несовершеннолетний")

# Чётное или нечётное
n = 7
if n % 2 == 0:
    print("Чётное")
else:
    print("Нечётное")
```""",
        "quiz": [
            {"type": "code_output", "text": "Что выведет код?",
             "code": "n = 4\nif n % 2 == 0:\n    print('чёт')\nelse:\n    print('нечёт')", "correct": "чёт", "wrong": ["нечёт", "4", "Ошибка"],
             "explanation": "4 % 2 == 0 — True, выводится 'чёт'."},
            {"type": "code_output", "text": "Что выведет код?",
             "code": "x = 0\nif x:\n    print('yes')\nelse:\n    print('no')", "correct": "no", "wrong": ["yes", "0", "Ошибка"],
             "explanation": "0 — falsy значение, поэтому выполняется блок else."},
            {"type": "find_error", "text": "Найдите ошибку:",
             "code": "if x > 0:\n    print('pos')\n  else:\n    print('neg')", "correct": "else должен быть на том же уровне отступа, что и if", "wrong": ["Нет ошибки", "else не нужен двоеточие", "Нужен elif"],
             "explanation": "if и else должны иметь одинаковый отступ."},
            {"type": "true_false", "text": "Блок else обязателен после каждого if.",
             "answer": False, "explanation": "else необязателен — if может использоваться без else."},
            {"type": "multiple_choice", "text": "Что произойдёт, если условие if — False и нет else?",
             "correct": "Ничего не выполнится, программа продолжит дальше", "wrong": ["Ошибка", "Выполнится пустой блок", "Программа остановится"],
             "explanation": "Без else при False условии просто пропускается блок if."},
        ],
        "practice": {
            "title": "Чётное или нечётное",
            "description": "Определите, является ли число 13 чётным или нечётным. Выведите 'Нечётное'.",
            "starter": "n = 13\n# Определите чётность\n",
            "expected": "Нечётное",
            "solution": "n = 13\nif n % 2 == 0:\n    print('Чётное')\nelse:\n    print('Нечётное')",
            "hints": ["% 2 == 0 — проверка чётности", "Используйте if-else"]
        }
    },
    "for и range()": {
        "theory": """# Цикл for и range()
Цикл for перебирает элементы последовательности.

```python
# range(stop) — от 0 до stop-1
for i in range(5):
    print(i)  # 0, 1, 2, 3, 4

# range(start, stop)
for i in range(1, 6):
    print(i)  # 1, 2, 3, 4, 5

# range(start, stop, step)
for i in range(0, 10, 2):
    print(i)  # 0, 2, 4, 6, 8

# Сумма чисел
total = 0
for i in range(1, 101):
    total += i
print(total)  # 5050
```""",
        "quiz": [
            {"type": "code_output", "text": "Что выведет код?",
             "code": "for i in range(3):\n    print(i, end=' ')", "correct": "0 1 2 ", "wrong": ["1 2 3 ", "0 1 2 3 ", "3"],
             "explanation": "range(3) генерирует 0, 1, 2."},
            {"type": "code_output", "text": "Сколько раз выполнится цикл?",
             "code": "count = 0\nfor i in range(2, 10, 3):\n    count += 1\nprint(count)", "correct": "3", "wrong": ["4", "2", "8"],
             "explanation": "range(2,10,3) → 2, 5, 8 — три значения."},
            {"type": "multiple_choice", "text": "Что вернёт range(5, 5)?",
             "correct": "Пустую последовательность (0 элементов)", "wrong": ["[5]", "[5, 5]", "Ошибку"],
             "explanation": "Когда start == stop, range пуст."},
            {"type": "fill_blank", "text": "Для перебора чисел от 1 до 10 включительно: range(1, ___)",
             "answer": "11", "explanation": "range(1, 11) даёт 1..10, т.к. stop не включается."},
            {"type": "code_output", "text": "Что выведет код?",
             "code": "s = 0\nfor i in range(1, 4):\n    s += i\nprint(s)", "correct": "6", "wrong": ["10", "3", "4"],
             "explanation": "1 + 2 + 3 = 6."},
        ],
        "practice": {
            "title": "Сумма чисел",
            "description": "Вычислите сумму чисел от 1 до 10 с помощью цикла for. Выведите результат.",
            "starter": "# Вычислите сумму 1+2+...+10\n",
            "expected": "55",
            "solution": "s = 0\nfor i in range(1, 11):\n    s += i\nprint(s)",
            "hints": ["range(1, 11) даёт числа 1-10", "Накапливайте сумму в переменной"]
        }
    },
    "while цикл": {
        "theory": """# Цикл while
Выполняет блок кода, пока условие истинно.

```python
# Обратный отсчёт
n = 5
while n > 0:
    print(n)
    n -= 1
print("Пуск!")

# Ввод до правильного ответа
password = ""
while password != "secret":
    password = input("Пароль: ")
print("Доступ открыт!")
```

⚠️ Осторожно с бесконечными циклами! Всегда меняйте условие.""",
        "quiz": [
            {"type": "code_output", "text": "Что выведет код?",
             "code": "x = 3\nwhile x > 0:\n    print(x, end=' ')\n    x -= 1", "correct": "3 2 1 ", "wrong": ["3 2 1 0 ", "1 2 3 ", "Бесконечный цикл"],
             "explanation": "x уменьшается: 3→2→1→0, при 0 условие False."},
            {"type": "true_false", "text": "Цикл while может не выполниться ни разу.",
             "answer": True, "explanation": "Если условие сразу False, тело цикла не выполнится."},
            {"type": "find_error", "text": "Что не так с этим кодом?",
             "code": "x = 10\nwhile x > 0:\n    print(x)", "correct": "Бесконечный цикл — x никогда не уменьшается", "wrong": ["Нет ошибки", "Нужен break", "while написан неправильно"],
             "explanation": "Без x -= 1 условие x > 0 всегда True."},
            {"type": "code_output", "text": "Сколько раз выполнится цикл?",
             "code": "i = 0\nwhile i < 5:\n    i += 2\nprint(i)", "correct": "6", "wrong": ["5", "4", "10"],
             "explanation": "i: 0→2→4→6. При i=6 условие False, print(6)."},
            {"type": "multiple_choice", "text": "Когда лучше использовать while вместо for?",
             "correct": "Когда количество итераций заранее неизвестно", "wrong": ["Всегда", "Когда нужен счётчик", "Никогда — for лучше"],
             "explanation": "while подходит когда условие выхода зависит от логики, а не от счётчика."},
        ],
        "practice": {
            "title": "Обратный отсчёт",
            "description": "Выведите числа от 5 до 1 с помощью while, каждое на новой строке.",
            "starter": "# Обратный отсчёт от 5 до 1\n",
            "expected": "5\n4\n3\n2\n1",
            "solution": "n = 5\nwhile n > 0:\n    print(n)\n    n -= 1",
            "hints": ["Начните с n = 5", "Уменьшайте n на 1 каждую итерацию"]
        }
    },
    "break": {
        "theory": """# Оператор break
Немедленно прерывает цикл.

```python
# Поиск первого чётного
numbers = [1, 3, 7, 4, 9, 2]
for n in numbers:
    if n % 2 == 0:
        print(f"Найдено: {n}")
        break

# Выход из бесконечного цикла
while True:
    cmd = input("> ")
    if cmd == "exit":
        break
    print(f"Команда: {cmd}")
```""",
        "quiz": [
            {"type": "code_output", "text": "Что выведет код?",
             "code": "for i in range(10):\n    if i == 3:\n        break\n    print(i, end=' ')", "correct": "0 1 2 ", "wrong": ["0 1 2 3 ", "3", "0 1 2 3 4 5 6 7 8 9"],
             "explanation": "При i=3 break прерывает цикл ДО print."},
            {"type": "true_false", "text": "break прерывает все вложенные циклы сразу.",
             "answer": False, "explanation": "break прерывает только ближайший (внутренний) цикл."},
            {"type": "code_output", "text": "Что выведет код?",
             "code": "for i in range(5):\n    if i == 3:\n        break\nelse:\n    print('done')\nprint('end')", "correct": "end", "wrong": ["done\\nend", "done", "3"],
             "explanation": "break отменяет выполнение else цикла. Выводится только 'end'."},
            {"type": "multiple_choice", "text": "В каком случае else цикла for НЕ выполнится?",
             "correct": "Если цикл прерван через break", "wrong": ["Если цикл пустой", "Если условие False", "else всегда выполняется"],
             "explanation": "else выполняется только если цикл завершился нормально (без break)."},
            {"type": "find_error", "text": "Что не так?",
             "code": "while True:\n    x = input('> ')\n    print(x)", "correct": "Нет условия выхода (break) — бесконечный цикл", "wrong": ["Нет ошибки", "input не работает в while", "True должно быть в скобках"],
             "explanation": "while True без break создаёт бесконечный цикл."},
        ],
        "practice": {
            "title": "Поиск числа",
            "description": "Найдите первое число в range(1,20), которое делится на 7. Выведите его.",
            "starter": "# Найдите первое кратное 7 в диапазоне 1-19\n",
            "expected": "7",
            "solution": "for i in range(1, 20):\n    if i % 7 == 0:\n        print(i)\n        break",
            "hints": ["Используйте for + if + break", "% 7 == 0 — проверка кратности"]
        }
    },
}

CH3_QUESTIONS = {
    "def определение": {
        "theory": """# Определение функции
Функция — именованный блок кода, который можно вызывать многократно.

```python
def greet(name):
    \"\"\"Приветствует пользователя.\"\"\"
    print(f"Привет, {name}!")

greet("Мир")    # Привет, Мир!
greet("Python") # Привет, Python!

def add(a, b):
    return a + b

result = add(3, 5)  # 8
```""",
        "quiz": [
            {"type": "code_output", "text": "Что выведет код?",
             "code": "def double(x):\n    return x * 2\nprint(double(7))", "correct": "14", "wrong": ["7", "72", "Ошибка"],
             "explanation": "double(7) возвращает 7 * 2 = 14."},
            {"type": "find_error", "text": "Найдите ошибку:",
             "code": "def greet(name)\n    print(f'Hi {name}')", "correct": "Пропущено двоеточие после def greet(name)", "wrong": ["Нет ошибки", "f-строка неправильная", "Нужен return"],
             "explanation": "После определения функции обязательно двоеточие."},
            {"type": "true_false", "text": "Функция без return возвращает None.",
             "answer": True, "explanation": "Если return отсутствует, функция неявно возвращает None."},
            {"type": "multiple_choice", "text": "Что такое docstring?",
             "correct": "Строка документации в тройных кавычках после def", "wrong": ["Комментарий #", "Имя функции", "Тип возвращаемого значения"],
             "explanation": "Docstring — первая строка в теле функции в тройных кавычках."},
            {"type": "code_output", "text": "Что выведет код?",
             "code": "def f():\n    pass\nprint(f())", "correct": "None", "wrong": ["Ошибка", "pass", "0"],
             "explanation": "pass — пустой оператор, функция возвращает None."},
        ],
        "practice": {
            "title": "Создание функции",
            "description": "Напишите функцию square(n), возвращающую квадрат числа. Выведите square(6).",
            "starter": "# Определите функцию square\n",
            "expected": "36",
            "solution": "def square(n):\n    return n ** 2\nprint(square(6))",
            "hints": ["def square(n):", "return n ** 2"]
        }
    },
    "lambda": {
        "theory": """# Лямбда-функции
Анонимные однострочные функции.

```python
# Обычная функция
def add(a, b):
    return a + b

# Эквивалентная лямбда
add = lambda a, b: a + b
print(add(3, 5))  # 8

# Часто используется с sort/map/filter
nums = [3, 1, 4, 1, 5]
nums.sort(key=lambda x: -x)  # Сортировка по убыванию
print(nums)  # [5, 4, 3, 1, 1]

# С map
squares = list(map(lambda x: x**2, [1,2,3]))
print(squares)  # [1, 4, 9]
```""",
        "quiz": [
            {"type": "code_output", "text": "Что выведет код?",
             "code": "f = lambda x: x ** 2\nprint(f(5))", "correct": "25", "wrong": ["10", "5", "Ошибка"],
             "explanation": "lambda x: x**2 — функция возведения в квадрат. 5²=25."},
            {"type": "code_output", "text": "Что выведет код?",
             "code": "nums = [1, -2, 3, -4]\npos = list(filter(lambda x: x > 0, nums))\nprint(pos)", "correct": "[1, 3]", "wrong": ["[-2, -4]", "[1, 2, 3, 4]", "Ошибка"],
             "explanation": "filter оставляет элементы, для которых lambda True: 1>0 и 3>0."},
            {"type": "true_false", "text": "Лямбда может содержать несколько выражений через точку с запятой.",
             "answer": False, "explanation": "Лямбда — только одно выражение. Для нескольких используйте def."},
            {"type": "multiple_choice", "text": "Когда лучше использовать lambda?",
             "correct": "Для коротких функций, передаваемых как аргумент", "wrong": ["Всегда вместо def", "Для рекурсии", "Для функций с документацией"],
             "explanation": "Lambda удобна как аргумент sort/map/filter для простых операций."},
            {"type": "fill_blank", "text": "Лямбда для удвоения: lambda x: x * ___",
             "answer": "2", "explanation": "lambda x: x * 2 удваивает аргумент."},
        ],
        "practice": {
            "title": "Сортировка с lambda",
            "description": "Отсортируйте список слов по длине (от короткого к длинному). Выведите результат.",
            "starter": "words = ['python', 'go', 'java', 'c']\n# Отсортируйте по длине\n",
            "expected": "['c', 'go', 'java', 'python']",
            "solution": "words = ['python', 'go', 'java', 'c']\nwords.sort(key=lambda w: len(w))\nprint(words)",
            "hints": ["sort(key=...) задаёт критерий", "len(w) — длина слова"]
        }
    },
}

CH4_QUESTIONS = {
    "Индексация строк": {
        "theory": """# Индексация строк
Каждый символ строки имеет индекс (начиная с 0).

```python
s = "Python"
print(s[0])   # P
print(s[1])   # y
print(s[-1])  # n (последний)
print(s[-2])  # o (предпоследний)

# Длина строки
print(len(s))  # 6

# Индексы: P=0, y=1, t=2, h=3, o=4, n=5
#          P=-6, y=-5, t=-4, h=-3, o=-2, n=-1
```""",
        "quiz": [
            {"type": "code_output", "text": "Что выведет код?",
             "code": "s = 'Hello'\nprint(s[-1])", "correct": "o", "wrong": ["H", "o\\n", "Ошибка"],
             "explanation": "s[-1] — последний символ строки 'Hello' → 'o'."},
            {"type": "code_output", "text": "Что выведет код?",
             "code": "s = 'Python'\nprint(s[0] + s[-1])", "correct": "Pn", "wrong": ["Py", "Pn\\n", "Python"],
             "explanation": "s[0]='P', s[-1]='n', конкатенация → 'Pn'."},
            {"type": "find_error", "text": "Что произойдёт?",
             "code": "s = 'Hi'\nprint(s[5])", "correct": "IndexError — индекс 5 выходит за пределы строки длиной 2", "wrong": ["Выведет пустую строку", "Выведет None", "Нет ошибки"],
             "explanation": "Обращение к несуществующему индексу вызывает IndexError."},
            {"type": "true_false", "text": "Индексация в Python начинается с 1.",
             "answer": False, "explanation": "Индексация начинается с 0."},
            {"type": "multiple_choice", "text": "Что вернёт 'abc'[-1]?",
             "correct": "'c'", "wrong": ["'a'", "'b'", "Ошибку"],
             "explanation": "Отрицательный индекс -1 — последний элемент."},
        ],
        "practice": {
            "title": "Первый и последний символ",
            "description": "Выведите первый и последний символ строки 'Programming' через дефис.",
            "starter": "s = 'Programming'\n# Выведите 'P-g'\n",
            "expected": "P-g",
            "solution": "s = 'Programming'\nprint(s[0] + '-' + s[-1])",
            "hints": ["s[0] — первый символ", "s[-1] — последний"]
        }
    },
    "split()": {
        "theory": """# Метод split()
Разбивает строку на список подстрок.

```python
text = "Hello World Python"
words = text.split()       # По пробелам (по умолчанию)
print(words)  # ['Hello', 'World', 'Python']

csv = "one,two,three"
parts = csv.split(",")     # По запятой
print(parts)  # ['one', 'two', 'three']

# maxsplit — максимум разбиений
s = "a-b-c-d"
print(s.split("-", 2))  # ['a', 'b', 'c-d']
```""",
        "quiz": [
            {"type": "code_output", "text": "Что выведет код?",
             "code": "s = 'a,b,c'\nprint(len(s.split(',')))", "correct": "3", "wrong": ["5", "1", "2"],
             "explanation": "split(',') разбивает на ['a','b','c'] — 3 элемента."},
            {"type": "code_output", "text": "Что выведет код?",
             "code": "s = 'hello world'\nprint(s.split()[0])", "correct": "hello", "wrong": ["h", "hello world", "['hello', 'world']"],
             "explanation": "split() без аргумента разбивает по пробелам, [0] — первый элемент."},
            {"type": "multiple_choice", "text": "Что вернёт ''.split(',')?",
             "correct": "['']", "wrong": ["[]", "['', '']", "Ошибку"],
             "explanation": "Пустая строка при split с разделителем даёт список с одной пустой строкой."},
            {"type": "true_false", "text": "split() без аргументов разбивает по любым пробельным символам.",
             "answer": True, "explanation": "Без аргумента split() разбивает по пробелам, табам, переносам строк."},
            {"type": "fill_blank", "text": "Обратная операция к split — метод ___",
             "answer": "join", "explanation": "','.join(['a','b','c']) → 'a,b,c'."},
        ],
        "practice": {
            "title": "Подсчёт слов",
            "description": "Подсчитайте количество слов в строке и выведите число.",
            "starter": "text = 'Python is a great language'\n# Подсчитайте слова\n",
            "expected": "5",
            "solution": "text = 'Python is a great language'\nprint(len(text.split()))",
            "hints": ["split() разбивает по пробелам", "len() считает элементы списка"]
        }
    },
}
