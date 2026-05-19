#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""lang_kotlin.py"""
from lang_template import generate_lang_data

CHAPTERS = [
    ("Введение в Kotlin", "🚀", ["Что такое Kotlin", "Установка JDK", "IntelliJ IDEA", "Hello World", "fun main()", "println()", "Комментарии", "Kotlin REPL", "Kotlin Playground", "Gradle + Kotlin", "Kotlin Script .kts", "Kotlin vs Java", "Null safety обзор", "Версии Kotlin", "Kotlin Multiplatform", "Android + Kotlin", "Server-side Kotlin", "Kotlin/JS", "Kotlin/Native", "Итоги: первый проект"]),
    ("Переменные и типы", "📝", ["val и var", "Int/Long", "Double/Float", "String", "Boolean", "Char", "Type inference", "Nullable types ?", "String templates", "Raw strings", "Numbers", "Type conversion", "Any", "Unit", "Nothing", "Pair/Triple", "Type checks is", "Smart casts", "Explicit casts as", "Итоги: конвертер"]),
    ("Операторы", "➕", ["Арифметические", "Сравнения", "Логические", "Ranges ..", "in оператор", "Elvis оператор ?:", "Safe call ?.", "Not-null assertion !!", "Equality == vs ===", "Destructuring", "Spread *", "Infix functions", "Operator overloading", "Invoke operator", "Indexed access []", "Augmented assignment", "Bitwise operations", "Lazy evaluation", "Scope functions", "Итоги: выражения"]),
    ("Управление потоком", "🔀", ["if expression", "when expression", "when без аргумента", "for loop", "while/do-while", "Ranges", "downTo/step", "break/continue", "Labels", "return из lambda", "Вложенные циклы", "repeat()", "Pattern matching when", "Sealed + when", "Exhaustive when", "Smart cast в when", "Guard conditions", "Destructuring в for", "Sequences", "Итоги: игра"]),
    ("Коллекции", "📦", ["List", "MutableList", "Set/MutableSet", "Map/MutableMap", "listOf/mutableListOf", "Iteration", "map/filter", "flatMap", "reduce/fold", "groupBy", "associate", "partition", "zip/unzip", "sorted/sortedBy", "distinct", "take/drop", "chunked/windowed", "Sequences", "Collection builders", "Итоги: обработка данных"]),
    ("Функции", "⚙️", ["fun определение", "Параметры", "Default values", "Named arguments", "Single-expression", "Unit return", "vararg", "Infix functions", "Local functions", "Extension functions", "Higher-order functions", "Lambda expressions", "Anonymous functions", "Closures", "Inline functions", "Рекурсия", "tailrec", "Generic functions", "Reified types", "Итоги: утилиты"]),
    ("Null Safety", "🛡️", ["Nullable types", "Safe calls ?.", "Elvis ?:", "Not-null !! ", "Safe casts as?", "let scope function", "also/apply/run/with", "Nullable collections", "filterNotNull()", "requireNotNull()", "checkNotNull()", "Platform types", "Java interop nulls", "Lateinit", "Lazy initialization", "Delegates", "Observable delegates", "Custom delegates", "Null safety patterns", "Итоги: null-safe код"]),
    ("ООП: Классы", "🏗️", ["class определение", "Primary constructor", "Secondary constructors", "init блок", "Properties", "Getter/Setter", "Backing field", "Data classes", "copy()", "Destructuring", "Enum classes", "Sealed classes", "Sealed interfaces", "Object declarations", "Companion object", "Nested/Inner classes", "Value classes", "Type aliases", "Delegation by", "Итоги: модели"]),
    ("ООП: Наследование", "🏛️", ["open/final", "Наследование", "override", "super", "Abstract classes", "Interfaces", "Interface default methods", "Multiple interfaces", "Полиморфизм", "Type checks is", "Smart casts", "Sealed hierarchies", "Visitor pattern", "Strategy pattern", "Template method", "Delegation pattern", "Composition", "Mixins через interfaces", "Generic inheritance", "Итоги: иерархия"]),
    ("Обработка ошибок", "🛡️", ["try/catch/finally", "throw", "Exception types", "Custom exceptions", "try as expression", "Nothing type", "runCatching", "Result type", "fold/getOrElse", "recover", "require/check", "assert", "Error handling patterns", "Sealed class errors", "Either pattern", "Validation", "Logging", "Coroutine exceptions", "SupervisorJob", "Итоги: надёжный код"]),
    ("Корутины", "⚡", ["Coroutines intro", "suspend functions", "runBlocking", "launch", "async/await", "Dispatchers", "CoroutineScope", "Job", "Cancellation", "Timeouts", "Structured concurrency", "Flow basics", "Flow operators", "StateFlow", "SharedFlow", "Channel", "select", "Mutex", "SupervisorScope", "Итоги: async приложение"]),
    ("Расширения и DSL", "🔧", ["Extension functions", "Extension properties", "Companion extensions", "Scope functions", "let/also/apply/run/with", "Builder pattern", "Type-safe builders", "DSL basics", "HTML DSL", "Gradle Kotlin DSL", "Infix functions", "Operator overloading", "Invoke convention", "Lambda with receiver", "Context receivers", "Annotation processing", "KSP", "Compiler plugins", "Contracts", "Итоги: свой DSL"]),
    ("Android основы", "📱", ["Activity", "Fragment", "ViewModel", "LiveData", "Jetpack Compose", "Composable functions", "@Composable", "State management", "remember/mutableStateOf", "LazyColumn", "Navigation", "Room Database", "Retrofit", "Hilt DI", "Coroutines + Android", "Flow + UI", "WorkManager", "DataStore", "Testing Android", "Итоги: Android app"]),
    ("Тестирование", "🧪", ["JUnit 5", "Assertions", "Test lifecycle", "Parameterized tests", "MockK", "Mocking", "Coroutine testing", "Flow testing", "Turbine", "Kotest", "Property-based testing", "Integration tests", "TestContainers", "Ktor testing", "Android testing", "Espresso", "Compose testing", "Coverage", "TDD", "Итоги: test suite"]),
    ("Стандартная библиотека", "📚", ["kotlin.collections", "kotlin.text", "kotlin.io", "kotlin.math", "kotlin.ranges", "kotlin.sequences", "kotlin.comparisons", "kotlin.random", "kotlin.time", "kotlin.reflect", "Regex", "File operations", "Process execution", "System properties", "Annotations", "Serialization", "kotlinx.datetime", "kotlinx.coroutines", "kotlinx.serialization", "Итоги: утилиты"]),
    ("Задачи: Строки", "🧵", ["Реверс строки", "Палиндром", "Анаграммы", "Подсчёт символов", "Сжатие строки", "Поиск подстроки", "Разворот слов", "CamelCase конвертер", "Валидация скобок", "Римские числа", "Шифр Цезаря", "Longest common prefix", "Longest palindrome", "Группировка анаграмм", "Декодирование строки", "Минимальное окно", "Regex задачи", "String extensions", "buildString", "Итоги: текстовый процессор"]),
    ("Задачи: Коллекции", "🔢", ["Two Sum", "Сортировка", "Бинарный поиск", "Максимальный подмассив", "Слияние отсортированных", "Удаление дубликатов", "Поворот массива", "Скользящее окно", "Два указателя", "Prefix sum", "Kadane's algorithm", "Flatten nested", "Chunk/Windowed", "Intersection/Union", "Matrix rotation", "Spiral matrix", "Product except self", "Merge intervals", "Sequence задачи", "Итоги: алгоритмы"]),
    ("Задачи: Структуры данных", "🌳", ["Stack", "Queue", "LinkedList", "Binary Tree", "BST", "BFS/DFS", "Hash Table", "Graph", "Heap", "Trie", "LRU Cache", "Min Stack", "Circular Buffer", "Deque", "Disjoint Set", "Segment Tree", "Immutable structures", "Persistent data structures", "Functional collections", "Итоги: библиотека"]),
    ("Задачи: Алгоритмы", "🧠", ["Рекурсия", "Мемоизация", "Dynamic Programming", "Fibonacci", "Knapsack", "LCS", "Coin Change", "Жадные алгоритмы", "Backtracking", "N-Queens", "Divide and Conquer", "Bit manipulation", "Топологическая сортировка", "Dijkstra", "A*", "Coroutine-based algorithms", "Flow-based processing", "Parallel algorithms", "Functional algorithms", "Итоги: олимпиада"]),
    ("Задачи: Числа и математика", "🔢", ["Факториал", "Степень числа", "НОД и НОК", "Простые числа", "Решето Эратосфена", "Числа Фибоначчи", "Числа Армстронга", "Совершенные числа", "Перевод систем счисления", "Битовые операции", "XOR трюки", "Подсчёт битов", "Степень двойки", "Обратное число", "Корень числа", "Логарифм", "Комбинаторика", "Вероятность", "Матричные операции", "Итоги: математическая библиотека"]),
    ("Финальный проект", "🏆", ["Планирование", "Архитектура Clean", "Gradle multi-module", "DI (Hilt/Koin)", "Networking (Ktor/Retrofit)", "Database (Room/Exposed)", "Testing strategy", "CI/CD", "Docker", "Ktor server", "Compose Multiplatform", "KMP shared logic", "Performance", "Security", "Monitoring", "Documentation (KDoc)", "Publishing", "Code review", "Open source", "Итоги: готовый проект"]),
]

