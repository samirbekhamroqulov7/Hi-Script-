#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""lang_go.py"""
from lang_template import generate_lang_data

CHAPTERS = [
    ("Введение в Go", "🚀", ["Что такое Go", "Установка Go", "GOPATH и modules", "Hello World", "go run/build", "fmt.Println", "Комментарии", "Go Playground", "go mod init", "Структура проекта", "Пакеты", "import", "Exported names", "go fmt", "go vet", "golint", "Go vs C/Java/Python", "Версии Go", "Go toolchain", "Итоги: первый проект"]),
    ("Переменные и типы", "📝", ["var объявление", "Short declaration :=", "int/int64", "float64", "string", "bool", "byte/rune", "Complex numbers", "Constants const", "iota", "Type inference", "Zero values", "Type conversion", "Type aliases", "Defined types", "Pointers basics", "new()", "make()", "Blank identifier _", "Итоги: конвертер"]),
    ("Операторы", "➕", ["Арифметические", "Сравнения", "Логические", "Побитовые", "Присваивания", "Адрес &", "Разыменование *", "Short-circuit", "Приоритет", "Increment/Decrement", "String concatenation", "Composite literals", "Type assertion", "Type switch", "Comparison rules", "Pointer arithmetic (нет)", "Operator overloading (нет)", "Bitwise tricks", "Shift operators", "Итоги: выражения"]),
    ("Управление потоком", "🔀", ["if", "if с инициализацией", "else/else if", "switch", "Switch без условия", "Type switch", "for loop", "for как while", "Infinite loop", "break/continue", "Labels", "goto", "Range over slice", "Range over map", "Range over string", "Range over channel", "defer", "defer stack", "Вложенные циклы", "Итоги: CLI утилита"]),
    ("Массивы и слайсы", "📋", ["Arrays", "Array literals", "Slices", "make() для slices", "len()/cap()", "append()", "Slice expressions [:]", "copy()", "nil slice", "Multi-dimensional", "Slice internals", "Slice tricks", "sort.Slice()", "sort.Search()", "slices package (1.21)", "Generics + slices", "Slice of structs", "Filtering slices", "Slice performance", "Итоги: обработка данных"]),
    ("Строки", "🔤", ["String basics", "Runes и UTF-8", "len() vs RuneCount", "String iteration", "strings package", "strings.Contains/HasPrefix", "strings.Split/Join", "strings.Replace", "strings.Builder", "strconv package", "fmt.Sprintf", "Regex regexp", "Unicode handling", "Byte slices", "String conversion", "Multiline strings", "Raw strings", "String comparison", "String interning", "Итоги: парсер"]),
    ("Функции", "⚙️", ["func определение", "Multiple return values", "Named return values", "Variadic functions", "First-class functions", "Anonymous functions", "Closures", "defer в функциях", "panic/recover", "init() function", "Рекурсия", "Higher-order functions", "Function types", "Method values", "Method expressions", "Generic functions", "Type constraints", "Comparable constraint", "any constraint", "Итоги: утилиты"]),
    ("Структуры и методы", "🏗️", ["struct определение", "Struct literals", "Поля", "Anonymous fields", "Embedded structs", "Methods", "Pointer receivers", "Value receivers", "Constructor functions", "Struct tags", "JSON tags", "Composition", "Promoted methods", "Struct comparison", "Empty struct", "Struct alignment", "Unexported fields", "Functional options", "Builder pattern", "Итоги: модели"]),
    ("Интерфейсы", "📋", ["Interface определение", "Implicit implementation", "Empty interface any", "Type assertions", "Type switch", "Interface composition", "Stringer interface", "error interface", "io.Reader/Writer", "sort.Interface", "Interface values", "nil interface", "Interface segregation", "Duck typing", "Polymorphism", "Interface best practices", "Generics vs interfaces", "Constraints", "Type sets", "Итоги: полиморфизм"]),
    ("Обработка ошибок", "🛡️", ["error interface", "errors.New()", "fmt.Errorf()", "Error wrapping %w", "errors.Is()", "errors.As()", "Custom error types", "Sentinel errors", "Error handling patterns", "Multiple return errors", "panic/recover", "defer + recover", "log.Fatal", "Error groups", "Validation errors", "HTTP errors", "Database errors", "Retry patterns", "Circuit breaker", "Итоги: надёжный код"]),
    ("Горутины и каналы", "⚡", ["Goroutines", "go keyword", "Channels", "Buffered channels", "Channel directions", "select", "Default case", "Timeouts", "Done channel", "Fan-out/Fan-in", "Pipeline pattern", "Worker pool", "Rate limiting", "Context package", "context.WithCancel", "context.WithTimeout", "WaitGroup", "Mutex", "sync.Once", "Итоги: concurrent app"]),
    ("Пакеты и модули", "📚", ["go mod init", "go.mod файл", "go.sum", "go get", "go mod tidy", "Semantic versioning", "Module proxy", "Private modules", "Workspace mode", "Internal packages", "Package naming", "Package documentation", "go doc", "godoc", "Testable examples", "Build tags", "Conditional compilation", "CGo basics", "Plugin system", "Итоги: свой модуль"]),
    ("Тестирование", "🧪", ["testing package", "Test functions", "Table-driven tests", "Subtests", "TestMain", "Benchmarks", "Fuzzing", "Examples", "Coverage", "Mocking", "Interfaces for testing", "httptest", "testify", "gomock", "Integration tests", "TestContainers", "Race detector", "Parallel tests", "Golden files", "Итоги: test suite"]),
    ("Стандартная библиотека", "📚", ["fmt", "os", "io", "bufio", "strings/strconv", "math", "sort", "time", "encoding/json", "net/http", "html/template", "database/sql", "context", "sync", "errors", "log/slog", "regexp", "crypto", "embed", "Итоги: утилиты"]),
    ("Web разработка", "🌐", ["net/http basics", "HTTP handlers", "ServeMux", "Middleware", "JSON API", "Request parsing", "Response writing", "Router (chi/gorilla)", "Templates", "Static files", "CORS", "Authentication", "JWT", "Database (pgx/sqlx)", "ORM (GORM/Ent)", "WebSocket", "gRPC", "OpenAPI", "Graceful shutdown", "Итоги: REST API"]),
    ("Задачи: Строки", "🧵", ["Реверс строки", "Палиндром", "Анаграммы", "Подсчёт символов", "Сжатие строки", "Поиск подстроки", "Разворот слов", "CamelCase конвертер", "Валидация скобок", "Римские числа", "Шифр Цезаря", "Longest common prefix", "Longest palindrome", "Группировка анаграмм", "Декодирование строки", "Минимальное окно", "Regex задачи", "Unicode задачи", "strings.Builder задачи", "Итоги: текстовый процессор"]),
    ("Задачи: Слайсы", "🔢", ["Two Sum", "Сортировка", "Бинарный поиск", "Максимальный подмассив", "Слияние отсортированных", "Удаление дубликатов", "Поворот массива", "Скользящее окно", "Два указателя", "Prefix sum", "Kadane's algorithm", "Flatten nested", "Chunk slice", "Intersection/Union", "Matrix rotation", "Spiral matrix", "Product except self", "Merge intervals", "Generic slice utils", "Итоги: алгоритмы"]),
    ("Задачи: Структуры данных", "🌳", ["Stack", "Queue", "LinkedList", "Binary Tree", "BST", "BFS/DFS", "Hash Table", "Graph", "Heap", "Trie", "LRU Cache", "Min Stack", "Circular Buffer", "Deque", "Disjoint Set", "Segment Tree", "Concurrent map", "Channel-based structures", "Generic containers", "Итоги: библиотека"]),
    ("Задачи: Алгоритмы", "🧠", ["Рекурсия", "Мемоизация", "Dynamic Programming", "Fibonacci", "Knapsack", "LCS", "Coin Change", "Жадные алгоритмы", "Backtracking", "N-Queens", "Divide and Conquer", "Bit manipulation", "Топологическая сортировка", "Dijkstra", "A*", "Goroutine-based algorithms", "Pipeline algorithms", "Parallel sort", "MapReduce", "Итоги: олимпиада"]),
    ("Задачи: Числа и математика", "🔢", ["Факториал", "Степень числа", "НОД и НОК", "Простые числа", "Решето Эратосфена", "Числа Фибоначчи", "Числа Армстронга", "Совершенные числа", "Перевод систем счисления", "Битовые операции", "XOR трюки", "Подсчёт битов", "Степень двойки", "Обратное число", "Корень числа", "Логарифм", "Комбинаторика", "Вероятность", "Матричные операции", "Итоги: математическая библиотека"]),
    ("Финальный проект", "🏆", ["Планирование", "Архитектура", "Project layout", "Configuration", "Logging (slog)", "Error handling", "Database layer", "HTTP server", "Middleware stack", "Authentication", "Testing", "Docker", "CI/CD", "Kubernetes basics", "Monitoring (Prometheus)", "Tracing", "Documentation", "Performance profiling", "Security", "Итоги: production service"]),
]

