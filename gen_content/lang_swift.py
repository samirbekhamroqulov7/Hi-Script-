#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""lang_swift.py"""
from lang_template import generate_lang_data

CHAPTERS = [
    ("Введение в Swift", "🚀", ["Что такое Swift", "Xcode установка", "Playground", "Hello World", "print()", "Комментарии", "Точка с запятой", "REPL", "Swift Package Manager", "Структура проекта", "Версии Swift", "Swift vs Objective-C", "Компиляция swiftc", "Xcode shortcuts", "Debugging", "Breakpoints", "LLDB", "Instruments", "Swift.org", "Итоги: первое приложение"]),
    ("Переменные и типы", "📝", ["var и let", "Int", "Double/Float", "String", "Bool", "Character", "Tuples", "Optionals", "Type inference", "Type annotation", "Type aliases", "String interpolation", "Multiline strings", "Unicode", "Numeric literals", "Type conversion", "Any и AnyObject", "Nil", "Optional binding if let", "Итоги: конвертер"]),
    ("Операторы", "➕", ["Арифметические", "Сравнения", "Логические", "Тернарный", "Nil-coalescing ??", "Range operators ...", "Range ..<", "Unary operators", "Compound assignment", "Identity === !==", "Pattern matching ~=", "Custom operators", "Operator overloading", "Prefix/Postfix/Infix", "Precedence groups", "Overflow operators &+", "Bitwise operators", "Shift operators", "String operators", "Итоги: выражения"]),
    ("Управление потоком", "🔀", ["if/else", "guard", "switch", "Pattern matching", "where clause", "for-in", "while", "repeat-while", "break", "continue", "fallthrough", "Labeled statements", "Stride", "Вложенные циклы", "Switch с tuples", "Switch с ranges", "Value binding", "Compound cases", "if case let", "Итоги: игра"]),
    ("Коллекции", "📦", ["Array", "Array методы", "Set", "Set операции", "Dictionary", "Dictionary методы", "Iteration", "map/filter/reduce", "compactMap", "flatMap", "sorted/reversed", "contains/first/last", "enumerated()", "zip()", "Subscripts", "Collection protocols", "Sequence protocol", "LazySequence", "Slice", "Итоги: менеджер данных"]),
    ("Функции", "⚙️", ["func определение", "Параметры", "Return values", "Multiple return (tuples)", "Argument labels", "Default values", "Variadic parameters", "inout параметры", "Function types", "Nested functions", "Closures", "Trailing closures", "Capturing values", "Escaping closures", "@autoclosure", "Higher-order functions", "Рекурсия", "Generic functions", "throws functions", "Итоги: утилиты"]),
    ("Closures", "🔒", ["Closure syntax", "Trailing closure", "Shorthand $0 $1", "Capturing values", "Reference cycles", "weak/unowned", "Escaping closures", "@autoclosure", "Closure as parameter", "Returning closures", "map с closures", "filter с closures", "reduce с closures", "sorted с closures", "compactMap closures", "Completion handlers", "Async closures", "Sendable closures", "Actor isolation", "Итоги: callback система"]),
    ("ООП: Структуры и классы", "🏗️", ["struct vs class", "Properties", "Stored properties", "Computed properties", "Property observers", "Type properties", "Methods", "Mutating methods", "Initializers", "Designated init", "Convenience init", "Failable init", "Deinitializer", "Subscripts", "Inheritance", "Override", "final", "Type casting", "Nested types", "Итоги: модели данных"]),
    ("Протоколы", "📋", ["Protocol определение", "Property requirements", "Method requirements", "Mutating methods", "Init requirements", "Protocol as type", "Delegation", "Protocol extensions", "Default implementations", "Protocol composition", "Conditional conformance", "Associated types", "Opaque types some", "Existential types any", "Protocol inheritance", "Class-only protocols", "Optional requirements", "Equatable/Hashable", "Codable", "Итоги: протокольная архитектура"]),
    ("Обработка ошибок", "🛡️", ["Error protocol", "throw/throws", "do-catch", "try/try?/try!", "Propagating errors", "Custom Error types", "LocalizedError", "Recovery", "Result type", "Result + async", "Assertions", "Preconditions", "fatalError", "Guard + throw", "Rethrowing functions", "Typed throws (Swift 6)", "Error handling patterns", "Logging errors", "Monitoring", "Итоги: надёжный код"]),
    ("Generics", "🧬", ["Generic functions", "Generic types", "Type constraints", "Associated types", "where clauses", "Generic subscripts", "Protocol + generics", "Opaque types", "some keyword", "any keyword", "Primary associated types", "Generic extensions", "Conditional conformance", "Type erasure", "AnyHashable", "Phantom types", "Result builders", "Property wrappers", "Macro basics", "Итоги: generic библиотека"]),
    ("Concurrency", "⚡", ["async/await", "Task", "TaskGroup", "async let", "Actor", "Sendable", "MainActor", "AsyncSequence", "AsyncStream", "Continuation", "Structured concurrency", "Unstructured tasks", "Task cancellation", "Task priority", "Global actors", "Isolation", "Data race safety", "Swift 6 strict concurrency", "Distributed actors", "Итоги: async приложение"]),
    ("Memory Management", "🧠", ["ARC основы", "Strong references", "Weak references", "Unowned references", "Reference cycles", "Closure capture lists", "Value types vs reference", "Copy-on-write", "Memory layout", "withUnsafePointer", "UnsafePointer", "ManagedBuffer", "Autoreleasepool", "Memory leaks detection", "Instruments Leaks", "Zombie objects", "Allocation tracking", "Performance tips", "Stack vs Heap", "Итоги: оптимизация памяти"]),
    ("SwiftUI основы", "📱", ["View protocol", "Text", "Image", "Button", "VStack/HStack/ZStack", "@State", "@Binding", "@ObservedObject", "@EnvironmentObject", "NavigationStack", "List", "ForEach", "Sheet/Alert", "Modifiers", "Custom views", "Preview", "Animations", "Gestures", "Data flow", "Итоги: UI приложение"]),
    ("Стандартная библиотека", "📚", ["Foundation", "String API", "Collection API", "Numeric protocols", "Codable", "JSONEncoder/Decoder", "DateFormatter", "URLSession", "FileManager", "UserDefaults", "NotificationCenter", "Combine basics", "Publisher/Subscriber", "Operators Combine", "Timer", "DispatchQueue", "OperationQueue", "os.log", "Regex (Swift 5.7)", "Итоги: утилиты"]),
    ("Задачи: Строки", "🧵", ["Реверс строки", "Палиндром", "Анаграммы", "Подсчёт символов", "Сжатие строки", "Поиск подстроки", "Разворот слов", "CamelCase конвертер", "Валидация скобок", "Римские числа", "Шифр Цезаря", "Longest common prefix", "Longest palindrome", "Группировка анаграмм", "Декодирование строки", "Минимальное окно", "Regex задачи", "Unicode обработка", "String.Index", "Итоги: текстовый процессор"]),
    ("Задачи: Коллекции", "🔢", ["Two Sum", "Сортировка", "Бинарный поиск", "Максимальный подмассив", "Слияние отсортированных", "Удаление дубликатов", "Поворот массива", "Скользящее окно", "Два указателя", "Prefix sum", "Kadane's algorithm", "Flatten nested", "Chunk array", "Intersection/Union", "Matrix rotation", "Spiral matrix", "Product except self", "Container with water", "Merge intervals", "Итоги: алгоритмы"]),
    ("Задачи: Структуры данных", "🌳", ["Stack", "Queue", "LinkedList", "Doubly LinkedList", "Binary Tree", "BST", "BFS/DFS", "Hash Table", "Graph", "Heap", "Trie", "LRU Cache", "Min Stack", "Circular Buffer", "Deque", "Disjoint Set", "Segment Tree", "Red-Black Tree", "B-Tree", "Итоги: библиотека"]),
    ("Задачи: Алгоритмы", "🧠", ["Рекурсия", "Мемоизация", "Dynamic Programming", "Fibonacci", "Knapsack", "LCS", "Coin Change", "Жадные алгоритмы", "Backtracking", "N-Queens", "Divide and Conquer", "Bit manipulation", "Топологическая сортировка", "Dijkstra", "A*", "Sliding window", "Two pointers", "Monotonic stack", "Interval scheduling", "Итоги: олимпиада"]),
    ("Задачи: Числа и математика", "🔢", ["Факториал", "Степень числа", "НОД и НОК", "Простые числа", "Решето Эратосфена", "Числа Фибоначчи", "Числа Армстронга", "Совершенные числа", "Перевод систем счисления", "Битовые операции", "XOR трюки", "Подсчёт битов", "Степень двойки", "Обратное число", "Корень числа", "Логарифм", "Комбинаторика", "Вероятность", "Матричные операции", "Итоги: математическая библиотека"]),
    ("Финальный проект", "🏆", ["Планирование", "Архитектура MVVM", "SwiftUI app", "Networking layer", "Data persistence", "Core Data/SwiftData", "Authentication", "Push notifications", "Unit tests XCTest", "UI tests", "Performance testing", "Accessibility", "Localization", "App Store подготовка", "CI/CD (Xcode Cloud)", "Code signing", "TestFlight", "App Review", "Analytics", "Итоги: готовое приложение"]),
]

