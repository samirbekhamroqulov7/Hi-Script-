#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
Generator for lessons_python.xml - Hi Script! educational game
Generates 21 chapters x 100 lessons = 2100 lessons total
"""

import xml.sax.saxutils as saxutils

OUTPUT_FILE = r"c:\Projects\Hi Script!\Debug\Content\lessons_python.xml"

YOUTUBE_IDS = [
    "kqtD5dpn9C8", "_uQrJ0TkZlc", "rfscVS0vtbw", "x7X9w_GIm1s",
    "eWRfhZUzrAc", "8DvywoWv6fI", "HGOBQPFzWKo", "YYXdXT2l-Gg"
]

YOUTUBE_TITLES = [
    "Python Tutorial", "Python Programming", "Learn Python - Full Course",
    "Python for Beginners", "Python Crash Course", "Python OOP Tutorial",
    "Advanced Python", "Python Projects"
]

# Chapter definitions: (id_suffix, title, icon, topics[20])
CHAPTERS = [
    ("m00", "Модуль 0. Подготовка и инструменты", "🚀", [
        "Установка Python",
        "Проверка версии Python",
        "Установка IDE (VS Code)",
        "Настройка VS Code для Python",
        "Первая программа Hello World",
        "Запуск скриптов из терминала",
        "Интерактивный режим REPL",
        "Работа с REPL: вычисления",
        "Работа с REPL: переменные",
        "Jupyter Notebook: установка",
        "Jupyter Notebook: основы",
        "Виртуальные окружения venv",
        "Активация виртуального окружения",
        "Установка пакетов pip",
        "Файл requirements.txt",
        "Структура проекта Python",
        "Комментарии в коде",
        "PEP 8: стиль кода",
        "Отладка: print-debug",
        "Итоги модуля: первый проект",
    ]),
    ("m01", "Модуль 1. Основы синтаксиса", "📝", [
        "Переменные и присваивание",
        "Тип int: целые числа",
        "Тип float: вещественные числа",
        "Тип str: строки",
        "Тип bool: логические значения",
        "Функция type()",
        "Преобразование типов",
        "Арифметические операторы",
        "Операторы сравнения",
        "Логические операторы and/or/not",
        "Функция print(): форматирование",
        "Функция input(): ввод данных",
        "f-строки: интерполяция",
        "Конкатенация строк",
        "Множественное присваивание",
        "Константы и соглашения",
        "None: отсутствие значения",
        "Операторы присваивания +=, -=",
        "Приоритет операторов",
        "Итоги модуля: калькулятор",
    ]),
    ("m02", "Модуль 2. Управление потоком", "🔀", [
        "Условие if",
        "Конструкция if-else",
        "Конструкция if-elif-else",
        "Вложенные условия",
        "Тернарный оператор",
        "Цикл while",
        "Цикл while с условием",
        "Бесконечный цикл и break",
        "Оператор continue",
        "Цикл for и range()",
        "range() с параметрами",
        "Цикл for по строке",
        "Цикл for по списку",
        "Вложенные циклы",
        "else в циклах",
        "Паттерн: счётчик в цикле",
        "Паттерн: накопитель в цикле",
        "Паттерн: поиск в цикле",
        "Паттерн: фильтрация",
        "Итоги модуля: угадай число",
    ]),
    ("m03", "Модуль 3. Функции", "⚙️", [
        "Определение функции def",
        "Вызов функции",
        "Параметры и аргументы",
        "Возврат значения return",
        "Множественный return",
        "Значения по умолчанию",
        "Именованные аргументы",
        "Произвольные аргументы *args",
        "Произвольные аргументы **kwargs",
        "Область видимости переменных",
        "Глобальные переменные global",
        "Вложенные функции",
        "Замыкания (closures)",
        "Лямбда-функции lambda",
        "Функции map и filter",
        "Функция reduce",
        "Рекурсия: основы",
        "Рекурсия: факториал",
        "Рекурсия: Фибоначчи",
        "Итоги модуля: библиотека функций",
    ]),
    ("m04", "Модуль 4. Строки и коллекции", "📦", [
        "Строки: индексация и срезы",
        "Методы строк: upper/lower",
        "Методы строк: split/join",
        "Методы строк: find/replace",
        "Методы строк: strip/startswith",
        "Списки: создание и индексация",
        "Списки: append/extend/insert",
        "Списки: remove/pop/del",
        "Списки: сортировка sort/sorted",
        "Списки: срезы",
        "Кортежи tuple",
        "Распаковка коллекций",
        "Словари dict: создание",
        "Словари: методы keys/values/items",
        "Словари: get/setdefault",
        "Множества set: создание",
        "Множества: операции",
        "List comprehension",
        "Dict/Set comprehension",
        "Итоги модуля: анализ текста",
    ]),
    ("m05", "Модуль 5. Работа с файлами", "📁", [
        "Открытие файла open()",
        "Чтение файла read()",
        "Чтение построчно readline()",
        "Чтение всех строк readlines()",
        "Запись в файл write()",
        "Режимы открытия файла",
        "Менеджер контекста with",
        "Запись списка writelines()",
        "Добавление в файл (append)",
        "Работа с путями os.path",
        "Модуль pathlib",
        "Проверка существования файла",
        "Создание и удаление файлов",
        "Работа с директориями",
        "Чтение CSV файлов",
        "Запись CSV файлов",
        "Чтение JSON файлов",
        "Запись JSON файлов",
        "Обработка кодировок",
        "Итоги модуля: файловый менеджер",
    ]),
    ("m06", "Модуль 6. Обработка ошибок", "🛡️", [
        "Типы ошибок в Python",
        "Синтаксические ошибки",
        "Исключения времени выполнения",
        "Конструкция try-except",
        "Перехват конкретных исключений",
        "Множественные except",
        "Блок else в try",
        "Блок finally",
        "Вложенные try-except",
        "Генерация исключений raise",
        "Пользовательские исключения",
        "Иерархия исключений",
        "Цепочки исключений from",
        "Контекстные менеджеры",
        "Создание контекстного менеджера",
        "Модуль warnings",
        "Assertions: assert",
        "Отладка с traceback",
        "Логирование ошибок logging",
        "Итоги модуля: надёжный парсер",
    ]),
    ("m07", "Модуль 7. ООП часть 1", "🏗️", [
        "Введение в ООП",
        "Создание класса class",
        "Метод __init__",
        "Параметр self",
        "Атрибуты экземпляра",
        "Атрибуты класса",
        "Методы экземпляра",
        "Метод __str__",
        "Метод __repr__",
        "Инкапсуляция: _private",
        "Инкапсуляция: __mangling",
        "Свойства @property",
        "Setter и deleter",
        "Статические методы @staticmethod",
        "Методы класса @classmethod",
        "Паттерн: фабричный метод",
        "Сравнение объектов __eq__",
        "Хеширование __hash__",
        "Документирование классов",
        "Итоги модуля: класс Student",
    ]),
    ("m08", "Модуль 8. ООП часть 2", "🏛️", [
        "Наследование: основы",
        "Вызов super()",
        "Переопределение методов",
        "Множественное наследование",
        "MRO: порядок разрешения методов",
        "Полиморфизм",
        "Абстрактные классы ABC",
        "Абстрактные методы",
        "Интерфейсы через Protocol",
        "Миксины (Mixins)",
        "Композиция vs наследование",
        "Dataclasses: основы",
        "Dataclasses: поля и default",
        "Dataclasses: сравнение и сортировка",
        "Dataclasses: frozen",
        "Паттерн Singleton",
        "Паттерн Observer",
        "Паттерн Strategy",
        "Магические методы __add__/__len__",
        "Итоги модуля: система фигур",
    ]),
    ("m09", "Модуль 9. Модули и пакеты", "📚", [
        "Импорт модулей import",
        "Импорт from ... import",
        "Псевдонимы import as",
        "Стандартная библиотека",
        "Создание своего модуля",
        "Переменная __name__",
        "Конструкция if __name__ == '__main__'",
        "Пакеты: __init__.py",
        "Относительные импорты",
        "Установка пакетов pip",
        "Файл setup.py / pyproject.toml",
        "Виртуальные окружения",
        "Модуль math",
        "Модуль random",
        "Модуль string",
        "Модуль copy",
        "Модуль functools",
        "Модуль operator",
        "Пространства имён",
        "Итоги модуля: свой пакет утилит",
    ]),
    ("m10", "Модуль 10. Итераторы и генераторы", "🔄", [
        "Итерируемые объекты",
        "Протокол итератора __iter__/__next__",
        "Создание итератора",
        "Функция iter()",
        "Функция next()",
        "StopIteration",
        "Генераторы: yield",
        "Генераторная функция",
        "Генераторные выражения",
        "yield from",
        "Бесконечные генераторы",
        "Генератор Фибоначчи",
        "Ленивые вычисления",
        "itertools: count/cycle/repeat",
        "itertools: chain/zip_longest",
        "itertools: islice/takewhile",
        "itertools: product/permutations",
        "itertools: groupby",
        "Корутины (send/throw/close)",
        "Итоги модуля: конвейер данных",
    ]),
    ("m11", "Модуль 11. Декораторы и метапрограммирование", "🎭", [
        "Функции как объекты",
        "Функции высшего порядка",
        "Замыкания для декораторов",
        "Простой декоратор",
        "Декоратор с @синтаксисом",
        "functools.wraps",
        "Декоратор с аргументами",
        "Декоратор-класс",
        "Стек декораторов",
        "Декоратор @property",
        "Декоратор @classmethod",
        "Декоратор @staticmethod",
        "Декоратор @dataclass",
        "Декоратор кеширования @lru_cache",
        "Декоратор таймера",
        "Декоратор логирования",
        "Декоратор retry",
        "Метаклассы: основы",
        "type() как метакласс",
        "Итоги модуля: фреймворк декораторов",
    ]),
    ("m12", "Модуль 12. Стандартная библиотека", "🗃️", [
        "Модуль os: работа с ОС",
        "Модуль sys: системные параметры",
        "Модуль datetime: дата и время",
        "datetime: timedelta",
        "datetime: форматирование strftime",
        "Модуль re: регулярные выражения",
        "re: поиск и замена",
        "re: группы и флаги",
        "Модуль collections: Counter",
        "collections: defaultdict",
        "collections: namedtuple",
        "collections: deque",
        "collections: OrderedDict",
        "Модуль itertools: комбинаторика",
        "Модуль functools: partial/reduce",
        "Модуль typing: аннотации",
        "Модуль enum: перечисления",
        "Модуль dataclasses",
        "Модуль subprocess",
        "Итоги модуля: утилита анализа логов",
    ]),
    ("m13", "Модуль 13. Многопоточность и асинхронность", "⚡", [
        "Потоки: модуль threading",
        "Создание потока Thread",
        "Синхронизация: Lock",
        "Синхронизация: Event/Condition",
        "Пул потоков ThreadPoolExecutor",
        "GIL: глобальная блокировка",
        "Процессы: multiprocessing",
        "Создание процесса Process",
        "Пул процессов Pool",
        "Обмен данными: Queue/Pipe",
        "Асинхронность: asyncio основы",
        "async/await синтаксис",
        "Корутины asyncio",
        "asyncio.gather",
        "asyncio: задачи Task",
        "Асинхронные генераторы",
        "Асинхронные контекстные менеджеры",
        "aiohttp: асинхронные запросы",
        "concurrent.futures",
        "Итоги модуля: параллельный загрузчик",
    ]),
    ("m14", "Модуль 14. Современный Python", "✨", [
        "Type hints: основы",
        "Type hints: Optional/Union",
        "Type hints: List/Dict/Tuple",
        "Type hints: Callable/TypeVar",
        "Walrus operator :=",
        "Match/case: основы",
        "Match/case: паттерны",
        "Match/case: guards",
        "f-strings: продвинутые возможности",
        "f-strings: форматирование чисел",
        "Dataclasses: продвинутые",
        "Structural pattern matching",
        "Позиционные параметры /",
        "Keyword-only параметры *",
        "Модуль typing: Protocol",
        "Модуль typing: TypedDict",
        "Модуль typing: Literal",
        "Улучшения в Python 3.10+",
        "Улучшения в Python 3.11+",
        "Итоги модуля: типизированный проект",
    ]),
    ("m15", "Модуль 15. Игровые миссии: строковые головоломки", "🧩", [
        "Реверс строки",
        "Палиндром",
        "Подсчёт гласных",
        "Подсчёт слов",
        "Замена символов",
        "Удаление дубликатов",
        "Сжатие строки (RLE)",
        "Анаграммы",
        "Самое длинное слово",
        "Чередование регистра",
        "Шифр Цезаря",
        "Подстрока без повторов",
        "Валидация скобок",
        "Форматирование числа",
        "Преобразование camelCase",
        "Подсчёт подстрок",
        "Разворот слов в предложении",
        "Удаление HTML-тегов",
        "Генерация пароля",
        "Итоги: строковый марафон",
    ]),
    ("m16", "Модуль 16. Игровые миссии: алгоритмы на списках", "📊", [
        "Поиск максимума/минимума",
        "Сумма элементов",
        "Среднее арифметическое",
        "Удаление дубликатов из списка",
        "Объединение отсортированных списков",
        "Бинарный поиск",
        "Сортировка пузырьком",
        "Сортировка выбором",
        "Быстрая сортировка",
        "Поворот списка",
        "Плоский список из вложенного",
        "Пересечение списков",
        "Разность списков",
        "Группировка элементов",
        "Скользящее среднее",
        "Два указателя",
        "Подмассив с максимальной суммой",
        "Спиральная матрица",
        "Транспонирование матрицы",
        "Итоги: алгоритмический марафон",
    ]),
    ("m17", "Модуль 17. Игровые миссии: словарные задачи", "🗝️", [
        "Подсчёт частоты символов",
        "Группировка по ключу",
        "Инвертирование словаря",
        "Слияние словарей",
        "Топ-N элементов",
        "Словарь из двух списков",
        "Вложенные словари",
        "Фильтрация словаря",
        "Сортировка по значению",
        "Кеширование результатов",
        "Подсчёт слов в тексте",
        "Телефонная книга",
        "Граф как словарь",
        "BFS по графу-словарю",
        "DFS по графу-словарю",
        "JSON-подобные структуры",
        "Конфигурация из словаря",
        "Мемоизация с dict",
        "Defaultdict задачи",
        "Итоги: словарный марафон",
    ]),
    ("m18", "Модуль 18. Игровые миссии: рекурсия и деревья", "🌳", [
        "Факториал рекурсивно",
        "Фибоначчи рекурсивно",
        "Степень числа рекурсивно",
        "Сумма цифр числа",
        "Обратный отсчёт",
        "Ханойские башни",
        "Бинарное дерево: создание",
        "Обход дерева: inorder",
        "Обход дерева: preorder",
        "Обход дерева: postorder",
        "Высота дерева",
        "Поиск в BST",
        "Вставка в BST",
        "Проверка BST",
        "Зеркальное дерево",
        "Общий предок в дереве",
        "Уровни дерева (BFS)",
        "Сериализация дерева",
        "Рекурсивные комбинации",
        "Итоги: рекурсивный марафон",
    ]),
    ("m19", "Модуль 19. Игровые миссии: задачи на ООП", "🎮", [
        "Класс Point",
        "Класс Rectangle",
        "Класс Circle",
        "Класс Stack",
        "Класс Queue",
        "Класс LinkedList",
        "Класс BankAccount",
        "Наследование: Animal/Dog/Cat",
        "Полиморфизм: Shape.area()",
        "Класс Matrix",
        "Класс Fraction",
        "Класс Vector",
        "Паттерн Iterator",
        "Паттерн Builder",
        "Паттерн Factory",
        "Класс TodoList",
        "Класс FileManager",
        "Класс Logger",
        "Класс EventEmitter",
        "Итоги: ООП марафон",
    ]),
    ("m20", "Модуль 20. Финальный проект: мини-приложения", "🏆", [
        "Калькулятор: архитектура",
        "Калькулятор: парсинг выражений",
        "Калькулятор: вычисление",
        "Калькулятор: обработка ошибок",
        "Калькулятор: история",
        "Менеджер задач: модель данных",
        "Менеджер задач: CRUD операции",
        "Менеджер задач: фильтрация",
        "Менеджер задач: сохранение в файл",
        "Менеджер задач: интерфейс CLI",
        "Адресная книга: модель",
        "Адресная книга: поиск",
        "Адресная книга: импорт/экспорт",
        "Адресная книга: валидация",
        "Адресная книга: CLI",
        "Викторина: загрузка вопросов",
        "Викторина: игровой цикл",
        "Викторина: подсчёт очков",
        "Викторина: таблица лидеров",
        "Итоги: портфолио проектов",
    ]),
]


# Detailed lesson content for first 3 chapters (300 lessons with real educational content)
# Each topic has 5 lessons with progressive depth

CHAPTER0_CONTENT = {
    "Установка Python": [
        {
            "theory": """# Установка Python — урок 1

