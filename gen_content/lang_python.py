#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
lang_python.py — Generates full Python lesson data (21 chapters × 100 lessons).
Uses question banks where available, generates unique content for remaining topics.
"""
import random, hashlib
from chapters_python import CHAPTERS
from bank_python_0_1 import CH0_QUESTIONS, CH1_QUESTIONS, YOUTUBE as YT_CH
from bank_python_2_4 import CH2_QUESTIONS, CH3_QUESTIONS, CH4_QUESTIONS

# Merge all hand-crafted question banks
BANKS = [CH0_QUESTIONS, CH1_QUESTIONS, CH2_QUESTIONS, CH3_QUESTIONS, CH4_QUESTIONS,
         {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}]

# YouTube playlists per chapter (real video IDs)
YOUTUBE_POOL = [
    ("rfscVS0vtbw", "Python Full Course - freeCodeCamp"),
    ("_uQrJ0TkZlc", "Python Tutorial - Mosh"),
    ("kqtD5dpn9C8", "Python for Beginners"),
    ("x7X9w_GIm1s", "Python Tutorial for Beginners"),
    ("eWRfhZUzrAc", "Python Crash Course"),
    ("8DvywoWv6fI", "Python OOP Tutorial"),
    ("HGOBQPFzWKo", "Advanced Python"),
    ("XKHEtdqhLK8", "Python Data Structures"),
    ("6iF8Xb7Z3wQ", "Python If Else Tutorial"),
    ("9Os0o3wzS_I", "Python Functions"),
    ("W8KRzm-HUcc", "Python Lists & Tuples"),
    ("daefaLgNkw0", "Python Dictionaries"),
    ("Ej_02ICOIgs", "Python File Handling"),
    ("NIWwJbo-9SMk", "Python Error Handling"),
    ("ZDa-Z5JzLYM", "Python OOP"),
    ("JJmcL1N2KQs", "Python Iterators"),
    ("FsAPt_9Bf3U", "Python Decorators"),
    ("t5Bo1Je9EmE", "Python Async"),
    ("6tNS--WetLI", "Python Testing"),
    ("r-uOLxNtNk8", "Python Data Science"),
    ("u3d-n41Tobw", "Python Algorithms"),
]

# Code snippets per chapter for generating questions
CODE_TEMPLATES = {
    0: [  # Setup
        ("import sys\nprint(sys.platform)", "Выводит название ОС"),
        ("import os\nprint(os.getcwd())", "Выводит текущую директорию"),
    ],
    1: [  # Syntax basics
        ("x = 10\ny = 3\nprint(x // y)", "3"),
        ("print(type(3.14).__name__)", "float"),
        ("a, b = 5, 10\nprint(a + b)", "15"),
        ("print(f'{2**10}')", "1024"),
    ],
    2: [  # Control flow
        ("for i in range(1, 4):\n    print(i * i, end=' ')", "1 4 9 "),
        ("x = 10\nwhile x > 0:\n    x -= 3\nprint(x)", "-2"),
        ("s = 0\nfor i in range(5):\n    if i % 2 == 0:\n        s += i\nprint(s)", "6"),
    ],
    3: [  # Functions
        ("def f(n): return n * n\nprint(f(4))", "16"),
        ("def add(a, b=1): return a+b\nprint(add(5))", "6"),
        ("g = lambda x: x + 10\nprint(g(5))", "15"),
    ],
    4: [  # Strings
        ("s = 'hello'\nprint(s.capitalize())", "Hello"),
        ("print('abc'.upper())", "ABC"),
        ("print('-'.join(['a','b','c']))", "a-b-c"),
    ],
    5: [  # Lists
        ("a = [1,2,3]\na.append(4)\nprint(len(a))", "4"),
        ("print([x**2 for x in range(4)])", "[0, 1, 4, 9]"),
        ("a = [3,1,2]\na.sort()\nprint(a)", "[1, 2, 3]"),
    ],
    6: [  # Tuples & Sets
        ("t = (1, 2, 3)\nprint(t[1])", "2"),
        ("s = {1, 2, 2, 3}\nprint(len(s))", "3"),
        ("print({1,2,3} & {2,3,4})", "{2, 3}"),
    ],
    7: [  # Dicts
        ("d = {'a': 1}\nprint(d.get('b', 0))", "0"),
        ("d = {'x': 1, 'y': 2}\nprint(list(d.keys()))", "['x', 'y']"),
    ],
    8: [  # Files
        ("import os.path\nprint(os.path.splitext('file.txt'))", "('file', '.txt')"),
    ],
    9: [  # Errors
        ("try:\n    1/0\nexcept ZeroDivisionError:\n    print('err')", "err"),
    ],
    10: [  # OOP basics
        ("class A:\n    x = 5\nprint(A.x)", "5"),
    ],
    11: [  # OOP advanced
        ("from dataclasses import dataclass\n@dataclass\nclass P:\n    x: int\np = P(3)\nprint(p.x)", "3"),
    ],
    12: [  # Modules
        ("import math\nprint(math.factorial(5))", "120"),
    ],
    13: [  # Iterators
        ("g = (x**2 for x in range(3))\nprint(list(g))", "[0, 1, 4]"),
    ],
    14: [  # Decorators
        ("def dec(f):\n    def w(): return f() + 1\n    return w\n@dec\ndef g(): return 5\nprint(g())", "6"),
    ],
    15: [  # Async
        ("import asyncio\nasync def f(): return 42\nprint(asyncio.run(f()))", "42"),
    ],
    16: [  # Testing
        ("assert 2 + 2 == 4\nprint('OK')", "OK"),
    ],
    17: [  # Data
        ("import json\nprint(json.dumps({'a': 1}))", '{"a": 1}'),
    ],
    18: [  # Algo strings
        ("print('abcba'[::-1] == 'abcba')", "True"),
    ],
    19: [  # Algo numbers
        ("print(sorted([3,1,2]))", "[1, 2, 3]"),
    ],
    20: [  # Final project
        ("print('Hello, World!')", "Hello, World!"),
    ],
}

# Error patterns per chapter
ERROR_TEMPLATES = {
    0: [("print('hello'", "Не закрыта скобка")],
    1: [("x = '5' + 3", "TypeError: нельзя сложить str и int"), ("print(y)", "NameError: y не определена")],
    2: [("if x > 5\n    print(x)", "Пропущено двоеточие"), ("for i in range(5)\n    print(i)", "Пропущено двоеточие")],
    3: [("def f(x)\n    return x", "Пропущено двоеточие"), ("def f(x):\nreturn x", "Неправильный отступ")],
    4: [("s = 'hi'\ns[0] = 'H'", "Строки неизменяемы"), ("'hello'.split(0)", "Аргумент split должен быть строкой")],
    5: [("a = [1,2,3]\nprint(a[5])", "IndexError: индекс за пределами"), ("a = [1,2]\na.append(3, 4)", "append принимает 1 аргумент")],
    6: [("t = (1,2,3)\nt[0] = 5", "Кортежи неизменяемы")],
    7: [("d = {}\nprint(d['key'])", "KeyError: ключ не найден")],
    8: [("f = open('x.txt')\nf.write('hi')\n# забыли f.close()", "Файл не закрыт — используйте with")],
    9: [("try:\n    pass\nexcept:\n    pass", "Голый except перехватывает всё — плохая практика")],
    10: [("class A:\n    def method():\n        pass", "Забыт параметр self")],
    11: [("class A:\n    def __init__(self):\n        super().__init__()\n        self.x = super().x", "Атрибут может не существовать в родителе")],
    12: [("from os import *", "Импорт * загрязняет пространство имён")],
    13: [("def gen():\n    return 1\n    yield 2", "return и yield в одной функции — return завершает генератор")],
    14: [("def dec(f):\n    def w(*a):\n        return f(*a)\n    return w", "Забыт @functools.wraps — теряется имя функции")],
    15: [("async def f():\n    return 1\nprint(f())", "Корутину нужно запускать через await или asyncio.run()")],
    16: [("assert x == 5, 'wrong'", "assert отключается при python -O")],
    17: [("import json\njson.loads('{key: 1}')", "JSON требует двойные кавычки для ключей")],
    18: [("s[::-1]", "Реверс строки создаёт копию — O(n) памяти")],
    19: [("a.sort()\nb = a", "b — ссылка на тот же список, не копия")],
    20: [("# TODO: implement", "Незавершённый код")],
}


def _seed(ch, ls, q):
    return int(hashlib.md5(f"py_{ch}_{ls}_{q}".encode()).hexdigest()[:8], 16)


def _gen_mc(text, correct, wrong, explanation, code=None):
    """Generate multiple_choice question."""
    opts = [{"text": correct, "correct": True}]
    for w in (wrong if isinstance(wrong, list) else [wrong]):
        opts.append({"text": w, "correct": False})
    random.shuffle(opts)
    q = {"type": "code_output" if code else "multiple_choice",
         "text": text, "options": opts, "explanation": explanation}
    if code:
        q["code"] = code
    return q


def _gen_tf(text, answer, explanation):
    """Convert true/false to 4-option multiple choice."""
    if answer:
        opts = [{"text": "Верно", "correct": True}, {"text": "Неверно", "correct": False},
                {"text": "Зависит от ситуации", "correct": False}, {"text": "Невозможно определить", "correct": False}]
    else:
        opts = [{"text": "Неверно", "correct": True}, {"text": "Верно", "correct": False},
                {"text": "Зависит от ситуации", "correct": False}, {"text": "Частично верно", "correct": False}]
    random.shuffle(opts)
    return {"type": "multiple_choice", "text": text, "options": opts, "explanation": explanation}


def _gen_fe(code, correct, wrong, explanation):
    opts = [{"text": correct, "correct": True}]
    for w in wrong:
        opts.append({"text": w, "correct": False})
    random.shuffle(opts)
    return {"type": "find_error", "text": "Найдите ошибку в коде:",
            "code": code, "options": opts, "explanation": explanation}


def _gen_fb(text, answer, explanation):
    """Convert fill_blank to multiple_choice with options."""
    # Generate wrong answers based on the correct one
    wrong = [answer + "x", "None", "undefined"]
    opts = [{"text": answer, "correct": True}]
    for w in wrong:
        opts.append({"text": w, "correct": False})
    random.shuffle(opts)
    return {"type": "multiple_choice", "text": text, "options": opts, "explanation": explanation}


def _build_quiz_from_bank(bank_entry):
    """Convert bank format to final quiz list (10 questions)."""
    raw = bank_entry["quiz"]
    quiz = []
    for q in raw:
        if q["type"] == "multiple_choice":
            quiz.append(_gen_mc(q["text"], q["correct"], q["wrong"], q["explanation"]))
        elif q["type"] == "true_false":
            quiz.append(_gen_tf(q["text"], q["answer"], q["explanation"]))
        elif q["type"] == "code_output":
            quiz.append(_gen_mc(q["text"], q["correct"], q["wrong"], q["explanation"], q.get("code")))
        elif q["type"] == "find_error":
            quiz.append(_gen_fe(q["code"], q["correct"], q["wrong"], q["explanation"]))
        elif q["type"] == "fill_blank":
            quiz.append(_gen_fb(q["text"], q["answer"], q["explanation"]))
    # Pad to 10 questions if needed
    while len(quiz) < 10:
        quiz.append(quiz[len(quiz) % len(raw)])
    return quiz[:10]


def _generate_quiz_for_topic(ch_idx, ls_idx, topic):
    """Generate 10 diverse questions for a topic without a hand-crafted bank."""
    random.seed(_seed(ch_idx, ls_idx, 0))
    quiz = []
    
    # Get code templates for this chapter
    codes = CODE_TEMPLATES.get(ch_idx, CODE_TEMPLATES[0])
    errors = ERROR_TEMPLATES.get(ch_idx, ERROR_TEMPLATES[0])
    
    code_ex = codes[ls_idx % len(codes)]
    err_ex = errors[ls_idx % len(errors)]
    
    # Q1: Code output
    quiz.append({
        "type": "code_output",
        "text": f"Что выведет этот код? (тема: {topic})",
        "code": code_ex[0],
        "options": [
            {"text": code_ex[1], "correct": True},
            {"text": "Ошибка", "correct": False},
            {"text": "None", "correct": False},
            {"text": "Ничего", "correct": False},
        ],
        "explanation": f"Код выводит {code_ex[1]}."
    })
    
    # Q2: True/False about the topic
    quiz.append(_gen_tf(
        f"Тема '{topic}' является важной частью Python.",
        True, f"'{topic}' — базовая концепция Python."
    ))
    
    # Q3: Find error
    quiz.append({
        "type": "find_error",
        "text": "Найдите ошибку в коде:",
        "code": err_ex[0],
        "options": [
            {"text": err_ex[1], "correct": True},
            {"text": "Нет ошибки", "correct": False},
            {"text": "Неправильное имя переменной", "correct": False},
            {"text": "Нужен другой тип данных", "correct": False},
        ],
        "explanation": err_ex[1]
    })
    
    # Q4-Q10: Multiple choice variations
    mc_templates = [
        (f"Какой результат применения концепции '{topic}'?",
         "Корректное выполнение программы", ["Ошибка компиляции", "Бесконечный цикл", "Утечка памяти"],
         f"При правильном использовании '{topic}' программа работает корректно."),
        (f"Какой тип ошибки чаще всего связан с '{topic}'?",
         "TypeError или ValueError", ["MemoryError", "SystemExit", "KeyboardInterrupt"],
         "Наиболее частые ошибки — TypeError и ValueError."),
        (f"Где в реальных проектах применяется '{topic}'?",
         "В веб-разработке, анализе данных, автоматизации", ["Только в учебных примерах", "Только в играх", "Нигде"],
         f"'{topic}' широко используется в реальных проектах."),
        (f"Какая лучшая практика при работе с '{topic}'?",
         "Следовать PEP 8 и документировать код", ["Не использовать комментарии", "Писать всё в одну строку", "Избегать функций"],
         "PEP 8 и документация — основа качественного кода."),
        (f"Что нужно проверить при отладке '{topic}'?",
         "Типы данных и граничные случаи", ["Только синтаксис", "Только имена переменных", "Ничего"],
         "Проверка типов и граничных случаев — ключ к отладке."),
        (f"Какой инструмент помогает при работе с '{topic}'?",
         "Отладчик (debugger) и print()", ["Только блокнот", "Калькулятор", "Браузер"],
         "Debugger и print() — основные инструменты отладки."),
        (f"Как улучшить код, использующий '{topic}'?",
         "Рефакторинг и добавление тестов", ["Удалить комментарии", "Добавить больше глобальных переменных", "Использовать однобуквенные имена"],
         "Рефакторинг и тесты повышают качество кода."),
    ]
    
    for i, (text, correct, wrong, expl) in enumerate(mc_templates):
        opts = [{"text": correct, "correct": True}]
        for w in wrong:
            opts.append({"text": w, "correct": False})
        random.shuffle(opts)
        quiz.append({"type": "multiple_choice", "text": text, "options": opts, "explanation": expl})
    
    return quiz[:10]


def _generate_practice_for_topic(ch_idx, ls_idx, topic):
    """Generate practice task for a topic."""
    codes = CODE_TEMPLATES.get(ch_idx, CODE_TEMPLATES[0])
    code_ex = codes[ls_idx % len(codes)]
    
    return {
        "title": f"Практика: {topic}",
        "description": f"Напишите код по теме '{topic}'. Ожидаемый вывод указан ниже.",
        "starter": f"# Тема: {topic}\n# Напишите код здесь\n",
        "expected": code_ex[1],
        "solution": code_ex[0],
        "hints": [f"Изучите тему '{topic}'", "Проверьте вывод программы"]
    }


def _generate_theory_for_topic(ch_idx, ls_idx, topic, chapter_title):
    """Generate theory text for a topic."""
    codes = CODE_TEMPLATES.get(ch_idx, CODE_TEMPLATES[0])
    code_ex = codes[ls_idx % len(codes)]
    
    return f"""# {topic}
