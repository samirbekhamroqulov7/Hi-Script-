#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""lang_php.py"""
from lang_template import generate_lang_data

CHAPTERS = [
    ("Введение в PHP", "🚀", ["Что такое PHP", "Установка PHP", "XAMPP/MAMP", "Hello World", "<?php тег", "echo/print", "Комментарии", "PHP CLI", "Composer", "composer.json", "PHP версии", "php.ini", "Встроенный сервер", "PHP vs Node.js", "PHP в 2024+", "Типизация PHP 8", "Attributes", "Fibers", "JIT компилятор", "Итоги: первый скрипт"]),
    ("Переменные и типы", "📝", ["$переменные", "int", "float", "string", "bool", "null", "array", "object", "Type juggling", "Type casting", "gettype()/var_dump()", "isset()/empty()", "unset()", "Constants define/const", "Type declarations", "Union types", "Intersection types", "Nullable ?type", "Enum (PHP 8.1)", "Итоги: конвертер"]),
    ("Операторы", "➕", ["Арифметические", "Сравнения == ===", "Логические", "Строковые .", "Присваивания", "Тернарный ?:", "Null coalescing ??", "Spaceship <=>", "instanceof", "Spread ...", "Error suppression @", "Execution ``", "Bitwise", "Increment/Decrement", "Array operators", "Type operators", "Match expression", "Named arguments", "First-class callables", "Итоги: выражения"]),
    ("Управление потоком", "🔀", ["if/else/elseif", "switch", "match (PHP 8)", "while", "do-while", "for", "foreach", "break/continue", "Alternative syntax", "Вложенные циклы", "goto", "declare", "return", "include/require", "include_once/require_once", "Generators yield", "Fiber", "Pattern matching", "Enum + match", "Итоги: CLI утилита"]),
    ("Массивы", "📦", ["Indexed arrays", "Associative arrays", "Multidimensional", "array_push/pop", "array_shift/unshift", "array_merge", "array_slice/splice", "array_map", "array_filter", "array_reduce", "array_keys/values", "in_array/array_search", "sort/asort/ksort", "usort", "array_unique", "array_flip", "array_combine", "array_chunk", "Spread operator", "Итоги: обработка данных"]),
    ("Строки", "🔤", ["Одинарные/двойные кавычки", "Heredoc/Nowdoc", "strlen/mb_strlen", "strpos/str_contains", "substr", "str_replace", "explode/implode", "trim/ltrim/rtrim", "strtolower/strtoupper", "sprintf/printf", "number_format", "Regex preg_match", "preg_replace", "preg_split", "mb_* функции", "htmlspecialchars", "urlencode/decode", "base64", "String interpolation", "Итоги: парсер"]),
    ("Функции", "⚙️", ["function определение", "Параметры", "Return types", "Default values", "Variadic ...args", "Named arguments", "Type declarations", "Union types", "Nullable types", "Return void/never", "Anonymous functions", "Closures use()", "Arrow functions fn()", "First-class callables", "Рекурсия", "Variable functions", "call_user_func", "Generators", "Fibers", "Итоги: утилиты"]),
    ("ООП: Классы", "🏗️", ["class определение", "__construct", "Properties", "Typed properties", "Readonly properties", "Visibility public/private/protected", "Methods", "static", "Constants", "$this", "Fluent interface", "Magic methods", "__toString", "__get/__set", "__call", "Clone", "Enum", "Backed enums", "Enum methods", "Итоги: модели"]),
    ("ООП: Наследование", "🏛️", ["extends", "parent::", "Override", "abstract classes", "Interfaces", "implements", "Multiple interfaces", "Traits", "Trait conflicts", "Interface constants", "Final classes/methods", "Late static binding", "Полиморфизм", "Type hints + inheritance", "Covariance/Contravariance", "Intersection types", "Enum + interfaces", "Readonly classes (8.2)", "Anonymous classes", "Итоги: архитектура"]),
    ("Обработка ошибок", "🛡️", ["try/catch/finally", "throw", "Exception class", "Custom exceptions", "Multiple catch", "Exception hierarchy", "Error vs Exception", "set_error_handler", "set_exception_handler", "Error levels", "Logging", "Monolog", "Assertions", "Defensive programming", "Validation", "Result pattern", "Null object pattern", "Error codes", "PSR-3 Logger", "Итоги: надёжный код"]),
    ("Работа с файлами", "📁", ["file_get_contents", "file_put_contents", "fopen/fclose", "fread/fwrite", "fgets/fgetcsv", "file()", "glob()", "is_file/is_dir", "mkdir/rmdir", "unlink/rename", "pathinfo", "realpath", "SplFileObject", "SplFileInfo", "DirectoryIterator", "RecursiveDirectoryIterator", "Streams", "Filters", "Temporary files", "Итоги: файловый менеджер"]),
    ("Базы данных", "🗄️", ["PDO подключение", "PDO::query", "Prepared statements", "Bind parameters", "Fetch modes", "Transactions", "Error handling PDO", "CRUD операции", "JOIN запросы", "Pagination", "Migration", "Query builder", "Eloquent ORM basics", "Doctrine basics", "Active Record", "Data Mapper", "Repository pattern", "Connection pooling", "Database testing", "Итоги: DAL"]),
    ("Web разработка", "🌐", ["$_GET/$_POST", "$_SERVER", "$_SESSION/$_COOKIE", "Headers", "HTTP methods", "Form handling", "File upload", "Validation", "CSRF protection", "XSS prevention", "SQL injection prevention", "Authentication", "Password hashing", "JWT", "REST API", "JSON response", "Middleware concept", "Routing", "MVC pattern", "Итоги: web app"]),
    ("Стандартная библиотека", "📚", ["SPL классы", "SPL итераторы", "SPL структуры данных", "DateTime", "DateInterval", "DateTimeImmutable", "json_encode/decode", "cURL", "Streams", "Regex PCRE", "Multibyte strings", "Intl extension", "OpenSSL", "GD/Imagick", "DOM/SimpleXML", "Reflection", "Generators", "Fibers", "Attributes", "Итоги: утилиты"]),
    ("PHP 8.x возможности", "✨", ["Named arguments", "Match expression", "Nullsafe operator ?->", "Constructor promotion", "Union types", "Attributes", "Fibers", "Enums", "Readonly properties", "Intersection types", "never type", "Readonly classes", "Disjunctive Normal Form types", "First-class callables", "Constants in traits", "Dynamic class constant fetch", "Override attribute", "Property hooks (8.4)", "Asymmetric visibility", "Итоги: модернизация"]),
    ("Задачи: Строки", "🧵", ["Реверс строки", "Палиндром", "Анаграммы", "Подсчёт символов", "Сжатие строки", "Поиск подстроки", "Разворот слов", "CamelCase конвертер", "Валидация скобок", "Римские числа", "Шифр Цезаря", "Longest common prefix", "Longest palindrome", "Группировка анаграмм", "Декодирование строки", "Минимальное окно", "Regex задачи", "mb_string задачи", "Transliteration", "Итоги: текстовый процессор"]),
    ("Задачи: Массивы", "🔢", ["Two Sum", "Сортировка пузырьком", "Быстрая сортировка", "Merge Sort", "Бинарный поиск", "Максимальный подмассив", "Слияние отсортированных", "Удаление дубликатов", "Поворот массива", "Скользящее окно", "Два указателя", "Prefix sum", "Kadane's algorithm", "Flatten array", "Chunk array", "Intersection/Union", "Matrix rotation", "Spiral matrix", "Product except self", "Итоги: алгоритмы"]),
    ("Задачи: Структуры данных", "🌳", ["Stack (SplStack)", "Queue (SplQueue)", "LinkedList (SplDoublyLinkedList)", "Binary Tree", "BST", "BFS/DFS", "Hash Table", "Graph", "Heap (SplHeap)", "Trie", "LRU Cache", "Min Stack", "Priority Queue (SplPriorityQueue)", "Circular Buffer", "Deque", "Disjoint Set", "Segment Tree", "SplFixedArray", "SplObjectStorage", "Итоги: библиотека"]),
    ("Задачи: Алгоритмы", "🧠", ["Рекурсия", "Мемоизация", "Dynamic Programming", "Fibonacci", "Knapsack", "LCS", "Coin Change", "Жадные алгоритмы", "Backtracking", "N-Queens", "Divide and Conquer", "Bit manipulation", "Топологическая сортировка", "Dijkstra", "A*", "Generator-based algorithms", "Fiber-based concurrency", "Parallel processing", "Async patterns", "Итоги: олимпиада"]),
    ("Задачи: Числа и математика", "🔢", ["Факториал", "Степень числа", "НОД и НОК", "Простые числа", "Решето Эратосфена", "Числа Фибоначчи", "Числа Армстронга", "Совершенные числа", "Перевод систем счисления", "Битовые операции", "XOR трюки", "Подсчёт битов", "Степень двойки", "Обратное число", "Корень числа", "Логарифм", "Комбинаторика", "Вероятность", "Матричные операции", "Итоги: математическая библиотека"]),
    ("Финальный проект", "🏆", ["Планирование", "Архитектура", "Composer setup", "PSR стандарты", "Laravel/Symfony basics", "Routing", "Controllers", "Models", "Views/Templates", "Database migrations", "Authentication", "API development", "Testing (PHPUnit)", "Static analysis (PHPStan)", "CI/CD", "Docker", "Deployment", "Monitoring", "Security audit", "Итоги: production app"]),
]

