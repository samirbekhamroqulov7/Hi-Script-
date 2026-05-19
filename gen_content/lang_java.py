#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""lang_java.py — Java lesson data generator."""
import random, hashlib

CHAPTERS = [
    ("Введение в Java", "🚀", ["Что такое Java", "JDK установка", "Hello World", "javac компиляция", "JVM и байткод", "Структура программы", "main метод", "System.out.println", "Комментарии", "Javadoc", "Пакеты package", "import", "IDE: IntelliJ IDEA", "IDE: Eclipse", "Gradle основы", "Maven основы", "JAR файлы", "Classpath", "Java версии", "Итоги: первый проект"]),
    ("Переменные и типы", "📝", ["Примитивные типы", "int", "long", "double", "float", "char", "boolean", "byte/short", "String", "var (Java 10)", "Литералы", "Константы final", "Приведение типов", "Автоупаковка", "Wrapper классы", "Область видимости", "Именование переменных", "null", "Type inference", "Итоги: конвертер"]),
    ("Операторы и выражения", "➕", ["Арифметические", "Сравнения", "Логические", "Побитовые", "Присваивания", "Инкремент/декремент", "Тернарный ?:", "instanceof", "Приоритет", "Строковая конкатенация +", "Math класс", "Math.random()", "Math.abs/max/min", "Округление", "BigInteger", "BigDecimal", "Форматирование чисел", "Scanner ввод", "printf форматирование", "Итоги: калькулятор"]),
    ("Управление потоком", "🔀", ["if", "if-else", "else if", "switch", "switch expressions (Java 14)", "while", "do-while", "for", "Enhanced for", "break", "continue", "Вложенные циклы", "Метки циклов", "Pattern matching switch", "Guard patterns", "Итерация по массиву", "Итерация по коллекции", "Бесконечный цикл", "Паттерны циклов", "Итоги: угадай число"]),
    ("Массивы", "📋", ["Объявление массива", "Инициализация", "Доступ по индексу", "length", "Обход массива", "Arrays.sort()", "Arrays.fill()", "Arrays.copyOf()", "Arrays.toString()", "Многомерные массивы", "Jagged arrays", "Arrays.binarySearch()", "Arrays.equals()", "System.arraycopy()", "Массив объектов", "Varargs", "Возврат массива", "Массив как параметр", "Arrays.stream()", "Итоги: статистика"]),
    ("Строки", "🔤", ["String создание", "Неизменяемость String", "length()/charAt()", "substring()", "indexOf()/contains()", "equals()/compareTo()", "toUpperCase()/toLowerCase()", "trim()/strip()", "split()/join()", "replace()", "String.format()", "StringBuilder", "StringBuffer", "String Pool", "intern()", "Регулярные выражения", "Pattern/Matcher", "String templates (Java 21)", "Text blocks", "Итоги: парсер"]),
    ("Методы", "⚙️", ["Определение метода", "Параметры и возврат", "void методы", "Перегрузка", "Рекурсия", "Статические методы", "Передача по значению", "Varargs", "Method references", "Область видимости", "Стек вызовов", "StackOverflow", "Чистые функции", "Побочные эффекты", "Документирование", "Модификаторы доступа", "final методы", "abstract методы", "default методы", "Итоги: утилиты"]),
    ("ООП: Классы", "🏗️", ["class определение", "Конструктор", "this", "Инкапсуляция", "Getter/Setter", "toString()", "equals()/hashCode()", "Статические поля", "Статические методы", "Блоки инициализации", "Вложенные классы", "Inner classes", "Anonymous classes", "Record (Java 16)", "Sealed classes (Java 17)", "Паттерн Builder", "Паттерн Singleton", "Immutable objects", "Копирование объектов", "Итоги: класс Student"]),
    ("ООП: Наследование", "🏛️", ["extends", "super()", "Переопределение @Override", "Полиморфизм", "Абстрактные классы", "Интерфейсы", "implements", "default методы интерфейса", "Множественные интерфейсы", "instanceof", "Pattern matching instanceof", "Приведение типов", "Object класс", "Comparable", "Comparator", "Cloneable", "Serializable", "Marker interfaces", "Паттерн Strategy", "Итоги: система фигур"]),
    ("Обработка исключений", "🛡️", ["try-catch", "finally", "throw", "throws", "Checked exceptions", "Unchecked exceptions", "RuntimeException", "IOException", "Custom exceptions", "Multi-catch", "try-with-resources", "AutoCloseable", "Иерархия исключений", "Error vs Exception", "StackTrace", "Logging исключений", "Best practices", "Assertions", "Optional", "Итоги: надёжный парсер"]),
    ("Коллекции", "📦", ["Collection framework", "List interface", "ArrayList", "LinkedList", "Set interface", "HashSet", "TreeSet", "Map interface", "HashMap", "TreeMap", "Queue/Deque", "PriorityQueue", "Iterator", "ListIterator", "Collections utility", "Comparable/Comparator", "Unmodifiable collections", "Stream + Collections", "ConcurrentHashMap", "Итоги: менеджер данных"]),
    ("Дженерики", "🧬", ["Зачем дженерики", "Generic класс", "Generic метод", "Bounded types <T extends>", "Wildcards ?", "Upper bounded <? extends>", "Lower bounded <? super>", "Type erasure", "Generic интерфейсы", "Множественные bounds", "Generic конструктор", "Diamond operator <>", "Raw types", "Ограничения дженериков", "Рекурсивные bounds", "Generic и массивы", "Паттерн Producer/Consumer", "PECS принцип", "Reifiable types", "Итоги: generic контейнер"]),
    ("Файловый ввод-вывод", "📁", ["File класс", "Path/Paths", "Files utility", "FileReader/FileWriter", "BufferedReader/Writer", "try-with-resources для IO", "Scanner для файлов", "PrintWriter", "InputStream/OutputStream", "Бинарные файлы", "Сериализация", "ObjectInputStream/Output", "Properties файлы", "CSV обработка", "JSON (Jackson/Gson)", "XML парсинг", "NIO.2", "FileChannel", "WatchService", "Итоги: файловый менеджер"]),
    ("Многопоточность", "🧵", ["Thread класс", "Runnable", "start()/run()", "sleep()/join()", "synchronized", "volatile", "Deadlock", "ExecutorService", "ThreadPool", "Future/Callable", "CompletableFuture", "Atomic классы", "Lock/ReentrantLock", "Condition", "Semaphore", "CountDownLatch", "CyclicBarrier", "BlockingQueue", "Virtual Threads (Java 21)", "Итоги: параллельный поиск"]),
    ("Stream API и лямбды", "⚡", ["Lambda выражения", "Functional interfaces", "Predicate", "Function", "Consumer/Supplier", "Stream создание", "filter()", "map()", "flatMap()", "reduce()", "collect()", "Collectors", "forEach()", "sorted()", "distinct()/limit()/skip()", "Optional", "Parallel streams", "Method references", "Stream of primitives", "Итоги: обработка данных"]),
    ("Стандартная библиотека", "📚", ["java.lang", "java.util", "java.io", "java.nio", "java.time", "LocalDate/Time", "Duration/Period", "DateTimeFormatter", "java.math", "java.text", "java.net basics", "HttpClient (Java 11)", "java.util.regex", "java.util.concurrent", "java.util.stream", "Annotations", "Reflection basics", "Module system (Java 9)", "Records и Sealed", "Итоги: утилиты"]),
    ("Задачи: Строки", "🧵", ["Реверс строки", "Палиндром", "Анаграммы", "Подсчёт символов", "Сжатие строки", "Поиск подстроки", "Разворот слов", "CamelCase конвертер", "Валидация скобок", "Римские числа", "Шифр Цезаря", "Longest common prefix", "Longest palindrome", "Группировка анаграмм", "Декодирование строки", "Минимальное окно", "Регулярные выражения", "String permutations", "Wildcard matching", "Итоги: текстовый процессор"]),
    ("Задачи: Массивы", "🔢", ["Two Sum", "Сортировка пузырьком", "Быстрая сортировка", "Merge Sort", "Бинарный поиск", "Максимальный подмассив", "Слияние отсортированных", "Удаление дубликатов", "Поворот массива", "Скользящее окно", "Два указателя", "Prefix sum", "Kadane's algorithm", "Dutch National Flag", "Merge intervals", "Next permutation", "Trapping rain water", "Product except self", "Container with most water", "Итоги: алгоритмы"]),
    ("Задачи: Структуры данных", "🌳", ["Stack", "Queue", "LinkedList свой", "Doubly LinkedList", "Binary Tree", "BST", "BFS/DFS", "AVL Tree", "HashMap свой", "Graph представление", "BFS графа", "DFS графа", "Dijkstra", "Heap", "Trie", "Union-Find", "Segment Tree", "LRU Cache", "Min Stack", "Итоги: библиотека"]),
    ("Задачи: Алгоритмы", "🧠", ["Рекурсия", "Мемоизация", "Dynamic Programming", "Fibonacci DP", "Knapsack", "LCS", "Edit Distance", "Coin Change", "Жадные алгоритмы", "Backtracking", "N-Queens", "Sudoku", "Divide and Conquer", "Bit manipulation", "Топологическая сортировка", "MST", "Shortest path", "A*", "Sliding window advanced", "Итоги: олимпиада"]),
    ("Финальный проект", "🏆", ["Планирование", "Архитектура", "Maven/Gradle", "Модульность", "Логирование (SLF4J)", "Обработка ошибок", "JUnit тесты", "Mockito", "Spring Boot intro", "REST API", "Базы данных JDBC", "JPA/Hibernate", "Docker", "CI/CD", "Документация", "Code review", "Рефакторинг", "Design patterns", "Публикация", "Итоги: готовый проект"]),
]