YOUTUBE_POOL = [
    ("comQ7NDWXO4", "Swift Full Course - freeCodeCamp"),
    ("CwA1VWP0Ldw", "Swift Tutorial - CodeWithChris"),
    ("8Xg7E9shXQw", "Swift for Beginners"),
    ("EJQW864XpmA", "SwiftUI Tutorial"),
    ("n5X_V81OYnQ", "Swift OOP"),
    ("ySa58y1SRy0", "Swift Concurrency"),
    ("F2ojC6TNwws", "Swift Generics"),
    ("09TeUXjzpKs", "Swift Protocols"),
]

CODE_TEMPLATES = {
    0: [('print("Hello, Swift!")', "Hello, Swift!")],
    1: [("let x: Int = 42\nprint(x * 2)", "84"), ("var name = \"Swift\"\nprint(name.count)", "5")],
    2: [("let a = 10\nprint(a > 5 ? \"big\" : \"small\")", "big")],
    3: [("for i in 1...3 { print(i, terminator: \" \") }", "1 2 3 ")],
    4: [("let arr = [3, 1, 2]\nprint(arr.sorted())", "[1, 2, 3]")],
    5: [("func square(_ n: Int) -> Int { return n * n }\nprint(square(5))", "25")],
    6: [("let double = { (x: Int) -> Int in x * 2 }\nprint(double(7))", "14")],
    7: [("struct Point { var x: Int; var y: Int }\nlet p = Point(x: 3, y: 4)\nprint(p.x)", "3")],
    8: [("protocol Greetable { func greet() -> String }\n// conformance", "Protocol defined")],
    9: [("enum AppError: Error { case notFound }\ndo { throw AppError.notFound } catch { print(error) }", "notFound")],
    10: [("func identity<T>(_ value: T) -> T { return value }\nprint(identity(42))", "42")],
    11: [("// async let result = fetchData()\n// await result", "Async result")],
    12: [("class Node { var value: Int; weak var next: Node?; init(_ v: Int) { value = v } }", "ARC managed")],
    13: [("// SwiftUI: Text(\"Hello\").font(.title)", "Hello")],
    14: [("import Foundation\nprint(Date())", "Current date")],
    15: [("let s = String(\"hello\".reversed())\nprint(s)", "olleh")],
    16: [("print([1,2,3,4,5].filter { $0 % 2 == 0 })", "[2, 4]")],
    17: [("// Stack: push(1), push(2), pop() -> 2", "2")],
    18: [("// fib(10) = 55", "55")],
    19: [("print(\"Swift Project OK\")", "Swift Project OK")],
    20: [("print(\"Done!\")", "Done!")],
}

ERROR_TEMPLATES = {
    0: [("let x = 5\nx = 10", "Cannot assign to 'let' constant")],
    1: [("let x: Int = \"hello\"", "Cannot convert String to Int")],
    2: [("var x: Int? = nil\nprint(x!)", "Fatal error: unexpectedly found nil")],
    3: [("for i in 1..5 { }", "Нужен ... или ..<, а не ..")],
    4: [("let arr = [1,2,3]\narr.append(4)", "Cannot mutate let array — используйте var")],
    5: [("func f() -> Int { }", "Missing return in function")],
}


def get_data():
    return generate_lang_data("swift", "Swift", CHAPTERS, YOUTUBE_POOL, CODE_TEMPLATES, ERROR_TEMPLATES)