YOUTUBE_POOL = [
    ("OK_JCtrrv-c", "PHP Full Course - freeCodeCamp"),
    ("1SnPKhCdlsI", "PHP Tutorial - Traversy"),
    ("2eebptXfEvw", "PHP for Beginners"),
    ("pWG7ajC_OVo", "PHP OOP"),
    ("BUCiSSyIGGU", "PHP 8 Features"),
    ("m52ljs78S24", "PHP + MySQL"),
    ("sVbEyFZKgqk", "Laravel Tutorial"),
    ("ImtZ5yENzgE", "PHP REST API"),
]

CODE_TEMPLATES = {
    0: [("<?php\necho 'Hello, PHP!';", "Hello, PHP!")],
    1: [("$x = 42;\necho $x * 2;", "84"), ("$name = 'PHP';\necho strlen($name);", "3")],
    2: [("$x = null;\necho $x ?? 'default';", "default")],
    3: [("for ($i=1; $i<=3; $i++) echo $i . ' ';", "1 2 3 ")],
    4: [("$arr = [3, 1, 2];\nsort($arr);\necho $arr[0];", "1")],
    5: [("echo strtoupper('hello');", "HELLO"), ("echo str_replace('o', '0', 'hello');", "hell0")],
    6: [("function square(int $n): int { return $n * $n; }\necho square(5);", "25")],
    7: [("class Point { public function __construct(public int $x, public int $y) {} }\necho (new Point(3,4))->x;", "3")],
    8: [("interface Shape { public function area(): float; }\n// implementation", "Interface")],
    9: [("try { throw new Exception('oops'); } catch (Exception $e) { echo $e->getMessage(); }", "oops")],
    10: [("$content = file_get_contents('test.txt');", "File content")],
    11: [("$pdo = new PDO('sqlite::memory:');", "Connected")],
    12: [("// $_GET['id'] ?? null", "Request param")],
    13: [("echo json_encode(['a' => 1, 'b' => 2]);", '{"a":1,"b":2}')],
    14: [("echo PHP_VERSION;", "8.x.x")],
    15: [("echo implode(',', [1,2,3]);", "1,2,3")],
    16: [("echo strrev('hello');", "olleh")],
    17: [("echo array_sum([1,2,3,4,5]);", "15")],
    18: [("// Stack: array_push/array_pop", "3")],
    19: [("// fib(10) = 55", "55")],
    20: [("echo 'PHP Project OK';", "PHP Project OK")],
}

ERROR_TEMPLATES = {
    0: [("echo 'hello'", "Пропущена точка с запятой ;")],
    1: [("$x = '5' + 'abc';\necho $x;", "Type juggling: 'abc' → 0, результат 5 (неожиданно)")],
    2: [("echo $undefined_var;", "Undefined variable warning")],
    3: [("foreach ($arr as $item)\n    echo $item;\n    echo 'done';", "Без {} только одна строка в foreach")],
    4: [("$arr = [1,2,3];\necho $arr[5];", "Undefined array key 5")],
    5: [("function f(): int { return 'hello'; }", "Return type mismatch: string vs int")],
}


def get_data():
    return generate_lang_data("php", "PHP", CHAPTERS, YOUTUBE_POOL, CODE_TEMPLATES, ERROR_TEMPLATES)