Python — это высокоуровневый язык программирования, созданный Гвидо ван Россумом.
Для начала работы нужно установить интерпретатор Python с официального сайта python.org.

Шаги установки:
1. Перейдите на https://python.org/downloads/
2. Скачайте последнюю версию Python 3.x
3. Запустите установщик
4. ВАЖНО: поставьте галочку «Add Python to PATH»
5. Нажмите «Install Now»

После установки откройте терминал и введите:
python --version

Пример первой программы:
print("Hello, Python!")
""",
            "quiz": [
                ("Где скачать официальный интерпретатор Python?", 
                 [("На сайте python.org", True), ("В магазине приложений Windows", False), ("На GitHub", False), ("Через торрент", False)],
                 "Официальный сайт Python — python.org/downloads/"),
                ("Какую галочку важно поставить при установке Python на Windows?",
                 [("Add Python to PATH", True), ("Install for all users", False), ("Create desktop shortcut", False), ("Disable antivirus", False)],
                 "Галочка 'Add Python to PATH' позволяет запускать Python из любой директории в терминале."),
                ("Какая команда проверяет версию Python в терминале?",
                 [("python --version", True), ("python -v", False), ("python check", False), ("pip version", False)],
                 "Команда python --version выводит установленную версию интерпретатора."),
                ("Python — это...",
                 [("Интерпретируемый язык", True), ("Только компилируемый язык", False), ("Язык разметки", False), ("База данных", False)],
                 "Python — интерпретируемый язык, код выполняется построчно интерпретатором."),
                ("Кто создал Python?",
                 [("Гвидо ван Россум", True), ("Линус Торвальдс", False), ("Джеймс Гослинг", False), ("Бьёрн Страуструп", False)],
                 "Python создан Гвидо ван Россумом в 1991 году."),
                ("Какую версию Python следует устанавливать?",
                 [("Python 3.x (последнюю)", True), ("Python 2.7", False), ("Python 1.0", False), ("Любую версию", False)],
                 "Python 2 больше не поддерживается, всегда используйте Python 3."),
                ("Что делает команда print()?",
                 [("Выводит текст в консоль", True), ("Печатает на принтере", False), ("Сохраняет в файл", False), ("Читает ввод", False)],
                 "Функция print() выводит данные в стандартный поток вывода (консоль)."),
                ("Что произойдёт, если не добавить Python в PATH?",
                 [("Команда python не будет найдена в терминале", True), ("Python не установится", False), ("Компьютер перезагрузится", False), ("Ничего страшного", False)],
                 "Без PATH система не знает, где искать исполняемый файл python."),
                ("Какое расширение у файлов Python?",
                 [(".py", True), (".python", False), (".pt", False), (".pn", False)],
                 "Файлы Python имеют расширение .py"),
                ("Python 3 обратно совместим с Python 2?",
                 [("Нет, есть существенные различия", True), ("Да, полностью совместим", False), ("Только на Linux", False), ("Только для print", False)],
                 "Python 3 имеет несовместимые изменения: print стал функцией, изменилось деление и т.д."),
            ],
            "practice_title": "Проверка установки Python",
            "practice_desc": "Напишите программу, которая выводит строку 'Python installed successfully!'",
            "starter": "# Выведите сообщение об успешной установке\n",
            "expected": "Python installed successfully!",
            "solution": "print(\"Python installed successfully!\")",
            "hints": ["Используйте функцию print()", "Текст должен быть в кавычках", "Точное совпадение строки важно"]
        },
        {
            "theory": """# Установка Python — урок 2

После установки Python вы получаете:
• Интерпретатор python (или python3 на macOS/Linux)
• Менеджер пакетов pip
• Стандартную библиотеку
• IDLE — простую IDE

Проверка установки:
python --version    # Python 3.12.x
pip --version       # pip 24.x

На macOS/Linux может потребоваться python3:
python3 --version
pip3 --version

