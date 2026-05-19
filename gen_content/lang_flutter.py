#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""lang_flutter.py — Flutter/Dart"""
from lang_template import generate_lang_data

CHAPTERS = [
    ("Введение в Dart", "🚀", ["Что такое Dart", "Установка Dart SDK", "Hello World", "main()", "print()", "Комментарии", "DartPad", "Dart vs JavaScript", "Dart vs Java", "Типизация", "Null safety", "Sound null safety", "Dart CLI", "pub package manager", "pubspec.yaml", "Dart DevTools", "Hot reload", "Flutter SDK", "flutter create", "Итоги: первый проект"]),
    ("Переменные и типы", "📝", ["var", "final/const", "int", "double", "String", "bool", "num", "dynamic", "Object", "Null safety types", "Late variables", "Type inference", "String interpolation", "Multiline strings", "Runes", "Symbols", "Type test operators", "Type cast", "Typedef", "Итоги: конвертер"]),
    ("Операторы", "➕", ["Арифметические", "Сравнения", "Логические", "Побитовые", "Присваивания", "Тернарный", "Null-aware ??", "Null-aware assignment ??=", "Cascade ..", "Spread ...", "Collection if", "Collection for", "Type test is/is!", "Conditional access ?.", "Bang operator !", "Equality == ", "Identical identical()", "Pattern matching", "Switch expressions", "Итоги: выражения"]),
    ("Управление потоком", "🔀", ["if/else", "switch", "Switch expressions (Dart 3)", "Patterns", "for loop", "for-in", "while", "do-while", "break/continue", "Labels", "assert", "Guard patterns", "Sealed + switch", "Exhaustive switch", "Logical patterns", "Object patterns", "Record patterns", "Wildcard _", "If-case", "Итоги: игра"]),
    ("Коллекции", "📦", ["List", "List методы", "Set", "Map", "Iterable", "map/where/reduce", "expand", "fold", "every/any", "firstWhere/singleWhere", "sort/sorted", "toList/toSet", "List.generate", "Map.fromEntries", "Spread operator", "Collection if/for", "Unmodifiable views", "Queue", "LinkedList", "Итоги: обработка данных"]),
    ("Функции", "⚙️", ["Определение функции", "Arrow syntax =>", "Optional parameters []", "Named parameters {}", "Required named", "Default values", "First-class functions", "Anonymous functions", "Closures", "Typedef", "Higher-order functions", "Рекурсия", "Extension methods", "Static methods", "Factory constructors", "Tear-offs", "Generic functions", "Async functions", "Generator functions", "Итоги: утилиты"]),
    ("ООП: Классы", "🏗️", ["class определение", "Constructors", "Named constructors", "Factory constructors", "Initializer lists", "this keyword", "Properties", "Getter/Setter", "Private _members", "Static members", "Const constructors", "Enum", "Enhanced enums", "Mixin", "Abstract classes", "Interfaces (implicit)", "Sealed classes (Dart 3)", "Extension types", "Records", "Итоги: модели"]),
    ("ООП: Наследование", "🏛️", ["extends", "super", "Override", "@override", "Abstract methods", "Interfaces", "implements", "Mixins with", "Mixin constraints on", "Полиморфизм", "Type checks is", "Type casts as", "Covariant", "Sealed class hierarchies", "Pattern matching + types", "Visitor pattern", "Strategy pattern", "Composition", "Delegation", "Итоги: архитектура"]),
    ("Асинхронность", "⚡", ["Future", "async/await", "then/catchError", "Future.wait", "Future.delayed", "Stream", "StreamController", "async* generators", "yield/yield*", "Stream transformers", "StreamSubscription", "Broadcast streams", "Completer", "Isolates", "compute()", "Zones", "Timer", "Event loop", "Microtasks", "Итоги: async приложение"]),
    ("Обработка ошибок", "🛡️", ["try/catch/finally", "throw", "Exception vs Error", "Custom exceptions", "on clause", "rethrow", "Stack trace", "Zone error handling", "Future errors", "Stream errors", "Result pattern", "Either pattern", "Assertions", "Logging", "Null safety как защита", "Late initialization errors", "Type errors", "State errors", "Concurrent errors", "Итоги: надёжный код"]),
    ("Flutter: Виджеты", "📱", ["Widget tree", "StatelessWidget", "StatefulWidget", "setState", "BuildContext", "Key", "Container", "Text", "Image", "Icon", "Row/Column", "Stack", "Expanded/Flexible", "Padding/Margin", "SizedBox", "ListView", "GridView", "CustomScrollView", "Slivers", "Итоги: UI layout"]),
    ("Flutter: Состояние", "🔄", ["setState", "InheritedWidget", "Provider", "ChangeNotifier", "Consumer/Selector", "Riverpod", "StateNotifier", "BLoC pattern", "Cubit", "GetX basics", "ValueNotifier", "StreamBuilder", "FutureBuilder", "State management выбор", "Immutable state", "Redux pattern", "MobX", "Signals", "Reactive programming", "Итоги: state management"]),
    ("Flutter: Навигация", "🧭", ["Navigator.push/pop", "Named routes", "onGenerateRoute", "GoRouter", "Nested navigation", "Bottom navigation", "Drawer", "TabBar", "Deep linking", "Path parameters", "Query parameters", "Guards/Redirects", "Shell routes", "Transitions", "Hero animations", "Page transitions", "Back handling", "Navigation state", "Web routing", "Итоги: навигация"]),
    ("Flutter: Networking", "🌐", ["http package", "dio package", "GET/POST/PUT/DELETE", "JSON parsing", "Model classes", "json_serializable", "Freezed", "Error handling HTTP", "Interceptors", "Retry logic", "Caching", "Pagination", "WebSocket", "GraphQL", "REST API client", "Authentication tokens", "Refresh tokens", "Multipart upload", "Download files", "Итоги: API клиент"]),
    ("Flutter: Хранение", "💾", ["SharedPreferences", "Hive", "SQLite (sqflite)", "Drift (Moor)", "Isar", "ObjectBox", "File storage", "Path provider", "Secure storage", "Encrypted storage", "Cache strategies", "Offline first", "Sync patterns", "Migration", "Schema versioning", "Backup/Restore", "Cloud Firestore", "Supabase", "Realm", "Итоги: persistence"]),
    ("Задачи: Dart", "🧵", ["Реверс строки", "Палиндром", "Анаграммы", "FizzBuzz", "Fibonacci", "Факториал", "Сортировка", "Бинарный поиск", "Two Sum", "Валидация скобок", "Римские числа", "Шифр Цезаря", "List comprehension", "Map operations", "Stream processing", "Extension methods задачи", "Pattern matching задачи", "Async задачи", "Isolate задачи", "Итоги: Dart мастер"]),
    ("Задачи: Flutter UI", "🎨", ["Custom Button", "Animated Container", "Gradient backgrounds", "Custom painter", "Clip widgets", "Responsive layout", "Adaptive design", "Custom scroll", "Parallax effect", "Glassmorphism", "Neumorphism", "Dark/Light theme", "Custom fonts", "Lottie animations", "Rive animations", "Shimmer effect", "Pull to refresh", "Infinite scroll", "Drag and drop", "Итоги: UI библиотека"]),
    ("Задачи: Архитектура", "🏛️", ["Clean Architecture", "Repository pattern", "Use Cases", "Dependency Injection", "Service Locator", "MVVM", "MVC", "MVP", "BLoC architecture", "Feature-first structure", "Layer-first structure", "Error handling layer", "Logging layer", "Analytics layer", "Testing architecture", "Modular app", "Package extraction", "Plugin development", "Platform channels", "Итоги: production app"]),
    ("Задачи: Алгоритмы", "🧠", ["Рекурсия", "Мемоизация", "Dynamic Programming", "Graph algorithms", "Tree algorithms", "Sorting algorithms", "Search algorithms", "String algorithms", "Math algorithms", "Greedy algorithms", "Backtracking", "Divide and Conquer", "Bit manipulation", "Sliding window", "Two pointers", "Stack/Queue задачи", "Heap задачи", "Trie задачи", "DP on trees", "Итоги: алгоритмы"]),
    ("Задачи: Числа и математика", "🔢", ["Факториал", "Степень числа", "НОД и НОК", "Простые числа", "Решето Эратосфена", "Числа Фибоначчи", "Числа Армстронга", "Совершенные числа", "Перевод систем счисления", "Битовые операции", "XOR трюки", "Подсчёт битов", "Степень двойки", "Обратное число", "Корень числа", "Логарифм", "Комбинаторика", "Вероятность", "Матричные операции", "Итоги: математическая библиотека"]),
    ("Финальный проект", "🏆", ["Планирование", "UI/UX дизайн", "Архитектура", "State management", "API integration", "Local storage", "Authentication", "Push notifications", "Analytics", "Crash reporting", "Performance", "Testing", "CI/CD", "Flavors/Environments", "App signing", "Store submission", "Code review", "Documentation", "Monitoring", "Итоги: production app"]),
]