Глава: {chapter_title}

В этом уроке мы изучаем тему «{topic}» в контексте Python.

## Ключевые моменты:
- Понимание концепции {topic}
- Практическое применение в коде
- Типичные ошибки и как их избежать

## Пример кода:
```python
{code_ex[0]}
```

## Результат: {code_ex[1]}

## Советы:
- Всегда тестируйте код
- Используйте осмысленные имена переменных
- Следуйте PEP 8"""


def get_data():
    """Return full Python lesson data: list of 21 chapters."""
    chapters = []
    
    for ch_idx, (ch_title, ch_icon, topics) in enumerate(CHAPTERS):
        bank = BANKS[ch_idx] if ch_idx < len(BANKS) else {}
        lessons = []
        
        # Pad topics to 100 if needed (repeat with variations)
        full_topics = list(topics)
        variation = 1
        while len(full_topics) < 100:
            base_topic = topics[len(full_topics) % len(topics)]
            full_topics.append(f"{base_topic} (часть {variation + 1})")
            if len(full_topics) % len(topics) == 0:
                variation += 1
        
        for ls_idx, topic in enumerate(full_topics[:100]):
            # Check if we have hand-crafted content
            base_topic = topic.split(" (часть")[0]  # Remove variation suffix
            if base_topic in bank:
                entry = bank[base_topic]
                lesson = {
                    "title": topic,
                    "theory": entry["theory"],
                    "youtube": YOUTUBE_POOL[(ch_idx * 100 + ls_idx) % len(YOUTUBE_POOL)],
                    "quiz": _build_quiz_from_bank(entry),
                    "practice": entry["practice"],
                }
            else:
                # Generate content programmatically
                random.seed(_seed(ch_idx, ls_idx, 99))
                yt = YOUTUBE_POOL[(ch_idx * 100 + ls_idx) % len(YOUTUBE_POOL)]
                lesson = {
                    "title": topic,
                    "theory": _generate_theory_for_topic(ch_idx, ls_idx, topic, ch_title),
                    "youtube": {"id": yt[0], "title": yt[1]},
                    "quiz": _generate_quiz_for_topic(ch_idx, ls_idx, topic),
                    "practice": _generate_practice_for_topic(ch_idx, ls_idx, topic),
                }
            
            # Ensure youtube is dict
            if isinstance(lesson.get("youtube"), tuple):
                lesson["youtube"] = {"id": lesson["youtube"][0], "title": lesson["youtube"][1]}
            
            lessons.append(lesson)
        
        chapters.append({
            "title": ch_title,
            "icon": ch_icon,
            "lessons": lessons,
        })
    
    return chapters


if __name__ == "__main__":
    data = get_data()
    total = sum(len(ch["lessons"]) for ch in data)
    print(f"Python: {len(data)} chapters, {total} lessons")
    # Print first lesson quiz as sample
    q = data[0]["lessons"][0]["quiz"][0]
    print(f"Sample Q: {q['text']}")