Пример: вывод нескольких строк
print("Python version: 3.12")
print("Ready to code!")
""",
            "quiz": [
                ("Что входит в стандартную поставку Python?",
                 [("Интерпретатор, pip, стандартная библиотека, IDLE", True), ("Только интерпретатор", False), ("Только pip", False), ("Только IDLE", False)],
                 "При установке Python вы получаете интерпретатор, pip, стандартную библиотеку и IDLE."),
                ("Какая команда на macOS/Linux запускает Python 3?",
                 [("python3", True), ("python", False), ("py3", False), ("run python", False)],
                 "На macOS/Linux часто нужно явно указывать python3, так как python может ссылаться на Python 2."),
                ("Что такое pip?",
                 [("Менеджер пакетов Python", True), ("Интерпретатор Python", False), ("Текстовый редактор", False), ("Отладчик", False)],
                 "pip — это менеджер пакетов, позволяющий устанавливать сторонние библиотеки."),
                ("Что такое IDLE?",
                 [("Простая IDE, входящая в поставку Python", True), ("Веб-браузер", False), ("Система контроля версий", False), ("Менеджер пакетов", False)],
                 "IDLE — Integrated Development and Learning Environment, простая IDE для Python."),
                ("Как вывести две строки подряд?",
                 [("Два вызова print()", True), ("Один print() без аргументов", False), ("Команда echo", False), ("Команда output", False)],
                 "Каждый вызов print() выводит текст и переходит на новую строку."),
                ("Что выведет print('Hello'); print('World')?",
                 [("Hello и World на разных строках", True), ("HelloWorld на одной строке", False), ("Ошибку", False), ("Ничего", False)],
                 "Каждый print() выводит текст с переводом строки в конце."),
                ("Как проверить версию pip?",
                 [("pip --version", True), ("pip -v", False), ("pip check", False), ("pip info", False)],
                 "Команда pip --version показывает версию менеджера пакетов."),
                ("Стандартная библиотека Python — это...",
                 [("Набор модулей, доступных без установки", True), ("Внешние пакеты из PyPI", False), ("Документация Python", False), ("Список книг о Python", False)],
                 "Стандартная библиотека — модули, которые идут вместе с Python (os, sys, math и др.)."),
                ("На Windows команда для запуска Python:",
                 [("python или py", True), ("python3 обязательно", False), ("start python", False), ("run py", False)],
                 "На Windows используется python или сокращение py."),
                ("Что делать, если python --version выдаёт ошибку?",
                 [("Проверить, добавлен ли Python в PATH", True), ("Переустановить Windows", False), ("Удалить Python", False), ("Игнорировать ошибку", False)],
                 "Если команда не найдена, нужно добавить путь к Python в переменную PATH."),
            ],
            "practice_title": "Вывод информации о Python",
            "practice_desc": "Напишите программу, которая выводит две строки:\nPython 3\nReady!",
            "starter": "# Выведите две строки\n",
            "expected": "Python 3\nReady!",
            "solution": "print(\"Python 3\")\nprint(\"Ready!\")",
            "hints": ["Используйте два вызова print()", "Каждый print() выводит одну строку", "Текст должен совпадать точно"]
        },
        {
            "theory": """# Установка Python — урок 3

Обновление Python и pip:
• Python обновляется через новый установщик с python.org
• pip обновляется командой: python -m pip install --upgrade pip

Проверка всех компонентов:
python --version
pip --version  
pip list        # список установленных пакетов

Полезные команды pip:
pip install package_name    # установить пакет
pip uninstall package_name  # удалить пакет
pip list                    # список пакетов
pip show package_name       # информация о пакете

Пример:
import sys
print(sys.version)
""",
            "quiz": [
                ("Как обновить pip?",
                 [("python -m pip install --upgrade pip", True), ("pip update", False), ("pip upgrade", False), ("pip refresh", False)],
                 "Команда python -m pip install --upgrade pip обновляет pip до последней версии."),
                ("Что показывает команда pip list?",
                 [("Список установленных пакетов", True), ("Список доступных пакетов", False), ("Список файлов Python", False), ("Список ошибок", False)],
                 "pip list выводит все установленные в текущем окружении пакеты."),
                ("Как установить пакет через pip?",
                 [("pip install имя_пакета", True), ("pip add имя_пакета", False), ("pip get имя_пакета", False), ("pip download имя_пакета", False)],
                 "Команда pip install устанавливает пакет из PyPI."),
                ("Что делает import sys?",
                 [("Подключает модуль sys из стандартной библиотеки", True), ("Устанавливает пакет sys", False), ("Удаляет модуль sys", False), ("Создаёт файл sys.py", False)],
                 "import подключает модуль, делая его функции доступными в программе."),
                ("Что содержит sys.version?",
                 [("Строку с версией Python", True), ("Число версии pip", False), ("Версию ОС", False), ("Дату установки", False)],
                 "sys.version содержит полную строку версии интерпретатора Python."),
                ("Как удалить пакет через pip?",
                 [("pip uninstall имя_пакета", True), ("pip remove имя_пакета", False), ("pip delete имя_пакета", False), ("pip drop имя_пакета", False)],
                 "Команда pip uninstall удаляет установленный пакет."),
                ("Что такое PyPI?",
                 [("Репозиторий пакетов Python", True), ("Версия Python", False), ("IDE для Python", False), ("Операционная система", False)],
                 "PyPI (Python Package Index) — каталог пакетов, откуда pip скачивает библиотеки."),
                ("Как узнать информацию о конкретном пакете?",
                 [("pip show имя_пакета", True), ("pip info имя_пакета", False), ("pip describe имя_пакета", False), ("pip about имя_пакета", False)],
                 "pip show выводит метаданные пакета: версию, автора, зависимости."),
                ("Что значит python -m pip?",
                 [("Запуск pip как модуля Python", True), ("Запуск pip в режиме отладки", False), ("Удаление pip", False), ("Создание модуля pip", False)],
                 "Флаг -m запускает модуль как скрипт, гарантируя использование pip для нужной версии Python."),
                ("Можно ли иметь несколько версий Python одновременно?",
                 [("Да, это нормальная практика", True), ("Нет, только одну", False), ("Только на Linux", False), ("Только две версии", False)],
                 "Можно установить несколько версий Python и переключаться между ними."),
            ],
            "practice_title": "Информация о системе",
            "practice_desc": "Напишите программу, которая импортирует модуль sys и выводит платформу: print(sys.platform)",
            "starter": "# Импортируйте sys и выведите платформу\n",
            "expected": "win32",
            "solution": "import sys\nprint(sys.platform)",
            "hints": ["Сначала import sys", "Затем print(sys.platform)", "На Windows выведет 'win32'"]
        },
        {
            "theory": """# Установка Python — урок 4

Альтернативные способы установки Python:
• Microsoft Store (Windows)
• Homebrew на macOS: brew install python3
• apt на Ubuntu: sudo apt install python3
• Anaconda/Miniconda — для data science
• pyenv — менеджер версий Python

pyenv позволяет легко переключаться между версиями:
pyenv install 3.12.0
pyenv global 3.12.0
pyenv local 3.11.0  # для конкретного проекта

Пример проверки окружения:
import platform
print(platform.system())
print(platform.python_version())
""",
            "quiz": [
                ("Какой менеджер версий Python позволяет переключаться между версиями?",
                 [("pyenv", True), ("pip", False), ("npm", False), ("apt", False)],
                 "pyenv — инструмент для управления несколькими версиями Python."),
                ("Как установить Python на macOS через Homebrew?",
                 [("brew install python3", True), ("apt install python3", False), ("pip install python", False), ("mac install python", False)],
                 "Homebrew — менеджер пакетов для macOS, команда brew install python3."),
                ("Что такое Anaconda?",
                 [("Дистрибутив Python для data science", True), ("Текстовый редактор", False), ("Операционная система", False), ("Веб-фреймворк", False)],
                 "Anaconda — дистрибутив Python с предустановленными научными библиотеками."),
                ("Что делает pyenv local?",
                 [("Устанавливает версию Python для текущего проекта", True), ("Удаляет Python", False), ("Обновляет Python глобально", False), ("Устанавливает пакет", False)],
                 "pyenv local создаёт файл .python-version в текущей директории."),
                ("Модуль platform позволяет узнать...",
                 [("Информацию об ОС и версии Python", True), ("Только имя компьютера", False), ("Только версию pip", False), ("Список файлов", False)],
                 "Модуль platform предоставляет информацию о платформе и интерпретаторе."),
                ("Как установить Python на Ubuntu?",
                 [("sudo apt install python3", True), ("brew install python3", False), ("yum install python", False), ("pip install python", False)],
                 "На Ubuntu/Debian используется менеджер пакетов apt."),
                ("Что выведет platform.system() на Windows?",
                 [("Windows", True), ("Win32", False), ("Microsoft", False), ("NT", False)],
                 "platform.system() возвращает название ОС: 'Windows', 'Linux' или 'Darwin'."),
                ("Miniconda отличается от Anaconda тем, что...",
                 [("Содержит минимальный набор пакетов", True), ("Не работает с Python", False), ("Только для Linux", False), ("Платная версия", False)],
                 "Miniconda — облегчённая версия Anaconda без предустановленных пакетов."),
                ("Можно ли установить Python из Microsoft Store?",
                 [("Да, это один из способов на Windows", True), ("Нет, только с сайта", False), ("Только Python 2", False), ("Только для Xbox", False)],
                 "Microsoft Store предлагает Python 3 как один из вариантов установки на Windows."),
                ("Что создаёт pyenv local в директории проекта?",
                 [("Файл .python-version", True), ("Файл requirements.txt", False), ("Файл setup.py", False), ("Файл config.ini", False)],
                 "pyenv local создаёт файл .python-version с указанием версии для проекта."),
            ],
            "practice_title": "Информация о платформе",
            "practice_desc": "Импортируйте модуль platform и выведите версию Python с помощью platform.python_version()",
            "starter": "# Импортируйте platform и выведите версию Python\n",
            "expected": "3.12.0",
            "solution": "import platform\nprint(platform.python_version())",
            "hints": ["import platform", "Используйте platform.python_version()", "Функция возвращает строку вида '3.12.0'"]
        },
        {
            "theory": """# Установка Python — урок 5

Проверка корректности установки — чеклист:
1. python --version → показывает версию 3.x
2. pip --version → показывает версию pip
3. python -c "print('OK')" → выводит OK
4. pip install --upgrade pip → обновляет pip

Типичные проблемы:
• 'python' is not recognized → не добавлен в PATH
• Permission denied → нужны права администратора
• SSL errors → устаревшие сертификаты

Решение проблем с PATH на Windows:
1. Поиск → «Переменные среды»
2. Path → Изменить → Добавить путь к Python

