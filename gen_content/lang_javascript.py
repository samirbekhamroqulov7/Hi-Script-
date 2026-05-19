#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""lang_javascript.py — JavaScript lesson data generator."""
import random, hashlib

CHAPTERS = [
    ("Введение в JavaScript", "🚀", ["Что такое JS", "Подключение к HTML", "Console.log", "Переменные let/const", "var vs let", "Типы данных", "typeof", "Комментарии", "Strict mode", "Node.js установка", "npm основы", "Первый скрипт", "DevTools Console", "Alert/Prompt/Confirm", "Шаблонные литералы", "Деструктуризация", "Spread оператор", "Rest параметры", "Модули import/export", "Итоги: интерактивная страница"]),
    ("Типы данных", "📝", ["Number", "String", "Boolean", "null и undefined", "Symbol", "BigInt", "Object", "Array", "Приведение типов", "== vs ===", "NaN", "Infinity", "parseInt/parseFloat", "Number.isNaN()", "String методы", "Template literals", "Type coercion", "Truthy/Falsy", "Optional chaining ?.", "Итоги: валидатор"]),
    ("Операторы и выражения", "➕", ["Арифметические", "Сравнения", "Логические", "Побитовые", "Присваивания", "Тернарный", "Nullish coalescing ??", "Optional chaining", "typeof", "instanceof", "in оператор", "delete", "void", "Comma operator", "Spread в выражениях", "Деструктуризация", "Short-circuit evaluation", "Приоритет", "Группировка ()", "Итоги: выражения"]),
    ("Управление потоком", "🔀", ["if/else", "else if", "switch", "for", "while", "do-while", "for...in", "for...of", "break/continue", "Метки", "Тернарный оператор", "Вложенные циклы", "forEach", "Итерация по объекту", "Итерация по Map/Set", "Генераторы yield", "Паттерн: аккумулятор", "Паттерн: поиск", "Паттерн: фильтр", "Итоги: игра"]),
    ("Функции", "⚙️", ["Function declaration", "Function expression", "Arrow functions", "Параметры по умолчанию", "Rest параметры", "Spread аргументы", "Callback функции", "Замыкания", "IIFE", "Рекурсия", "Hoisting", "this контекст", "call/apply/bind", "Генераторы function*", "Чистые функции", "Каррирование", "Мемоизация", "Debounce/Throttle", "Композиция функций", "Итоги: утилиты"]),
    ("Массивы", "📋", ["Создание массива", "push/pop", "shift/unshift", "splice", "slice", "concat", "indexOf/includes", "find/findIndex", "filter", "map", "reduce", "sort", "reverse", "flat/flatMap", "every/some", "fill", "Array.from", "Array.isArray", "Деструктуризация массивов", "Итоги: обработка данных"]),
    ("Объекты", "🗂️", ["Создание объекта", "Доступ к свойствам", "Вычисляемые свойства", "Shorthand properties", "Методы объекта", "this в методах", "Object.keys/values/entries", "Object.assign", "Spread для объектов", "Деструктуризация", "Optional chaining", "in оператор", "delete свойства", "Object.freeze/seal", "Прототипы", "Object.create", "Property descriptors", "Getter/Setter", "JSON.stringify/parse", "Итоги: хранилище"]),
    ("ООП: Классы", "🏗️", ["class синтаксис", "constructor", "Методы класса", "Наследование extends", "super()", "static методы", "Приватные поля #", "Getter/Setter", "instanceof", "Полиморфизм", "Абстракция", "Миксины", "Symbol.iterator", "toString()", "valueOf()", "Паттерн Singleton", "Паттерн Observer", "Паттерн Factory", "Паттерн Module", "Итоги: UI компоненты"]),
    ("Асинхронность", "⚡", ["Синхронный vs асинхронный", "Callback", "Callback Hell", "Promise создание", "then/catch/finally", "Promise.all", "Promise.race", "Promise.allSettled", "async/await", "try/catch в async", "Параллельные запросы", "Последовательные запросы", "Event Loop", "Microtasks vs Macrotasks", "setTimeout/setInterval", "requestAnimationFrame", "AbortController", "Async iterators", "Top-level await", "Итоги: API клиент"]),
    ("Обработка ошибок", "🛡️", ["try/catch", "finally", "throw", "Error типы", "Custom errors", "Error.stack", "Глобальная обработка", "Promise rejection", "unhandledrejection", "Валидация данных", "Defensive programming", "Assertions", "Error boundaries", "Logging", "Sentry/monitoring", "Graceful degradation", "Retry pattern", "Circuit breaker", "Error codes", "Итоги: надёжный код"]),
    ("DOM и события", "🌐", ["document объект", "getElementById", "querySelector", "querySelectorAll", "innerHTML/textContent", "createElement", "appendChild/remove", "classList", "style свойство", "setAttribute", "addEventListener", "Event объект", "Bubbling/Capturing", "Event delegation", "preventDefault", "Forms и валидация", "MutationObserver", "IntersectionObserver", "Custom Events", "Итоги: интерактивный UI"]),
    ("Замыкания и контекст", "🔒", ["Лексическое окружение", "Замыкание определение", "Счётчик через замыкание", "Приватные переменные", "Модульный паттерн", "this в функциях", "this в стрелочных", "call/apply/bind", "Потеря контекста", "Partial application", "Каррирование", "Мемоизация", "Event handlers и this", "setTimeout и this", "Прототипная цепочка", "new оператор", "Object.create", "Proxy", "Reflect", "Итоги: модульная система"]),
    ("ES6+ возможности", "✨", ["let/const", "Arrow functions", "Template literals", "Деструктуризация", "Spread/Rest", "Default parameters", "for...of", "Symbol", "Map/Set", "WeakMap/WeakSet", "Promise", "Generators", "Proxy/Reflect", "Modules", "Class fields", "Optional chaining", "Nullish coalescing", "globalThis", "Array.at()", "Итоги: модернизация"]),
    ("Работа с API", "🌍", ["fetch() основы", "GET запросы", "POST запросы", "Headers", "JSON обработка", "FormData", "URL/URLSearchParams", "CORS", "Cookies", "localStorage/sessionStorage", "IndexedDB", "WebSocket", "Server-Sent Events", "File API", "Blob/ArrayBuffer", "Streams API", "Service Workers", "Cache API", "Web Workers", "Итоги: чат-приложение"]),
    ("Стандартная библиотека", "📚", ["Math", "Date", "Intl", "RegExp", "JSON", "Map/Set", "WeakRef", "FinalizationRegistry", "Proxy/Reflect", "Symbol", "ArrayBuffer/TypedArray", "TextEncoder/Decoder", "URL", "crypto", "structuredClone", "queueMicrotask", "AbortController", "Performance API", "Console API", "Итоги: утилиты"]),
    ("Node.js основы", "🖥️", ["Node.js архитектура", "Модули CommonJS", "ES Modules", "npm/package.json", "fs модуль", "path модуль", "http модуль", "Express.js", "Middleware", "Routing", "REST API", "Переменные окружения", "dotenv", "Error handling", "Streams", "Events", "Child processes", "Cluster", "PM2", "Итоги: REST сервер"]),
    ("Задачи: Строки", "🧵", ["Реверс строки", "Палиндром", "Анаграммы", "Подсчёт символов", "Сжатие строки", "Поиск подстроки", "Разворот слов", "CamelCase конвертер", "Валидация скобок", "Римские числа", "Шифр Цезаря", "Longest common prefix", "Longest palindrome", "Группировка анаграмм", "Декодирование строки", "Минимальное окно", "Regex задачи", "URL парсинг", "Template engine", "Итоги: текстовый процессор"]),
    ("Задачи: Массивы", "🔢", ["Two Sum", "Сортировка пузырьком", "Быстрая сортировка", "Merge Sort", "Бинарный поиск", "Максимальный подмассив", "Слияние отсортированных", "Удаление дубликатов", "Поворот массива", "Скользящее окно", "Два указателя", "Prefix sum", "Kadane's algorithm", "Flatten array", "Chunk array", "Intersection/Union", "Matrix rotation", "Spiral matrix", "Product except self", "Итоги: алгоритмы"]),
    ("Задачи: Структуры данных", "🌳", ["Stack", "Queue", "LinkedList", "Doubly LinkedList", "Binary Tree", "BST", "BFS/DFS", "Hash Table", "Graph", "Heap/PriorityQueue", "Trie", "LRU Cache", "Min Stack", "Circular Buffer", "Deque", "Disjoint Set", "Segment Tree", "Bloom Filter", "Skip List", "Итоги: библиотека"]),
    ("Задачи: Алгоритмы", "🧠", ["Рекурсия", "Мемоизация", "Dynamic Programming", "Fibonacci", "Knapsack", "LCS", "Coin Change", "Жадные алгоритмы", "Backtracking", "N-Queens", "Divide and Conquer", "Bit manipulation", "Топологическая сортировка", "Dijkstra", "BFS/DFS задачи", "Sliding window", "Two pointers advanced", "Monotonic stack", "Interval scheduling", "Итоги: олимпиада"]),
    ("Финальный проект", "🏆", ["Планирование", "Архитектура", "Webpack/Vite", "TypeScript миграция", "Тестирование Jest", "E2E тесты", "CI/CD", "Docker", "Деплой", "Мониторинг", "Performance", "Accessibility", "SEO", "PWA", "Security", "Code review", "Рефакторинг", "Документация", "Open source", "Итоги: готовый проект"]),
]