YOUTUBE_POOL = [
    ("eIrMbAQSU34", "Java Full Course - freeCodeCamp"),
    ("grEKMHGYyns", "Java Tutorial - Mosh"),
    ("xk4_1vDrzzo", "Java for Beginners"),
    ("A74TOX803B0", "Java OOP"),
    ("GoXwIVyNvX0", "Java Collections"),
    ("hBh_CC5y8-s", "Java Streams"),
    ("BGTx91t8q50", "Java Multithreading"),
    ("Ae-r8hsbPUo", "Java Spring Boot"),
]

CODE_TEMPLATES = {
    0: [('System.out.println("Hello, Java!");', "Hello, Java!")],
    1: [("int x = 10;\nSystem.out.println(x * 2);", "20"), ("String s = \"Hi\";\nSystem.out.println(s.length());", "2")],
    2: [("System.out.println(10 % 3);", "1"), ("System.out.println(Math.max(5, 8));", "8")],
    3: [("for(int i=1; i<=3; i++) System.out.print(i);", "123")],
    4: [("int[] a = {5, 3, 1};\nArrays.sort(a);\nSystem.out.println(a[0]);", "1")],
    5: [("String s = \"Hello\";\nSystem.out.println(s.substring(0,2));", "He")],
    6: [("static int sq(int n) { return n*n; }\nSystem.out.println(sq(4));", "16")],
    7: [("// class Point { int x,y; }\nPoint p = new Point();\np.x = 5;\nSystem.out.println(p.x);", "5")],
    8: [("// interface Shape { double area(); }\n// class Circle implements Shape\nSystem.out.println(new Circle(5).area());", "78.5...")],
    9: [("try { int x = 1/0; } catch(ArithmeticException e) { System.out.println(\"err\"); }", "err")],
    10: [("List<Integer> list = new ArrayList<>(List.of(1,2,3));\nSystem.out.println(list.size());", "3")],
    11: [("// Generic: Box<Integer> b = new Box<>(42);\nSystem.out.println(b.get());", "42")],
    12: [("Path p = Path.of(\"test.txt\");\nFiles.writeString(p, \"Hi\");", "Файл создан")],
    13: [("// Thread t = new Thread(() -> System.out.println(\"OK\"));\nt.start();", "OK")],
    14: [("List.of(1,2,3).stream().filter(x->x>1).forEach(System.out::print);", "23")],
    15: [("System.out.println(LocalDate.now().getYear());", "2026")],
    16: [("new StringBuilder(\"abc\").reverse().toString()", "cba")],
    17: [("Arrays.sort(new int[]{3,1,2});\n// result: [1,2,3]", "[1, 2, 3]")],
    18: [("// Stack: push 1,2,3 -> peek() = 3", "3")],
    19: [("// fib(10) = 55", "55")],
    20: [("System.out.println(\"Project OK\");", "Project OK")],
}