YOUTUBE_POOL = [
    ("F9UC9DY-vIU", "Kotlin Full Course - freeCodeCamp"),
    ("EExSSotojVI", "Kotlin Tutorial - Traversy"),
    ("5flXf8nuq60", "Kotlin for Beginners"),
    ("BCSlZIUj18Y", "Kotlin Coroutines"),
    ("TEXaoSC_8lQ", "Kotlin Android"),
    ("t-5YRXE4fSU", "Kotlin OOP"),
    ("e7WIPwRd2s0", "Kotlin Flow"),
    ("6P20npkvcb8", "Kotlin DSL"),
]

CODE_TEMPLATES = {
    0: [('fun main() { println("Hello, Kotlin!") }', "Hello, Kotlin!")],
    1: [("val x: Int = 42\nprintln(x * 2)", "84"), ("val name = \"Kotlin\"\nprintln(name.length)", "6")],
    2: [("val x: Int? = null\nprintln(x ?: 0)", "0")],
    3: [("for (i in 1..3) print(\"$i \")", "1 2 3 ")],
    4: [("val list = listOf(3, 1, 2)\nprintln(list.sorted())", "[1, 2, 3]")],
    5: [("fun square(n: Int) = n * n\nprintln(square(5))", "25")],
    6: [("val name: String? = null\nprintln(name?.length ?: \"null\")", "null")],
    7: [("data class Point(val x: Int, val y: Int)\nprintln(Point(3, 4))", "Point(x=3, y=4)")],
    8: [("interface Shape { fun area(): Double }\n// implementation", "Interface defined")],
    9: [("val result = runCatching { 1 / 0 }\nprintln(result.isFailure)", "true")],
    10: [("// launch { delay(1000); println(\"Done\") }", "Done")],
    11: [("fun String.addExcl() = this + \"!\"\nprintln(\"Hi\".addExcl())", "Hi!")],
    12: [("// Compose: Text(\"Hello\")", "Hello")],
    13: [("// @Test fun testAdd() { assertEquals(3, add(1,2)) }", "Test passes")],
    14: [("println(listOf(1,2,3).sum())", "6")],
    15: [("println(\"hello\".reversed())", "olleh")],
    16: [("println(listOf(1,2,3,4).filter { it % 2 == 0 })", "[2, 4]")],
    17: [("// Stack: push(1,2,3), pop() -> 3", "3")],
    18: [("// fib(10) = 55", "55")],
    19: [("println(\"Kotlin Project OK\")", "Kotlin Project OK")],
    20: [("println(\"Done!\")", "Done!")],
}

ERROR_TEMPLATES = {
    0: [("val x = 5\nx = 10", "Val cannot be reassigned")],
    1: [("val x: Int = \"hello\"", "Type mismatch: String vs Int")],
    2: [("val x: String? = null\nprintln(x.length)", "Only safe (?.) or non-null (!!) calls allowed on nullable")],
    3: [("for (i in 1..10)\n    println(i)\n    println(\"done\")", "Без {} только одна строка в теле цикла")],
    4: [("val list = listOf(1,2,3)\nlist.add(4)", "listOf возвращает immutable List — используйте mutableListOf")],
    5: [("fun f(): Int { }", "Missing return statement")],
}


def get_data():
    return generate_lang_data("kotlin", "Kotlin", CHAPTERS, YOUTUBE_POOL, CODE_TEMPLATES, ERROR_TEMPLATES)