YOUTUBE_POOL = [
    ("W6NZfCO5SIk", "JavaScript Full Course - freeCodeCamp"),
    ("PkZNo7MFNFg", "JavaScript Tutorial - Mosh"),
    ("hdI2bqOjy3c", "JavaScript Crash Course - Traversy"),
    ("jS4aFq5-91M", "JavaScript ES6+"),
    ("Qqx_wzMmFeA", "JavaScript DOM"),
    ("lI1ae4REbFM", "Async JavaScript"),
    ("8aGhZQkoFbQ", "JavaScript OOP"),
    ("DHvZLI7Db8E", "JavaScript Promises"),
]

CODE_TEMPLATES = {
    0: [("console.log('Hello, JS!');", "Hello, JS!"), ("let x = 5;\nconsole.log(x * 2);", "10")],
    1: [("console.log(typeof null);", "object"), ("console.log(0.1 + 0.2 === 0.3);", "false")],
    2: [("console.log(5 ?? null);", "5"), ("console.log('' || 'default');", "default")],
    3: [("for(let i=1; i<=3; i++) process.stdout.write(String(i));", "123")],
    4: [("const f = (x) => x * x;\nconsole.log(f(5));", "25")],
    5: [("console.log([1,2,3].filter(x => x > 1));", "[ 2, 3 ]"), ("console.log([1,2,3].map(x => x*2));", "[ 2, 4, 6 ]")],
    6: [("const obj = {a:1, b:2};\nconsole.log(Object.keys(obj));", "[ 'a', 'b' ]")],
    7: [("class A { constructor(x) { this.x = x; } }\nconsole.log(new A(5).x);", "5")],
    8: [("async function f() { return 42; }\nf().then(console.log);", "42")],
    9: [("try { throw new Error('oops'); } catch(e) { console.log(e.message); }", "oops")],
    10: [("document.querySelector('#app').textContent = 'Hi';", "Hi")],
    11: [("function counter() { let n=0; return ()=>++n; }\nconst c = counter();\nconsole.log(c(), c());", "1 2")],
    12: [("const [a, ...rest] = [1,2,3];\nconsole.log(rest);", "[ 2, 3 ]")],
    13: [("fetch('/api').then(r => r.json()).then(console.log);", "Response data")],
    14: [("console.log(Math.max(1, 5, 3));", "5")],
    15: [("const http = require('http');\n// server created", "Server running")],
    16: [("console.log('hello'.split('').reverse().join(''));", "olleh")],
    17: [("console.log([...new Set([1,1,2,3])]);", "[ 1, 2, 3 ]")],
    18: [("// Stack: push(1,2,3), pop() -> 3", "3")],
    19: [("// fib(7) = 13", "13")],
    20: [("console.log('Project OK');", "Project OK")],
}