ERROR_TEMPLATES = {
    0: [('System.out.println("Hi")', "Пропущена точка с запятой ;")],
    1: [("String s = null;\nSystem.out.println(s.length());", "NullPointerException")],
    2: [("if (x = 5) {}", "Присваивание вместо сравнения ==")],
    3: [("for(int i=0; i<10; i++);\n    System.out.println(i);", "Лишняя ; после for — тело пустое")],
    4: [("int[] a = new int[3];\nSystem.out.println(a[5]);", "ArrayIndexOutOfBoundsException")],
    5: [("String s = \"hi\";\ns.toUpperCase();\nSystem.out.println(s);", "String неизменяем — результат не сохранён")],
}


def _seed(ch, ls, q):
    return int(hashlib.md5(f"java_{ch}_{ls}_{q}".encode()).hexdigest()[:8], 16)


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
                {"type": "code_output", "text": f"Что выведет код? (Java: {topic})", "code": code_ex[0],
                 "options": [{"text": code_ex[1], "correct": True}, {"text": "Ошибка компиляции", "correct": False},
                    {"text": "NullPointerException", "correct": False}, {"text": "0", "correct": False}],
                 "explanation": f"Результат: {code_ex[1]}"},
                {"type": "find_error", "text": "Найдите ошибку:", "code": err_ex[0],
                 "options": [{"text": err_ex[1], "correct": True}, {"text": "Нет ошибки", "correct": False},
                    {"text": "Неправильный import", "correct": False}, {"text": "Нужен другой тип", "correct": False}],
                 "explanation": err_ex[1]},
                {"type": "multiple_choice", "text": f"Java — строго типизированный язык.",
                 "options": [{"text": "Верно", "correct": True}, {"text": "Неверно", "correct": False},
                    {"text": "Только с Java 10+", "correct": False}, {"text": "Только для примитивов", "correct": False}],
                 "explanation": "Java требует объявления типов (статическая типизация)."},
                {"type": "multiple_choice", "text": f"Какой модификатор доступа по умолчанию в Java?",
                 "options": [{"text": "package-private (без модификатора)", "correct": True},
                    {"text": "public", "correct": False}, {"text": "private", "correct": False}, {"text": "protected", "correct": False}],
                 "explanation": "Без явного модификатора — доступ в пределах пакета."},
                {"type": "multiple_choice", "text": f"Что такое JVM?",
                 "options": [{"text": "Java Virtual Machine — исполняет байткод", "correct": True},
                    {"text": "Java Version Manager", "correct": False}, {"text": "Компилятор Java", "correct": False}, {"text": "IDE для Java", "correct": False}],
                 "explanation": "JVM исполняет скомпилированный байткод (.class файлы)."},
            ]
            while len(quiz) < 10:
                quiz.append({"type": "multiple_choice", "text": f"Вопрос по '{topic}' #{len(quiz)+1}",
                    "options": [{"text": "Правильный ответ", "correct": True}, {"text": "Неверно A", "correct": False},
                        {"text": "Неверно B", "correct": False}, {"text": "Неверно C", "correct": False}],
                    "explanation": f"Изучите тему '{topic}'."})
            lessons.append({
                "title": topic, "theory": f"# {topic}\nГлава: {title}\n\n```java\n{code_ex[0]}\n```\nРезультат: {code_ex[1]}",
                "youtube": {"id": yt[0], "title": yt[1]}, "quiz": quiz[:10],
                "practice": {"title": f"Практика: {topic}", "description": f"Напишите код на Java по теме '{topic}'.",
                    "starter": f"public class Main {{\n    public static void main(String[] args) {{\n        // Тема: {topic}\n    }}\n}}",
                    "expected": code_ex[1], "solution": f"public class Main {{\n    public static void main(String[] args) {{\n        {code_ex[0]}\n    }}\n}}",
                    "hints": [f"Тема: {topic}", "Не забудьте точку с запятой"]}
            })
        chapters.append({"title": title, "icon": icon, "lessons": lessons})
    return chapters