YOUTUBE_POOL = [
    ("1ukSR1GRtMU", "Flutter Full Course - freeCodeCamp"),
    ("VPvVD8t02U8", "Flutter Tutorial - Net Ninja"),
    ("x0uinJvhNxI", "Flutter for Beginners"),
    ("fq4N0hgOWzU", "Flutter State Management"),
    ("D4nhaszNW4o", "Flutter + Firebase"),
    ("CDMhIIgGbYk", "Dart Programming"),
    ("pTJJsmejUOQ", "Flutter Animations"),
    ("HQ_ytw58tC8", "Flutter Clean Architecture"),
]

CODE_TEMPLATES = {
    0: [("void main() { print('Hello, Dart!'); }", "Hello, Dart!")],
    1: [("int x = 42;\nprint(x * 2);", "84"), ("String name = 'Dart';\nprint(name.length);", "4")],
    2: [("int? x = null;\nprint(x ?? 0);", "0")],
    3: [("for (var i = 1; i <= 3; i++) { stdout.write('$i '); }", "1 2 3 ")],
    4: [("var list = [3, 1, 2];\nlist.sort();\nprint(list);", "[1, 2, 3]")],
    5: [("int square(int n) => n * n;\nprint(square(5));", "25")],
    6: [("class Point { final int x, y; Point(this.x, this.y); }\nprint(Point(3,4).x);", "3")],
    7: [("abstract class Shape { double area(); }\n// implementation", "Abstract class")],
    8: [("Future<int> fetchData() async { return 42; }\nfetchData().then(print);", "42")],
    9: [("try { throw FormatException('bad'); } catch (e) { print(e); }", "FormatException: bad")],
    10: [("// Widget build: Container(child: Text('Hi'))", "Hi")],
    11: [("// setState(() { counter++; })", "State updated")],
    12: [("// Navigator.push(context, MaterialPageRoute(...))", "Navigation")],
    13: [("// final response = await http.get(Uri.parse(url));", "Response")],
    14: [("// SharedPreferences.getInstance()", "Storage")],
    15: [("print('hello'.split('').reversed.join());", "olleh")],
    16: [("// CustomPainter: canvas.drawCircle(...)", "Custom paint")],
    17: [("// Clean Architecture: UseCase -> Repository -> DataSource", "Architecture")],
    18: [("// BFS: queue.add(root); while queue.isNotEmpty...", "BFS result")],
    19: [("print('Flutter Project OK');", "Flutter Project OK")],
    20: [("print('Done!');", "Done!")],
}

ERROR_TEMPLATES = {
    0: [("final x = 5;\nx = 10;", "Cannot assign to final variable")],
    1: [("int x = null;", "Null не может быть присвоен non-nullable int — используйте int?")],
    2: [("String? s = null;\nprint(s.length);", "Нужен null check: s?.length или s!.length")],
    3: [("List<int> list = [1,2,3];\nlist.add('4');", "Type error: String vs int")],
    4: [("const list = [1,2,3];\nlist.add(4);", "Cannot modify const list")],
    5: [("// Missing await\nFuture<int> f() async => 42;\nint x = f();", "Future<int> не может быть присвоен int — нужен await")],
}


def get_data():
    return generate_lang_data("flutter", "Flutter/Dart", CHAPTERS, YOUTUBE_POOL, CODE_TEMPLATES, ERROR_TEMPLATES)