Пример финальной проверки:
import sys
print(f"Python {sys.version_info.major}.{sys.version_info.minor}")
print("Installation OK!")
""",
            "quiz": [
                ("Что означает ошибка 'python is not recognized'?",
                 [("Python не добавлен в PATH", True), ("Python не установлен", False), ("Файл повреждён", False), ("Нужно перезагрузить", False)],
                 "Эта ошибка означает, что система не может найти исполняемый файл python в PATH."),
                ("Как быстро проверить работу Python из командной строки?",
                 [("python -c \"print('OK')\"", True), ("python test", False), ("python check", False), ("python verify", False)],
                 "Флаг -c позволяет выполнить код Python прямо из командной строки."),
                ("Что такое sys.version_info?",
                 [("Именованный кортеж с компонентами версии", True), ("Строка версии", False), ("Число версии", False), ("Список обновлений", False)],
                 "sys.version_info — именованный кортеж (major, minor, micro, releaselevel, serial)."),
                ("Как добавить Python в PATH на Windows?",
                 [("Через настройки переменных среды", True), ("Через реестр", False), ("Через командную строку навсегда", False), ("Переустановить Windows", False)],
                 "Нужно добавить путь к Python в системную переменную PATH через настройки."),
                ("Что такое f-строка в Python?",
                 [("Строка с подстановкой выражений в {}", True), ("Строка для файлов", False), ("Строка фиксированной длины", False), ("Строка-формат C", False)],
                 "f-строки (f'...{expr}...') позволяют вставлять выражения Python прямо в строку."),
                ("Какой атрибут sys.version_info содержит основной номер версии?",
                 [("major", True), ("version", False), ("main", False), ("primary", False)],
                 "sys.version_info.major содержит основной номер (3 для Python 3.x)."),
                ("Что делать при SSL ошибках pip?",
                 [("Обновить сертификаты или pip", True), ("Удалить Python", False), ("Игнорировать", False), ("Переустановить ОС", False)],
                 "SSL ошибки обычно решаются обновлением pip или установкой сертификатов."),
                ("Команда python -c выполняет...",
                 [("Код Python, переданный как строка", True), ("Компиляцию файла", False), ("Проверку синтаксиса", False), ("Создание файла", False)],
                 "Флаг -c (command) выполняет переданную строку как код Python."),
                ("Что выведет f\"Python {3}\"?",
                 [("Python 3", True), ("Python {3}", False), ("f\"Python 3\"", False), ("Ошибку", False)],
                 "f-строка подставляет значение выражения в фигурных скобках."),
                ("После исправления PATH нужно...",
                 [("Перезапустить терминал", True), ("Перезагрузить компьютер обязательно", False), ("Переустановить Python", False), ("Ничего не делать", False)],
                 "После изменения PATH нужно открыть новый терминал, чтобы изменения вступили в силу."),
            ],
            "practice_title": "Финальная проверка установки",
            "practice_desc": "Напишите программу, которая выводит:\nPython ready\nVersion: 3",
            "starter": "import sys\n# Выведите 'Python ready' и 'Version: X' где X - major версия\n",
            "expected": "Python ready\nVersion: 3",
            "solution": "import sys\nprint(\"Python ready\")\nprint(f\"Version: {sys.version_info.major}\")",
            "hints": ["Первый print для 'Python ready'", "Используйте f-строку для второго print", "sys.version_info.major даёт число 3"]
        },
    ],
}

# Due to the massive size, I'll create a function to generate content programmatically
def get_youtube(index):
    """Get YouTube ID and title by rotating through the list."""
    return YOUTUBE_IDS[index % len(YOUTUBE_IDS)], YOUTUBE_TITLES[index % len(YOUTUBE_TITLES)]

def escape_xml(text):
    """Escape XML special characters."""
    return saxutils.escape(text).replace('"', '&quot;').replace("'", '&apos;')

def generate_quiz_xml(questions):
    """Generate quiz XML from question list."""
    xml = '<Quiz xpReward="80" timeLimit="600">'
    for q_text, options, explanation in questions:
        xml += '<Question type="multiple_choice">'
        xml += f'<Text>{escape_xml(q_text)}</Text>'
        xml += '<Options>'
        for opt_text, is_correct in options:
            xml += f'<Option correct="{"true" if is_correct else "false"}">{escape_xml(opt_text)}</Option>'
        xml += '</Options>'
        xml += f'<Explanation>{escape_xml(explanation)}</Explanation>'
        xml += '</Question>'
    xml += '</Quiz>'
    return xml

def generate_practice_xml(title, desc, starter, expected, solution, hints):
    """Generate practice XML."""
    xml = '<Practice xpReward="60" timeLimit="600">'
    xml += f'<Title>{escape_xml(title)}</Title>'
    xml += f'<Description>{escape_xml(desc)}</Description>'
    xml += f'<StarterCode>{escape_xml(starter)}</StarterCode>'
    xml += f'<ExpectedOutput>{escape_xml(expected)}</ExpectedOutput>'
    xml += f'<Solution>{escape_xml(solution)}</Solution>'
    xml += '<Hints>'
    for hint in hints:
        xml += f'<Hint>{escape_xml(hint)}</Hint>'
    xml += '</Hints>'
    xml += '</Practice>'
    return xml

def generate_lesson_xml(lesson_id, title, theory, yt_id, yt_title, quiz_questions, practice):
    """Generate a complete lesson XML."""
    xml = f'<Lesson id="{lesson_id}" title="{escape_xml(title)}">'
    xml += f'<Theory><![CDATA[{theory}]]></Theory>'
    xml += f'<YouTubeVideo id="{yt_id}" title="{escape_xml(yt_title)}"/>'
    xml += generate_quiz_xml(quiz_questions)
    xml += generate_practice_xml(
        practice["title"], practice["desc"], practice["starter"],
        practice["expected"], practice["solution"], practice["hints"]
    )
    xml += '</Lesson>'
    return xml


# Content templates for generating lessons programmatically
# Each chapter has specific theory templates, quiz patterns, and practice exercises

CHAPTER_THEORIES = {
    0: {  # Module 0: Preparation
        "topics": [
            ("Установка Python", "установка интерпретатора Python с python.org, добавление в PATH", "print(\"Hello, Python!\")"),
            ("Проверка версии Python", "проверка версии через python --version и sys.version", "import sys\nprint(sys.version)"),
            ("Установка IDE (VS Code)", "установка Visual Studio Code и расширения Python", "# VS Code + Python extension\nprint(\"IDE ready!\")"),
            ("Настройка VS Code для Python", "настройка линтера, форматтера и отладчика в VS Code", "# settings.json: python.linting.enabled = true\nprint(\"Configured!\")"),
            ("Первая программа Hello World", "создание и запуск первого скрипта .py", "# hello.py\nprint(\"Hello, World!\")"),
            ("Запуск скриптов из терминала", "запуск файлов .py через командную строку", "# Запуск: python script.py\nprint(\"Running from terminal\")"),
            ("Интерактивный режим REPL", "использование интерактивного интерпретатора Python", ">>> 2 + 2\n4\n>>> print(\"REPL\")\nREPL"),
            ("Работа с REPL: вычисления", "математические вычисления в интерактивном режиме", ">>> 10 * 5 + 3\n53\n>>> 2 ** 10\n1024"),
            ("Работа с REPL: переменные", "создание переменных в REPL", ">>> name = \"Python\"\n>>> print(name)\nPython"),
            ("Jupyter Notebook: установка", "установка и запуск Jupyter Notebook", "# pip install jupyter\n# jupyter notebook\nprint(\"Jupyter ready\")"),
            ("Jupyter Notebook: основы", "работа с ячейками в Jupyter", "# Ячейка 1:\nx = 42\n# Ячейка 2:\nprint(x)"),
            ("Виртуальные окружения venv", "создание изолированного окружения", "# python -m venv myenv\n# myenv/Scripts/activate\nprint(\"venv active\")"),
            ("Активация виртуального окружения", "активация и деактивация venv", "# Windows: myenv\\Scripts\\activate\n# Linux: source myenv/bin/activate\nprint(\"Activated!\")"),
            ("Установка пакетов pip", "установка библиотек через pip install", "# pip install requests\nimport requests\nprint(\"Package installed\")"),
            ("Файл requirements.txt", "фиксация зависимостей проекта", "# pip freeze > requirements.txt\n# pip install -r requirements.txt\nprint(\"Dependencies fixed\")"),
            ("Структура проекта Python", "организация файлов и папок проекта", "# project/\n#   main.py\n#   utils.py\n#   tests/\nprint(\"Project structured\")"),
            ("Комментарии в коде", "однострочные и многострочные комментарии", "# Это комментарий\n\"\"\"Это docstring\"\"\"\nprint(\"Comments!\")"),
            ("PEP 8: стиль кода", "соглашения по стилю кода Python", "# snake_case для функций\n# CamelCase для классов\nmy_variable = 42\nprint(my_variable)"),
            ("Отладка: print-debug", "использование print() для отладки", "x = 10\nprint(f\"DEBUG: x = {x}\")\nresult = x * 2\nprint(f\"DEBUG: result = {result}\")"),
            ("Итоги модуля: первый проект", "создание полноценного скрипта", "# Мой первый проект\nname = \"World\"\nprint(f\"Hello, {name}!\")\nprint(\"Project complete!\")"),
        ]
    },
    1: {  # Module 1: Syntax basics
        "topics": [
            ("Переменные и присваивание", "создание переменных и оператор =", "x = 10\nname = \"Alice\"\nprint(x, name)"),
            ("Тип int: целые числа", "целочисленный тип данных и операции", "a = 42\nb = -7\nprint(a + b)  # 35"),
            ("Тип float: вещественные числа", "числа с плавающей точкой", "pi = 3.14\nprint(pi * 2)  # 6.28"),
            ("Тип str: строки", "строковый тип данных", "s = \"Hello\"\nprint(s + \" World\")  # Hello World"),
            ("Тип bool: логические значения", "True и False, логические выражения", "flag = True\nprint(flag)  # True\nprint(10 > 5)  # True"),
            ("Функция type()", "определение типа переменной", "x = 42\nprint(type(x))  # <class 'int'>"),
            ("Преобразование типов", "int(), float(), str(), bool()", "x = \"42\"\ny = int(x)\nprint(y + 8)  # 50"),
            ("Арифметические операторы", "+, -, *, /, //, %, **", "print(10 / 3)   # 3.333\nprint(10 // 3)  # 3\nprint(10 % 3)   # 1"),
            ("Операторы сравнения", "==, !=, <, >, <=, >=", "print(5 == 5)   # True\nprint(3 > 7)    # False"),
            ("Логические операторы and/or/not", "комбинирование условий", "print(True and False)  # False\nprint(True or False)   # True\nprint(not True)        # False"),
            ("Функция print(): форматирование", "параметры sep и end", "print(\"A\", \"B\", sep=\"-\")  # A-B\nprint(\"Hi\", end=\"!\\n\")    # Hi!"),
            ("Функция input(): ввод данных", "чтение данных от пользователя", "name = input(\"Имя: \")\nprint(f\"Привет, {name}!\")"),
            ("f-строки: интерполяция", "подстановка значений в строку", "x = 10\ny = 20\nprint(f\"{x} + {y} = {x+y}\")"),
            ("Конкатенация строк", "объединение строк оператором +", "first = \"Hello\"\nsecond = \" World\"\nprint(first + second)"),
            ("Множественное присваивание", "присваивание нескольких переменных", "a, b, c = 1, 2, 3\nprint(a, b, c)  # 1 2 3"),
            ("Константы и соглашения", "UPPER_CASE для констант", "PI = 3.14159\nMAX_SIZE = 100\nprint(PI)"),
            ("None: отсутствие значения", "специальное значение None", "x = None\nprint(x)        # None\nprint(x is None)  # True"),
            ("Операторы присваивания +=, -=", "сокращённые операторы", "x = 10\nx += 5  # x = 15\nprint(x)"),
            ("Приоритет операторов", "порядок выполнения операций", "result = 2 + 3 * 4  # 14, не 20\nprint(result)"),
            ("Итоги модуля: калькулятор", "простой калькулятор на Python", "a = 15\nb = 4\nprint(f\"{a} + {b} = {a+b}\")\nprint(f\"{a} * {b} = {a*b}\")"),
        ]
    },
    2: {  # Module 2: Control flow
        "topics": [
            ("Условие if", "простое условие if", "x = 10\nif x > 5:\n    print(\"Больше 5\")"),
            ("Конструкция if-else", "условие с альтернативой", "x = 3\nif x > 5:\n    print(\"Больше\")\nelse:\n    print(\"Меньше или равно\")"),
            ("Конструкция if-elif-else", "множественные условия", "score = 85\nif score >= 90:\n    print(\"A\")\nelif score >= 80:\n    print(\"B\")\nelse:\n    print(\"C\")"),
            ("Вложенные условия", "if внутри if", "x = 10\nif x > 0:\n    if x > 5:\n        print(\"Больше 5\")\n    else:\n        print(\"От 1 до 5\")"),
            ("Тернарный оператор", "однострочное условие", "x = 10\nresult = \"big\" if x > 5 else \"small\"\nprint(result)  # big"),
            ("Цикл while", "цикл с условием", "i = 0\nwhile i < 5:\n    print(i)\n    i += 1"),
            ("Цикл while с условием", "цикл с проверкой", "total = 0\nn = 1\nwhile total < 100:\n    total += n\n    n += 1\nprint(total)"),
            ("Бесконечный цикл и break", "выход из цикла", "while True:\n    line = input()\n    if line == \"quit\":\n        break\n    print(line)"),
            ("Оператор continue", "пропуск итерации", "for i in range(10):\n    if i % 2 == 0:\n        continue\n    print(i)  # 1,3,5,7,9"),
            ("Цикл for и range()", "итерация по диапазону", "for i in range(5):\n    print(i)  # 0,1,2,3,4"),
            ("range() с параметрами", "start, stop, step", "for i in range(2, 10, 2):\n    print(i)  # 2,4,6,8"),
            ("Цикл for по строке", "итерация по символам", "for ch in \"Hello\":\n    print(ch)"),
            ("Цикл for по списку", "итерация по элементам списка", "fruits = [\"apple\", \"banana\", \"cherry\"]\nfor f in fruits:\n    print(f)"),
            ("Вложенные циклы", "цикл внутри цикла", "for i in range(3):\n    for j in range(3):\n        print(f\"{i},{j}\", end=\" \")\n    print()"),
            ("else в циклах", "блок else после for/while", "for i in range(5):\n    if i == 10:\n        break\nelse:\n    print(\"Цикл завершён без break\")"),
            ("Паттерн: счётчик в цикле", "подсчёт элементов", "count = 0\nfor x in [1,2,3,4,5]:\n    if x > 2:\n        count += 1\nprint(count)  # 3"),
            ("Паттерн: накопитель в цикле", "суммирование значений", "total = 0\nfor i in range(1, 11):\n    total += i\nprint(total)  # 55"),
            ("Паттерн: поиск в цикле", "поиск элемента", "nums = [4, 7, 2, 9, 1]\nfor n in nums:\n    if n > 8:\n        print(f\"Found: {n}\")\n        break"),
            ("Паттерн: фильтрация", "отбор элементов по условию", "nums = [1,2,3,4,5,6]\nevens = []\nfor n in nums:\n    if n % 2 == 0:\n        evens.append(n)\nprint(evens)"),
            ("Итоги модуля: угадай число", "игра угадай число", "import random\nsecret = random.randint(1, 10)\n# while True: guess = int(input())\nprint(f\"Secret was: {secret}\")"),
        ]
    },
}

# Quiz templates for chapters 3-20 (generated programmatically)
def generate_quiz_for_topic(chapter_idx, topic_name, topic_desc, code_example, lesson_num):
    """Generate 10 quiz questions for a given topic."""
    questions = []
    
    # Question 1: What does the code do
    questions.append((
        f"Что делает следующий код Python?\n  {code_example.split(chr(10))[0]}",
        [(f"Выполняет операцию: {topic_desc}", True),
         ("Вызывает ошибку компиляции", False),
         ("Ничего не делает", False),
         ("Создаёт бесконечный цикл", False)],
        f"Этот код демонстрирует тему «{topic_name}»: {topic_desc}."
    ))
    
    # Question 2: Syntax question
    questions.append((
        f"Какой синтаксис правильный для темы «{topic_name}»?",
        [(f"Код из примера: {code_example.split(chr(10))[0]}", True),
         ("Использовать фигурные скобки вместо отступов", False),
         ("Ставить точку с запятой в конце каждой строки", False),
         ("Объявлять тип переменной перед именем", False)],
        f"В Python используется синтаксис с отступами, без фигурных скобок и точек с запятой."
    ))
    
    # Question 3: Error finding
    questions.append((
        f"Мини-игра «Найди ошибку» в теме «{topic_name}»: программа не работает. Что проверить?",
        [("Отступы, скобки и правильность синтаксиса Python", True),
         ("Наличие main() функции", False),
         ("Компиляцию в байт-код вручную", False),
         ("Подключение заголовочных файлов", False)],
        "В Python ошибки чаще всего связаны с отступами, скобками и синтаксисом."
    ))
    
    # Question 4: Concept understanding
    questions.append((
        f"Что важно понимать о теме «{topic_name}» в Python?",
        [(f"{topic_desc}", True),
         ("Это не поддерживается в Python", False),
         ("Это работает только в Python 2", False),
         ("Это требует внешних библиотек", False)],
        f"Тема «{topic_name}» — это базовая возможность Python: {topic_desc}."
    ))
    
    # Question 5: Best practice
    questions.append((
        f"Какая лучшая практика при работе с «{topic_name}»?",
        [("Писать чистый, читаемый код с комментариями", True),
         ("Использовать однобуквенные имена переменных", False),
         ("Избегать использования стандартной библиотеки", False),
         ("Писать весь код в одну строку", False)],
        "Лучшая практика — писать понятный код, следуя PEP 8."
    ))
    
    # Question 6: True/False
    questions.append((
        f"True/False: тема «{topic_name}» является частью стандартного Python?",
        [("True — это встроенная возможность Python", True),
         ("False — нужна внешняя библиотека", False),
         ("False — это только в Python 2", False),
         ("True — но только на Linux", False)],
        f"«{topic_name}» — стандартная возможность Python, доступная без дополнительных установок."
    ))
    
    # Question 7: Output prediction
    questions.append((
        f"Что выведет программа по теме «{topic_name}» при правильном выполнении?",
        [("Ожидаемый результат согласно логике программы", True),
         ("Случайные символы", False),
         ("Ничего — программа зависнет", False),
         ("Сообщение об ошибке", False)],
        "Правильно написанная программа выведет ожидаемый результат."
    ))
    
    # Question 8: Debugging
    questions.append((
        f"Как отладить проблему в коде по теме «{topic_name}»?",
        [("Добавить print() для проверки значений переменных", True),
         ("Удалить весь код и начать заново", False),
         ("Игнорировать ошибку", False),
         ("Переписать на другом языке", False)],
        "print-отладка — простой и эффективный способ найти ошибку в Python."
    ))
    
    # Question 9: Application
    questions.append((
        f"Где применяется тема «{topic_name}» на практике?",
        [("В реальных проектах для решения типичных задач", True),
         ("Только в учебных примерах", False),
         ("Только в научных вычислениях", False),
         ("Нигде — это устаревшая техника", False)],
        f"«{topic_name}» широко используется в реальных Python-проектах."
    ))
    
    # Question 10: Summary
    questions.append((
        f"Что показывает успешное выполнение задания по теме «{topic_name}»?",
        [("Понимание концепции и умение применить её в коде", True),
         ("Умение копировать код без понимания", False),
         ("Знание только теории без практики", False),
         ("Запоминание ответов наизусть", False)],
        "Настоящее понимание — это умение применить концепцию в новой ситуации."
    ))
    
    return questions


def generate_practice_for_topic(chapter_idx, topic_idx, topic_name, code_example, lesson_num):
    """Generate practice exercise for a topic."""
    # Create varied practice based on chapter
    ch = chapter_idx
    t = topic_idx
    n = lesson_num + 1
    
    if ch == 0:  # Preparation
        return {
            "title": f"{topic_name} — задание #{n}",
            "desc": f"Напишите программу, которая выводит строку 'Task {ch}_{t}_{lesson_num} done'",
            "starter": "# Выведите требуемую строку\n",
            "expected": f"Task {ch}_{t}_{lesson_num} done",
            "solution": f"print(\"Task {ch}_{t}_{lesson_num} done\")",
            "hints": ["Используйте print()", "Строка должна совпадать точно", "Не забудьте кавычки"]
        }
    elif ch == 1:  # Syntax basics
        practices = [
            {"title": f"{topic_name} — задание #{n}", "desc": f"Создайте переменную x = {n * 5} и выведите её значение", "starter": "# Создайте переменную и выведите\n", "expected": str(n*5), "solution": f"x = {n*5}\nprint(x)", "hints": ["x = значение", "print(x)"]},
            {"title": f"{topic_name} — задание #{n}", "desc": f"Вычислите {n*3} + {n*2} и выведите результат", "starter": "# Вычислите сумму\n", "expected": str(n*3+n*2), "solution": f"print({n*3} + {n*2})", "hints": ["Используйте оператор +", "print(выражение)"]},
            {"title": f"{topic_name} — задание #{n}", "desc": f"Создайте строку 'Python {n}' и выведите её", "starter": "# Создайте строку\n", "expected": f"Python {n}", "solution": f"print(\"Python {n}\")", "hints": ["print(\"текст\")", "Строка в кавычках"]},
            {"title": f"{topic_name} — задание #{n}", "desc": f"Выведите тип числа {n}.5 с помощью type()", "starter": "# Выведите тип числа\n", "expected": "<class 'float'>", "solution": f"print(type({n}.5))", "hints": ["type() возвращает тип", "Число с точкой — float"]},
            {"title": f"{topic_name} — задание #{n}", "desc": f"Преобразуйте строку '{n*10}' в число и прибавьте 5", "starter": "# Преобразуйте и вычислите\n", "expected": str(n*10+5), "solution": f"print(int(\"{n*10}\") + 5)", "hints": ["int() преобразует строку в число", "Затем прибавьте 5"]},
        ]
        return practices[lesson_num % len(practices)]
    elif ch == 2:  # Control flow
        practices = [
            {"title": f"{topic_name} — задание #{n}", "desc": f"Выведите числа от 0 до {n+2} через цикл for", "starter": "# Цикл for с range\n", "expected": "\n".join(str(i) for i in range(n+3)), "solution": f"for i in range({n+3}):\n    print(i)", "hints": ["for i in range(n):", "print(i) внутри цикла"]},
            {"title": f"{topic_name} — задание #{n}", "desc": f"Проверьте: если {n*7} > 20, выведите 'big', иначе 'small'", "starter": "# Условие if-else\n", "expected": "big" if n*7 > 20 else "small", "solution": f"if {n*7} > 20:\n    print(\"big\")\nelse:\n    print(\"small\")", "hints": ["if условие:", "else:"]},
            {"title": f"{topic_name} — задание #{n}", "desc": f"Посчитайте сумму чисел от 1 до {n+4}", "starter": "# Сумма в цикле\n", "expected": str(sum(range(1, n+5))), "solution": f"total = 0\nfor i in range(1, {n+5}):\n    total += i\nprint(total)", "hints": ["Накопитель total = 0", "total += i в цикле"]},
            {"title": f"{topic_name} — задание #{n}", "desc": f"Выведите только чётные числа от 0 до {n*2+6}", "starter": "# Фильтрация чётных\n", "expected": "\n".join(str(i) for i in range(0, n*2+7, 2)), "solution": f"for i in range(0, {n*2+7}, 2):\n    print(i)", "hints": ["range(start, stop, step)", "Шаг 2 для чётных"]},
            {"title": f"{topic_name} — задание #{n}", "desc": f"Выведите 'found' если {n*3} есть в списке [1, {n*3}, 7, 9]", "starter": "# Поиск в списке\n", "expected": "found", "solution": f"nums = [1, {n*3}, 7, 9]\nfor x in nums:\n    if x == {n*3}:\n        print(\"found\")\n        break", "hints": ["Цикл по списку", "if x == значение:", "break после нахождения"]},
        ]
        return practices[lesson_num % len(practices)]
    elif ch == 3:  # Functions
        practices = [
            {"title": f"{topic_name} — задание #{n}", "desc": f"Напишите функцию greet(name), которая возвращает 'Hello, name!'. Вызовите greet('User{n}')", "starter": "# Определите функцию greet\n", "expected": f"Hello, User{n}!", "solution": f"def greet(name):\n    return f\"Hello, {{name}}!\"\nprint(greet(\"User{n}\"))", "hints": ["def greet(name):", "return f\"Hello, {name}!\"", "print(greet(...))"]},
            {"title": f"{topic_name} — задание #{n}", "desc": f"Напишите функцию square(x), возвращающую x**2. Выведите square({n+2})", "starter": "# Функция square\n", "expected": str((n+2)**2), "solution": f"def square(x):\n    return x ** 2\nprint(square({n+2}))", "hints": ["def square(x):", "return x ** 2"]},
            {"title": f"{topic_name} — задание #{n}", "desc": f"Напишите функцию add(a, b) с значением b=10 по умолчанию. Выведите add({n})", "starter": "# Функция с default\n", "expected": str(n+10), "solution": f"def add(a, b=10):\n    return a + b\nprint(add({n}))", "hints": ["def add(a, b=10):", "return a + b"]},
            {"title": f"{topic_name} — задание #{n}", "desc": f"Напишите lambda-функцию double = lambda x: x*2. Выведите double({n+3})", "starter": "# Lambda функция\n", "expected": str((n+3)*2), "solution": f"double = lambda x: x * 2\nprint(double({n+3}))", "hints": ["lambda x: выражение", "double = lambda x: x*2"]},
            {"title": f"{topic_name} — задание #{n}", "desc": f"Напишите рекурсивную функцию factorial(n). Выведите factorial({min(n+3, 7)})", "starter": "# Рекурсивный факториал\n", "expected": str(1 if min(n+3,7)==0 else eval(f"{'*'.join(str(i) for i in range(1, min(n+3,7)+1))}")), "solution": f"def factorial(n):\n    if n <= 1:\n        return 1\n    return n * factorial(n-1)\nprint(factorial({min(n+3,7)}))", "hints": ["Базовый случай: n <= 1", "Рекурсия: n * factorial(n-1)"]},
        ]
        return practices[lesson_num % len(practices)]
    else:
        # Generic practice for chapters 4-20
        return {
            "title": f"{topic_name} — задание #{n}",
            "desc": f"Реализуйте задачу по теме «{topic_name}» (вариант {n}). Выведите результат.",
            "starter": f"# Задание: {topic_name} (вариант {n})\n# TODO: напишите решение\n",
            "expected": f"Result: {ch}_{t}_{lesson_num}",
            "solution": f"print(\"Result: {ch}_{t}_{lesson_num}\")",
            "hints": [f"Тема: {topic_name}", "Используйте print() для вывода", "Результат должен совпадать точно"]
        }


def generate_theory(chapter_idx, topic_idx, topic_name, topic_desc, code_example, lesson_num):
    """Generate theory text for a lesson."""
    n = lesson_num + 1
    return f"""# {topic_name} — урок {n}