ERROR_TEMPLATES = {
    0: [("console.log('hi'", "Не закрыта скобка")],
    1: [("let x = null;\nconsole.log(x.length);", "TypeError: Cannot read properties of null")],
    2: [("if (x = 5) {}", "Присваивание = вместо сравнения ===")],
    3: [("for(let i=0; i<10; i++);\n  console.log(i);", "Лишняя ; — тело цикла пустое, i не в scope")],
    4: [("const arr = [1,2,3];\narr = [4,5,6];", "const нельзя переприсвоить (но можно мутировать)")],
    5: [("[1,2,11].sort()", "Сортировка как строки: [1, 11, 2] — нужен компаратор")],
}


def _seed(ch, ls, q):
    return int(hashlib.md5(f"js_{ch}_{ls}_{q}".encode()).hexdigest()[:8], 16)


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
                {"type": "code_output", "text": f"Что выведет код? (JS: {topic})", "code": code_ex[0],
                 "options": [{"text": code_ex[1], "correct": True}, {"text": "undefined", "correct": False},
                    {"text": "TypeError", "correct": False}, {"text": "NaN", "correct": False}],
                 "explanation": f"Результат: {code_ex[1]}"},
                {"type": "find_error", "text": "Найдите ошибку:", "code": err_ex[0],
                 "options": [{"text": err_ex[1], "correct": True}, {"text": "Нет ошибки", "correct": False},
                    {"text": "Нужен var", "correct": False}, {"text": "Синтаксис верный", "correct": False}],
                 "explanation": err_ex[1]},
                {"type": "multiple_choice", "text": "JavaScript — однопоточный язык с Event Loop.",
                 "options": [{"text": "Верно", "correct": True}, {"text": "Неверно", "correct": False},
                    {"text": "Только в браузере", "correct": False}, {"text": "Только в Node.js", "correct": False}],
                 "explanation": "JS однопоточный, но Event Loop позволяет асинхронность."},
                {"type": "multiple_choice", "text": "Чем === отличается от ==?",
                 "options": [{"text": "=== сравнивает без приведения типов", "correct": True},
                    {"text": "Ничем", "correct": False}, {"text": "=== медленнее", "correct": False}, {"text": "== не работает со строками", "correct": False}],
                 "explanation": "=== (strict equality) не выполняет type coercion."},
                {"type": "multiple_choice", "text": "Что такое hoisting?",
                 "options": [{"text": "Поднятие объявлений переменных/функций наверх scope", "correct": True},
                    {"text": "Оптимизация кода", "correct": False}, {"text": "Сборка мусора", "correct": False}, {"text": "Кэширование", "correct": False}],
                 "explanation": "Hoisting — механизм JS, поднимающий объявления."},
            ]
            while len(quiz) < 10:
                quiz.append({"type": "multiple_choice", "text": f"Вопрос по '{topic}' #{len(quiz)+1}",
                    "options": [{"text": "Правильный ответ", "correct": True}, {"text": "Неверно A", "correct": False},
                        {"text": "Неверно B", "correct": False}, {"text": "Неверно C", "correct": False}],
                    "explanation": f"Изучите тему '{topic}'."})
            lessons.append({
                "title": topic, "theory": f"# {topic}\nГлава: {title}\n\n```javascript\n{code_ex[0]}\n```\nРезультат: {code_ex[1]}",
                "youtube": {"id": yt[0], "title": yt[1]}, "quiz": quiz[:10],
                "practice": {"title": f"Практика: {topic}", "description": f"Напишите код на JavaScript по теме '{topic}'.",
                    "starter": f"// Тема: {topic}\n",
                    "expected": code_ex[1], "solution": code_ex[0],
                    "hints": [f"Тема: {topic}", "Используйте console.log()"]}
            })
        chapters.append({"title": title, "icon": icon, "lessons": lessons})
    return chapters