YOUTUBE_POOL = [
    ("YS4e4q9oBaU", "Go Full Course - freeCodeCamp"),
    ("un6ZyFkqFKo", "Go Tutorial - TechWorld"),
    ("yyUHQIec83I", "Go Crash Course"),
    ("Q0sKAMal4WQ", "Go Concurrency"),
    ("jFfo23yIWac", "Go Web Development"),
    ("8uiZC0l4Ajw", "Go Testing"),
    ("YzLrWHZa-Kc", "Go Generics"),
    ("VkGQFFl66X4", "Go REST API"),
]

CODE_TEMPLATES = {
    0: [('package main\nimport "fmt"\nfunc main() { fmt.Println("Hello, Go!") }', "Hello, Go!")],
    1: [("x := 42\nfmt.Println(x * 2)", "84"), ('name := "Go"\nfmt.Println(len(name))', "2")],
    2: [("fmt.Println(10 % 3)", "1")],
    3: [("for i := 1; i <= 3; i++ { fmt.Print(i, \" \") }", "1 2 3 ")],
    4: [("s := []int{3, 1, 2}\nsort.Ints(s)\nfmt.Println(s[0])", "1")],
    5: [('import "strings"\nfmt.Println(strings.ToUpper("hello"))', "HELLO")],
    6: [("func square(n int) int { return n * n }\nfmt.Println(square(5))", "25")],
    7: [("type Point struct { X, Y int }\np := Point{3, 4}\nfmt.Println(p.X)", "3")],
    8: [("// interface Stringer { String() string }", "Interface")],
    9: [('err := errors.New("oops")\nfmt.Println(err)', "oops")],
    10: [("// go func() { ch <- 42 }()\n// result := <-ch", "42")],
    11: [("// go mod init example.com/myapp", "Module created")],
    12: [("// func TestAdd(t *testing.T) { ... }", "PASS")],
    13: [('fmt.Println(strings.Contains("hello", "ell"))', "true")],
    14: [("// http.HandleFunc(\"/\", handler)\n// http.ListenAndServe(\":8080\", nil)", "Server running")],
    15: [("// Reverse string with runes", "olleh")],
    16: [("// sort.Slice(s, func(i,j int) bool { return s[i] < s[j] })", "Sorted")],
    17: [("// Stack: Push(1,2,3), Pop() -> 3", "3")],
    18: [("// fib(10) = 55", "55")],
    19: [('fmt.Println("Go Project OK")', "Go Project OK")],
    20: [('fmt.Println("Done!")', "Done!")],
}

ERROR_TEMPLATES = {
    0: [("x := 5\n// x not used", "Declared and not used — Go не допускает неиспользуемые переменные")],
    1: [("var x int = \"hello\"", "Cannot use string as int")],
    2: [("// unused import\nimport \"fmt\"", "Imported and not used")],
    3: [("if x > 5 {\n} else\n{", "Открывающая { должна быть на той же строке")],
    4: [("s := []int{1,2,3}\nfmt.Println(s[5])", "Index out of range — panic")],
    5: [("func f() (int, error) { return nil }", "Нужно вернуть два значения: int и error")],
}


def get_data():
    return generate_lang_data("go", "Go", CHAPTERS, YOUTUBE_POOL, CODE_TEMPLATES, ERROR_TEMPLATES)