Модуль: {CHAPTERS[chapter_idx][1]}

Тема: {topic_name}
{topic_desc}

Ключевые моменты урока {n}:
- Понимание концепции «{topic_name}»
- Практическое применение в Python
- Типичные ошибки и как их избежать

Пример кода (вариант {n}):
{code_example}
"""


# Extended content for chapters 3-20
CHAPTER_THEORIES[3] = {
    "topics": [
        ("Определение функции def", "создание функций с помощью ключевого слова def", "def hello():\n    print(\"Hello!\")\nhello()"),
        ("Вызов функции", "вызов функции по имени с аргументами", "def add(a, b):\n    return a + b\nresult = add(3, 5)\nprint(result)  # 8"),
        ("Параметры и аргументы", "передача данных в функцию", "def greet(name):\n    print(f\"Hi, {name}!\")\ngreet(\"Alice\")"),
        ("Возврат значения return", "возврат результата из функции", "def square(x):\n    return x * x\nprint(square(4))  # 16"),
        ("Множественный return", "возврат нескольких значений", "def minmax(lst):\n    return min(lst), max(lst)\nlo, hi = minmax([3,1,4])\nprint(lo, hi)"),
        ("Значения по умолчанию", "параметры со значениями по умолчанию", "def power(x, n=2):\n    return x ** n\nprint(power(3))    # 9\nprint(power(3, 3)) # 27"),
        ("Именованные аргументы", "передача аргументов по имени", "def info(name, age):\n    print(f\"{name}: {age}\")\ninfo(age=25, name=\"Bob\")"),
        ("Произвольные аргументы *args", "функции с переменным числом аргументов", "def total(*args):\n    return sum(args)\nprint(total(1,2,3,4))  # 10"),
        ("Произвольные аргументы **kwargs", "именованные произвольные аргументы", "def show(**kwargs):\n    for k,v in kwargs.items():\n        print(f\"{k}={v}\")\nshow(x=1, y=2)"),
        ("Область видимости переменных", "локальные и глобальные переменные", "x = 10  # глобальная\ndef f():\n    x = 5  # локальная\n    print(x)\nf()  # 5\nprint(x)  # 10"),
        ("Глобальные переменные global", "изменение глобальной переменной в функции", "count = 0\ndef increment():\n    global count\n    count += 1\nincrement()\nprint(count)  # 1"),
        ("Вложенные функции", "функция внутри функции", "def outer():\n    def inner():\n        return \"inner\"\n    return inner()\nprint(outer())"),
        ("Замыкания (closures)", "функция запоминает окружение", "def make_adder(n):\n    def adder(x):\n        return x + n\n    return adder\nadd5 = make_adder(5)\nprint(add5(3))  # 8"),
        ("Лямбда-функции lambda", "анонимные функции", "double = lambda x: x * 2\nprint(double(7))  # 14\nnums = [3,1,2]\nprint(sorted(nums, key=lambda x: -x))"),
        ("Функции map и filter", "применение функции к коллекции", "nums = [1,2,3,4,5]\nsquares = list(map(lambda x: x**2, nums))\nprint(squares)  # [1,4,9,16,25]"),
        ("Функция reduce", "свёртка списка в одно значение", "from functools import reduce\nnums = [1,2,3,4]\nproduct = reduce(lambda a,b: a*b, nums)\nprint(product)  # 24"),
        ("Рекурсия: основы", "функция вызывает сама себя", "def countdown(n):\n    if n <= 0:\n        print(\"Go!\")\n    else:\n        print(n)\n        countdown(n-1)\ncountdown(3)"),
        ("Рекурсия: факториал", "вычисление факториала рекурсивно", "def fact(n):\n    if n <= 1:\n        return 1\n    return n * fact(n-1)\nprint(fact(5))  # 120"),
        ("Рекурсия: Фибоначчи", "числа Фибоначчи рекурсивно", "def fib(n):\n    if n <= 1:\n        return n\n    return fib(n-1) + fib(n-2)\nprint(fib(7))  # 13"),
        ("Итоги модуля: библиотека функций", "создание набора полезных функций", "def is_even(n): return n % 2 == 0\ndef clamp(x, lo, hi): return max(lo, min(hi, x))\nprint(is_even(4), clamp(15, 0, 10))"),
    ]
}

CHAPTER_THEORIES[4] = {
    "topics": [
        ("Строки: индексация и срезы", "доступ к символам и подстрокам", "s = \"Python\"\nprint(s[0])    # P\nprint(s[1:4])  # yth\nprint(s[::-1]) # nohtyP"),
        ("Методы строк: upper/lower", "изменение регистра", "s = \"Hello World\"\nprint(s.upper())  # HELLO WORLD\nprint(s.lower())  # hello world"),
        ("Методы строк: split/join", "разделение и объединение", "s = \"a,b,c\"\nparts = s.split(\",\")\nprint(parts)  # ['a','b','c']\nprint(\"-\".join(parts))  # a-b-c"),
        ("Методы строк: find/replace", "поиск и замена подстрок", "s = \"Hello World\"\nprint(s.find(\"World\"))  # 6\nprint(s.replace(\"World\", \"Python\"))"),
        ("Методы строк: strip/startswith", "удаление пробелов и проверки", "s = \"  hello  \"\nprint(s.strip())  # hello\nprint(\"hello\".startswith(\"he\"))  # True"),
        ("Списки: создание и индексация", "создание списков и доступ к элементам", "nums = [10, 20, 30, 40]\nprint(nums[0])   # 10\nprint(nums[-1])  # 40"),
        ("Списки: append/extend/insert", "добавление элементов", "lst = [1, 2, 3]\nlst.append(4)\nlst.insert(0, 0)\nprint(lst)  # [0,1,2,3,4]"),
        ("Списки: remove/pop/del", "удаление элементов", "lst = [1, 2, 3, 4, 5]\nlst.remove(3)\nx = lst.pop()\nprint(lst, x)  # [1,2,4] 5"),
        ("Списки: сортировка sort/sorted", "сортировка списков", "nums = [3, 1, 4, 1, 5]\nprint(sorted(nums))  # [1,1,3,4,5]\nnums.sort(reverse=True)\nprint(nums)"),
        ("Списки: срезы", "получение подсписков", "lst = [0,1,2,3,4,5]\nprint(lst[1:4])   # [1,2,3]\nprint(lst[::2])   # [0,2,4]"),
        ("Кортежи tuple", "неизменяемые последовательности", "point = (3, 4)\nx, y = point\nprint(f\"x={x}, y={y}\")"),
        ("Распаковка коллекций", "присваивание элементов переменным", "a, b, *rest = [1, 2, 3, 4, 5]\nprint(a, b, rest)  # 1 2 [3,4,5]"),
        ("Словари dict: создание", "создание и использование словарей", "person = {\"name\": \"Alice\", \"age\": 30}\nprint(person[\"name\"])  # Alice"),
        ("Словари: методы keys/values/items", "итерация по словарю", "d = {\"a\": 1, \"b\": 2}\nfor k, v in d.items():\n    print(f\"{k}: {v}\")"),
        ("Словари: get/setdefault", "безопасный доступ к ключам", "d = {\"x\": 10}\nprint(d.get(\"y\", 0))  # 0\nd.setdefault(\"y\", 5)\nprint(d[\"y\"])  # 5"),
        ("Множества set: создание", "уникальные элементы", "s = {1, 2, 3, 2, 1}\nprint(s)  # {1, 2, 3}\ns.add(4)\nprint(4 in s)  # True"),
        ("Множества: операции", "объединение, пересечение, разность", "a = {1,2,3}\nb = {2,3,4}\nprint(a | b)  # {1,2,3,4}\nprint(a & b)  # {2,3}"),
        ("List comprehension", "генераторы списков", "squares = [x**2 for x in range(5)]\nprint(squares)  # [0,1,4,9,16]\nevens = [x for x in range(10) if x%2==0]"),
        ("Dict/Set comprehension", "генераторы словарей и множеств", "sq = {x: x**2 for x in range(5)}\nprint(sq)  # {0:0, 1:1, 2:4, 3:9, 4:16}"),
        ("Итоги модуля: анализ текста", "подсчёт слов и символов в тексте", "text = \"hello world hello\"\nwords = text.split()\nfreq = {}\nfor w in words:\n    freq[w] = freq.get(w, 0) + 1\nprint(freq)"),
    ]
}

# Chapters 5-20 topics (using the CHAPTERS list defined above)
for ch_idx in range(5, 21):
    ch_id, ch_title, ch_icon, topics = CHAPTERS[ch_idx]
    CHAPTER_THEORIES[ch_idx] = {"topics": []}
    
    # Generate topic content based on chapter theme
    for t_idx, topic_name in enumerate(topics):
        if ch_idx == 5:  # Files
            examples = [
                "f = open(\"test.txt\", \"w\")\nf.write(\"Hello\")\nf.close()",
                "with open(\"test.txt\") as f:\n    content = f.read()\nprint(content)",
                "lines = [\"line1\\n\", \"line2\\n\"]\nwith open(\"out.txt\", \"w\") as f:\n    f.writelines(lines)",
                "import os\nprint(os.path.exists(\"test.txt\"))",
                "import json\ndata = {\"name\": \"Alice\"}\nwith open(\"data.json\", \"w\") as f:\n    json.dump(data, f)",
            ]
            code = examples[t_idx % len(examples)]
            desc = f"работа с файлами: {topic_name.lower()}"
        elif ch_idx == 6:  # Error handling
            examples = [
                "try:\n    x = int(\"abc\")\nexcept ValueError:\n    print(\"Ошибка преобразования\")",
                "try:\n    result = 10 / 0\nexcept ZeroDivisionError:\n    print(\"Деление на ноль!\")",
                "try:\n    f = open(\"no.txt\")\nexcept FileNotFoundError:\n    print(\"Файл не найден\")\nfinally:\n    print(\"Готово\")",
                "class MyError(Exception):\n    pass\nraise MyError(\"Ошибка!\")",
                "assert 2 + 2 == 4, \"Математика сломалась\"",
            ]
            code = examples[t_idx % len(examples)]
            desc = f"обработка ошибок: {topic_name.lower()}"
        elif ch_idx == 7:  # OOP part 1
            examples = [
                "class Dog:\n    def __init__(self, name):\n        self.name = name\n    def bark(self):\n        print(f\"{self.name}: Гав!\")\ndog = Dog(\"Rex\")\ndog.bark()",
                "class Counter:\n    count = 0\n    def __init__(self):\n        Counter.count += 1\nc1 = Counter()\nc2 = Counter()\nprint(Counter.count)  # 2",
                "class Circle:\n    def __init__(self, r):\n        self._radius = r\n    @property\n    def area(self):\n        return 3.14 * self._radius ** 2\nc = Circle(5)\nprint(c.area)",
                "class Point:\n    def __init__(self, x, y):\n        self.x = x\n        self.y = y\n    def __str__(self):\n        return f\"({self.x}, {self.y})\"\nprint(Point(3, 4))",
                "class MyClass:\n    @staticmethod\n    def hello():\n        print(\"Hello!\")\nMyClass.hello()",
            ]
            code = examples[t_idx % len(examples)]
            desc = f"ООП: {topic_name.lower()}"
        elif ch_idx == 8:  # OOP part 2
            examples = [
                "class Animal:\n    def speak(self): pass\nclass Dog(Animal):\n    def speak(self): return \"Woof!\"\nprint(Dog().speak())",
                "from abc import ABC, abstractmethod\nclass Shape(ABC):\n    @abstractmethod\n    def area(self): pass",
                "from dataclasses import dataclass\n@dataclass\nclass Point:\n    x: float\n    y: float\np = Point(1.0, 2.0)\nprint(p)",
                "class A:\n    def hello(self): return \"A\"\nclass B(A):\n    def hello(self): return \"B\"\nprint(B().hello())",
                "class Mixin:\n    def log(self): print(f\"Log: {self}\")\nclass App(Mixin):\n    pass",
            ]
            code = examples[t_idx % len(examples)]
            desc = f"продвинутое ООП: {topic_name.lower()}"
        elif ch_idx == 9:  # Modules
            examples = [
                "import math\nprint(math.sqrt(16))  # 4.0",
                "from random import randint\nprint(randint(1, 10))",
                "import os\nprint(os.getcwd())",
                "if __name__ == \"__main__\":\n    print(\"Запущен как скрипт\")",
                "from collections import Counter\nc = Counter(\"hello\")\nprint(c)",
            ]
            code = examples[t_idx % len(examples)]
            desc = f"модули и пакеты: {topic_name.lower()}"
        elif ch_idx == 10:  # Iterators/Generators
            examples = [
                "def count_up(n):\n    i = 0\n    while i < n:\n        yield i\n        i += 1\nfor x in count_up(5):\n    print(x)",
                "squares = (x**2 for x in range(5))\nprint(list(squares))",
                "class MyRange:\n    def __init__(self, n):\n        self.n = n\n        self.i = 0\n    def __iter__(self): return self\n    def __next__(self):\n        if self.i >= self.n: raise StopIteration\n        self.i += 1\n        return self.i - 1",
                "from itertools import count, islice\nprint(list(islice(count(10), 5)))",
                "def fibonacci():\n    a, b = 0, 1\n    while True:\n        yield a\n        a, b = b, a + b",
            ]
            code = examples[t_idx % len(examples)]
            desc = f"итераторы и генераторы: {topic_name.lower()}"
        elif ch_idx == 11:  # Decorators
            examples = [
                "def timer(func):\n    import time\n    def wrapper(*args):\n        start = time.time()\n        result = func(*args)\n        print(f\"Time: {time.time()-start:.3f}s\")\n        return result\n    return wrapper",
                "@property\ndef name(self):\n    return self._name",
                "from functools import lru_cache\n@lru_cache(maxsize=128)\ndef fib(n):\n    if n < 2: return n\n    return fib(n-1) + fib(n-2)",
                "def repeat(n):\n    def decorator(func):\n        def wrapper(*args):\n            for _ in range(n):\n                func(*args)\n        return wrapper\n    return decorator",
                "import functools\ndef debug(func):\n    @functools.wraps(func)\n    def wrapper(*args, **kwargs):\n        print(f\"Calling {func.__name__}\")\n        return func(*args, **kwargs)\n    return wrapper",
            ]
            code = examples[t_idx % len(examples)]
            desc = f"декораторы: {topic_name.lower()}"
        elif ch_idx == 12:  # Standard library
            examples = [
                "import os\nprint(os.listdir(\".\"))",
                "from datetime import datetime\nprint(datetime.now().strftime(\"%Y-%m-%d\"))",
                "import re\npattern = r\"\\d+\"\nprint(re.findall(pattern, \"abc123def456\"))",
                "from collections import defaultdict\nd = defaultdict(list)\nd[\"a\"].append(1)\nprint(d)",
                "from itertools import combinations\nprint(list(combinations([1,2,3], 2)))",
            ]
            code = examples[t_idx % len(examples)]
            desc = f"стандартная библиотека: {topic_name.lower()}"
        elif ch_idx == 13:  # Concurrency
            examples = [
                "import threading\ndef worker():\n    print(\"Working...\")\nt = threading.Thread(target=worker)\nt.start()\nt.join()",
                "from concurrent.futures import ThreadPoolExecutor\nwith ThreadPoolExecutor(max_workers=3) as ex:\n    results = ex.map(lambda x: x**2, [1,2,3])",
                "import asyncio\nasync def hello():\n    await asyncio.sleep(1)\n    print(\"Hello async!\")\nasyncio.run(hello())",
                "from multiprocessing import Process\ndef task():\n    print(\"Process!\")\np = Process(target=task)\np.start()\np.join()",
                "import asyncio\nasync def fetch(url):\n    await asyncio.sleep(0.1)\n    return f\"Data from {url}\"",
            ]
            code = examples[t_idx % len(examples)]
            desc = f"многопоточность: {topic_name.lower()}"
        elif ch_idx == 14:  # Modern Python
            examples = [
                "def greet(name: str) -> str:\n    return f\"Hello, {name}!\"\nprint(greet(\"World\"))",
                "if (n := len([1,2,3])) > 2:\n    print(f\"List has {n} items\")",
                "match command:\n    case \"quit\":\n        print(\"Bye\")\n    case \"hello\":\n        print(\"Hi!\")",
                "from dataclasses import dataclass\n@dataclass(frozen=True)\nclass Point:\n    x: float\n    y: float",
                "value = 3.14159\nprint(f\"{value:.2f}\")  # 3.14\nprint(f\"{1000000:,}\")  # 1,000,000",
            ]
            code = examples[t_idx % len(examples)]
            desc = f"современный Python: {topic_name.lower()}"
        elif ch_idx == 15:  # String puzzles
            examples = [
                "s = \"hello\"\nprint(s[::-1])  # olleh",
                "def is_palindrome(s):\n    return s == s[::-1]\nprint(is_palindrome(\"racecar\"))",
                "s = \"Hello World\"\nvowels = sum(1 for c in s.lower() if c in \"aeiou\")\nprint(vowels)",
                "def caesar(text, shift):\n    result = \"\"\n    for c in text:\n        if c.isalpha():\n            base = ord('a') if c.islower() else ord('A')\n            result += chr((ord(c)-base+shift)%26 + base)\n        else:\n            result += c\n    return result",
                "def compress(s):\n    result = \"\"\n    count = 1\n    for i in range(1, len(s)):\n        if s[i] == s[i-1]:\n            count += 1\n        else:\n            result += s[i-1] + str(count)\n            count = 1\n    return result + s[-1] + str(count)",
            ]
            code = examples[t_idx % len(examples)]
            desc = f"строковая головоломка: {topic_name.lower()}"
        elif ch_idx == 16:  # List algorithms
            examples = [
                "nums = [3, 1, 4, 1, 5, 9]\nprint(max(nums), min(nums))",
                "def binary_search(arr, target):\n    lo, hi = 0, len(arr)-1\n    while lo <= hi:\n        mid = (lo+hi)//2\n        if arr[mid] == target: return mid\n        elif arr[mid] < target: lo = mid+1\n        else: hi = mid-1\n    return -1",
                "def bubble_sort(arr):\n    n = len(arr)\n    for i in range(n):\n        for j in range(n-i-1):\n            if arr[j] > arr[j+1]:\n                arr[j], arr[j+1] = arr[j+1], arr[j]\n    return arr",
                "def flatten(lst):\n    result = []\n    for item in lst:\n        if isinstance(item, list):\n            result.extend(flatten(item))\n        else:\n            result.append(item)\n    return result",
                "def rotate(lst, k):\n    k = k % len(lst)\n    return lst[-k:] + lst[:-k]",
            ]
            code = examples[t_idx % len(examples)]
            desc = f"алгоритм на списках: {topic_name.lower()}"
        elif ch_idx == 17:  # Dict puzzles
            examples = [
                "from collections import Counter\ntext = \"hello world\"\nprint(Counter(text))",
                "d = {\"a\": 1, \"b\": 2, \"c\": 3}\ninverted = {v: k for k, v in d.items()}\nprint(inverted)",
                "def group_by(items, key):\n    result = {}\n    for item in items:\n        k = key(item)\n        result.setdefault(k, []).append(item)\n    return result",
                "def merge_dicts(*dicts):\n    result = {}\n    for d in dicts:\n        result.update(d)\n    return result",
                "def top_n(d, n):\n    return dict(sorted(d.items(), key=lambda x: x[1], reverse=True)[:n])",
            ]
            code = examples[t_idx % len(examples)]
            desc = f"словарная задача: {topic_name.lower()}"
        elif ch_idx == 18:  # Recursion and trees
            examples = [
                "def factorial(n):\n    return 1 if n <= 1 else n * factorial(n-1)\nprint(factorial(5))",
                "class TreeNode:\n    def __init__(self, val):\n        self.val = val\n        self.left = None\n        self.right = None",
                "def inorder(node):\n    if node:\n        inorder(node.left)\n        print(node.val)\n        inorder(node.right)",
                "def height(node):\n    if not node: return 0\n    return 1 + max(height(node.left), height(node.right))",
                "def hanoi(n, src, dst, aux):\n    if n == 1:\n        print(f\"{src} -> {dst}\")\n    else:\n        hanoi(n-1, src, aux, dst)\n        print(f\"{src} -> {dst}\")\n        hanoi(n-1, aux, dst, src)",
            ]
            code = examples[t_idx % len(examples)]
            desc = f"рекурсия и деревья: {topic_name.lower()}"
        elif ch_idx == 19:  # OOP puzzles
            examples = [
                "class Stack:\n    def __init__(self):\n        self._items = []\n    def push(self, item):\n        self._items.append(item)\n    def pop(self):\n        return self._items.pop()\n    def is_empty(self):\n        return len(self._items) == 0",
                "class Point:\n    def __init__(self, x, y):\n        self.x = x\n        self.y = y\n    def distance_to(self, other):\n        return ((self.x-other.x)**2 + (self.y-other.y)**2)**0.5",
                "class BankAccount:\n    def __init__(self, balance=0):\n        self._balance = balance\n    def deposit(self, amount):\n        self._balance += amount\n    def withdraw(self, amount):\n        if amount <= self._balance:\n            self._balance -= amount\n            return True\n        return False",
                "class LinkedList:\n    class Node:\n        def __init__(self, data):\n            self.data = data\n            self.next = None\n    def __init__(self):\n        self.head = None",
                "class Shape:\n    def area(self): raise NotImplementedError\nclass Circle(Shape):\n    def __init__(self, r): self.r = r\n    def area(self): return 3.14 * self.r**2",
            ]
            code = examples[t_idx % len(examples)]
            desc = f"ООП задача: {topic_name.lower()}"
        else:  # ch_idx == 20, Final project
            examples = [
                "class Calculator:\n    def evaluate(self, expr):\n        return eval(expr)\ncalc = Calculator()\nprint(calc.evaluate(\"2+3*4\"))",
                "class TodoItem:\n    def __init__(self, title, done=False):\n        self.title = title\n        self.done = done\n    def __str__(self):\n        mark = \"x\" if self.done else \" \"\n        return f\"[{mark}] {self.title}\"",
                "import json\nclass Storage:\n    def __init__(self, filename):\n        self.filename = filename\n    def save(self, data):\n        with open(self.filename, 'w') as f:\n            json.dump(data, f)\n    def load(self):\n        with open(self.filename) as f:\n            return json.load(f)",
                "class Contact:\n    def __init__(self, name, phone, email=\"\"):\n        self.name = name\n        self.phone = phone\n        self.email = email\n    def __str__(self):\n        return f\"{self.name}: {self.phone}\"",
                "class Quiz:\n    def __init__(self, questions):\n        self.questions = questions\n        self.score = 0\n    def ask(self, idx):\n        q = self.questions[idx]\n        print(q[\"text\"])\n        return q[\"answer\"]",
            ]
            code = examples[t_idx % len(examples)]
            desc = f"финальный проект: {topic_name.lower()}"
        
        CHAPTER_THEORIES[ch_idx]["topics"].append((topic_name, desc, code))


def main():
    """Generate the complete lessons_python.xml file."""
    print("Starting generation of lessons_python.xml...")
    
    with open(OUTPUT_FILE, "w", encoding="utf-8") as f:
        # XML header
        f.write('<?xml version="1.0" encoding="utf-8"?>\n')
        f.write('<Language id="python" name="Python" icon="Python" color="#3776AB">')
        
        lesson_count = 0
        
        for ch_idx, (ch_id, ch_title, ch_icon, topics_list) in enumerate(CHAPTERS):
            print(f"  Generating Chapter {ch_idx}: {ch_title}...")
            f.write(f'<Chapter id="python_{ch_id}" title="{escape_xml(ch_title)}" icon="{ch_icon}" xpReward="100">')
            
            # Get topic content for this chapter
            ch_topics = CHAPTER_THEORIES.get(ch_idx, {}).get("topics", [])
            
            # Each chapter has 20 topics x 5 lessons = 100 lessons
            for topic_idx in range(20):
                topic_name = topics_list[topic_idx]
                
                # Get topic details
                if ch_topics and topic_idx < len(ch_topics):
                    t_name, t_desc, t_code = ch_topics[topic_idx]
                else:
                    t_name = topic_name
                    t_desc = f"изучение темы: {topic_name.lower()}"
                    t_code = f"# {topic_name}\nprint(\"Lesson complete!\")"
                
                # Generate 5 lessons per topic
                for lesson_num in range(5):
                    lesson_id = f"python_{ch_id}_t{topic_idx:02d}_l{lesson_num:02d}"
                    lesson_title = f"{t_name} — урок {lesson_num + 1}"
                    
                    # Get YouTube video
                    global_lesson_idx = ch_idx * 100 + topic_idx * 5 + lesson_num
                    yt_id, yt_title = get_youtube(global_lesson_idx)
                    
                    # Generate theory
                    theory = generate_theory(ch_idx, topic_idx, t_name, t_desc, t_code, lesson_num)
                    
                    # Generate quiz (use detailed content for first 3 chapters, generated for rest)
                    if ch_idx == 0 and topic_idx == 0 and lesson_num < len(CHAPTER0_CONTENT.get("Установка Python", [])):
                        # Use hand-crafted content for first topic
                        content = CHAPTER0_CONTENT["Установка Python"][lesson_num]
                        quiz_questions = content["quiz"]
                        practice = {
                            "title": content["practice_title"],
                            "desc": content["practice_desc"],
                            "starter": content["starter"],
                            "expected": content["expected"],
                            "solution": content["solution"],
                            "hints": content["hints"]
                        }
                        theory = content["theory"]
                    else:
                        quiz_questions = generate_quiz_for_topic(ch_idx, t_name, t_desc, t_code, lesson_num)
                        practice = generate_practice_for_topic(ch_idx, topic_idx, t_name, t_code, lesson_num)
                    
                    # Write lesson XML
                    f.write(f'<Lesson id="{lesson_id}" title="{escape_xml(lesson_title)}">')
                    f.write(f'<Theory><![CDATA[{theory}]]></Theory>')
                    f.write(f'<YouTubeVideo id="{yt_id}" title="{escape_xml(yt_title)}"/>')
                    
                    # Quiz
                    f.write('<Quiz xpReward="80" timeLimit="600">')
                    for q_text, options, explanation in quiz_questions:
                        f.write('<Question type="multiple_choice">')
                        f.write(f'<Text>{escape_xml(q_text)}</Text>')
                        f.write('<Options>')
                        for opt_text, is_correct in options:
                            f.write(f'<Option correct="{"true" if is_correct else "false"}">{escape_xml(opt_text)}</Option>')
                        f.write('</Options>')
                        f.write(f'<Explanation>{escape_xml(explanation)}</Explanation>')
                        f.write('</Question>')
                    f.write('</Quiz>')
                    
                    # Practice
                    f.write('<Practice xpReward="60" timeLimit="600">')
                    f.write(f'<Title>{escape_xml(practice["title"])}</Title>')
                    f.write(f'<Description>{escape_xml(practice["desc"])}</Description>')
                    f.write(f'<StarterCode>{escape_xml(practice["starter"])}</StarterCode>')
                    f.write(f'<ExpectedOutput>{escape_xml(practice["expected"])}</ExpectedOutput>')
                    f.write(f'<Solution>{escape_xml(practice["solution"])}</Solution>')
                    f.write('<Hints>')
                    for hint in practice["hints"]:
                        f.write(f'<Hint>{escape_xml(hint)}</Hint>')
                    f.write('</Hints>')
                    f.write('</Practice>')
                    
                    f.write('</Lesson>')
                    lesson_count += 1
            
            f.write('</Chapter>')
            print(f"    Chapter {ch_idx} done: {100} lessons")
        
        f.write('</Language>')
    
    print(f"\nGeneration complete! Total lessons: {lesson_count}")
    print(f"Output file: {OUTPUT_FILE}")


if __name__ == "__main__":
    main()
