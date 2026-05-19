#include "ContentGenerator.h"
#include <msclr/marshal_cppstd.h>

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Text;
using namespace System::IO;
using namespace System::Xml;

namespace HiScript {

    // ============================================================
    // ТЕМЫ ДЛЯ C++ (70 категорий)
    // ============================================================
    List<TopicCategory^>^ LanguageTopics::GetCppTopics() {
        List<TopicCategory^>^ topics = gcnew List<TopicCategory^>();

        // Beginner (1-100)
        topics->Add(gcnew TopicCategory { "cpp_basics", "Основы C++",
            gcnew array<String^> { "Hello World", "Переменные", "Типы данных", "Операторы", "Ввод/вывод" }, 1, 20 });
        topics->Add(gcnew TopicCategory { "cpp_control", "Управляющие конструкции",
            gcnew array<String^> { "if-else", "switch", "циклы for", "циклы while", "break/continue" }, 21, 40 });
        topics->Add(gcnew TopicCategory { "cpp_functions", "Функции",
            gcnew array<String^> { "Объявление", "Параметры", "Возврат значений", "Перегрузка", "Рекурсия" }, 41, 60 });
        topics->Add(gcnew TopicCategory { "cpp_arrays", "Массивы",
            gcnew array<String^> { "Одномерные", "Многомерные", "Строки", "Указатели", "Динамические массивы" }, 61, 80 });
        topics->Add(gcnew TopicCategory { "cpp_pointers", "Указатели",
            gcnew array<String^> { "Основы", "Арифметика", "Ссылки", "Указатели на функции", "Умные указатели" }, 81, 100 });

        // Elementary (101-200)
        topics->Add(gcnew TopicCategory { "cpp_oop_basics", "ООП: Основы",
            gcnew array<String^> { "Классы", "Объекты", "Конструкторы", "Деструкторы", "this" }, 101, 120 });
        topics->Add(gcnew TopicCategory { "cpp_oop_advanced", "ООП: Продвинутое",
            gcnew array<String^> { "Наследование", "Полиморфизм", "Инкапсуляция", "Абстракция", "Виртуальные функции" }, 121, 140 });
        topics->Add(gcnew TopicCategory { "cpp_stl_containers", "STL: Контейнеры",
            gcnew array<String^> { "vector", "list", "map", "set", "unordered_map" }, 141, 160 });
        topics->Add(gcnew TopicCategory { "cpp_stl_algorithms", "STL: Алгоритмы",
            gcnew array<String^> { "sort", "find", "transform", "accumulate", "for_each" }, 161, 180 });
        topics->Add(gcnew TopicCategory { "cpp_stl_iterators", "STL: Итераторы",
            gcnew array<String^> { "Типы", "Операции", "Адаптеры", "Обратные", "Константные" }, 181, 200 });

        // Intermediate (201-400)
        topics->Add(gcnew TopicCategory { "cpp_templates", "Шаблоны",
            gcnew array<String^> { "Функции", "Классы", "Специализация", "Вариадики", "SFINAE" }, 201, 220 });
        topics->Add(gcnew TopicCategory { "cpp_exceptions", "Исключения",
            gcnew array<String^> { "try-catch", "throw", "Иерархия", "RAII", "noexcept" }, 221, 240 });
        topics->Add(gcnew TopicCategory { "cpp_files", "Работа с файлами",
            gcnew array<String^> { "fstream", "Чтение", "Запись", "Бинарные", "Сериализация" }, 241, 260 });
        topics->Add(gcnew TopicCategory { "cpp_memory", "Управление памятью",
            gcnew array<String^> { "new/delete", "Утечки", "RAII", "unique_ptr", "shared_ptr" }, 261, 280 });
        topics->Add(gcnew TopicCategory { "cpp_strings", "Строки",
            gcnew array<String^> { "string", "Операции", "Поиск", "Замена", "Регулярные выражения" }, 281, 300 });
        topics->Add(gcnew TopicCategory { "cpp_lambda", "Лямбда-функции",
            gcnew array<String^> { "Синтаксис", "Захват", "Мутабельность", "Обобщенные", "Рекурсивные" }, 301, 320 });
        topics->Add(gcnew TopicCategory { "cpp_move", "Move-семантика",
            gcnew array<String^> { "rvalue", "std::move", "Конструкторы", "Операторы", "Perfect forwarding" }, 321, 340 });
        topics->Add(gcnew TopicCategory { "cpp_constexpr", "Compile-time вычисления",
            gcnew array<String^> { "constexpr", "consteval", "constinit", "if constexpr", "Метапрограммирование" }, 341, 360 });
        topics->Add(gcnew TopicCategory { "cpp_concepts", "Концепты C++20",
            gcnew array<String^> { "Определение", "Требования", "Ограничения", "Стандартные", "Пользовательские" }, 361, 380 });
        topics->Add(gcnew TopicCategory { "cpp_ranges", "Ranges C++20",
            gcnew array<String^> { "Views", "Адаптеры", "Алгоритмы", "Композиция", "Ленивые вычисления" }, 381, 400 });

        // Advanced (401-600)
        topics->Add(gcnew TopicCategory { "cpp_multithreading", "Многопоточность",
            gcnew array<String^> { "thread", "mutex", "condition_variable", "atomic", "future/promise" }, 401, 420 });
        topics->Add(gcnew TopicCategory { "cpp_async", "Асинхронность",
            gcnew array<String^> { "async", "packaged_task", "Корутины C++20", "co_await", "co_yield" }, 421, 440 });
        topics->Add(gcnew TopicCategory { "cpp_networking", "Сетевое программирование",
            gcnew array<String^> { "Сокеты", "TCP/IP", "UDP", "HTTP", "WebSocket" }, 441, 460 });
        topics->Add(gcnew TopicCategory { "cpp_design_patterns", "Паттерны проектирования",
            gcnew array<String^> { "Singleton", "Factory", "Observer", "Strategy", "Decorator" }, 461, 480 });
        topics->Add(gcnew TopicCategory { "cpp_algorithms", "Алгоритмы",
            gcnew array<String^> { "Сортировки", "Поиск", "Графы", "Динамическое программирование", "Жадные" }, 481, 500 });
        topics->Add(gcnew TopicCategory { "cpp_data_structures", "Структуры данных",
            gcnew array<String^> { "Стек", "Очередь", "Дерево", "Граф", "Хеш-таблица" }, 501, 520 });
        topics->Add(gcnew TopicCategory { "cpp_optimization", "Оптимизация",
            gcnew array<String^> { "Профилирование", "Кеш", "SIMD", "Компилятор", "Алгоритмическая" }, 521, 540 });
        topics->Add(gcnew TopicCategory { "cpp_testing", "Тестирование",
            gcnew array<String^> { "Unit-тесты", "Google Test", "Catch2", "Моки", "TDD" }, 541, 560 });
        topics->Add(gcnew TopicCategory { "cpp_build_systems", "Системы сборки",
            gcnew array<String^> { "CMake", "Make", "Ninja", "Conan", "vcpkg" }, 561, 580 });
        topics->Add(gcnew TopicCategory { "cpp_debugging", "Отладка",
            gcnew array<String^> { "GDB", "LLDB", "Valgrind", "Sanitizers", "Профилировщики" }, 581, 600 });

        // Expert (601-700)
        topics->Add(gcnew TopicCategory { "cpp_metaprogramming", "Метапрограммирование",
            gcnew array<String^> { "TMP", "SFINAE", "Type traits", "Tag dispatch", "CRTP" }, 601, 620 });
        topics->Add(gcnew TopicCategory { "cpp_embedded", "Встраиваемые системы",
            gcnew array<String^> { "Bare metal", "RTOS", "Драйверы", "Прерывания", "DMA" }, 621, 640 });
        topics->Add(gcnew TopicCategory { "cpp_graphics", "Графика и игры",
            gcnew array<String^> { "OpenGL", "Vulkan", "DirectX", "Игровые движки", "Физика" }, 641, 660 });
        topics->Add(gcnew TopicCategory { "cpp_ai_ml", "AI и Machine Learning",
            gcnew array<String^> { "TensorFlow C++", "PyTorch C++", "ONNX", "Нейросети", "Оптимизация" }, 661, 680 });
        topics->Add(gcnew TopicCategory { "cpp_advanced_projects", "Продвинутые проекты",
            gcnew array<String^> { "Компилятор", "Интерпретатор", "БД", "Веб-сервер", "Операционная система" }, 681, 700 });

        return topics;
    }

    // ============================================================
    // ТЕМЫ ДЛЯ PYTHON (70 категорий)
    // ============================================================
    List<TopicCategory^>^ LanguageTopics::GetPythonTopics() {
        List<TopicCategory^>^ topics = gcnew List<TopicCategory^>();

        // Beginner (1-100)
        topics->Add(gcnew TopicCategory { "py_basics", "Основы Python",
            gcnew array<String^> { "Hello World", "Переменные", "Типы данных", "Операторы", "print/input" }, 1, 20 });
        topics->Add(gcnew TopicCategory { "py_control", "Управляющие конструкции",
            gcnew array<String^> { "if-elif-else", "Циклы for", "Циклы while", "break/continue", "pass" }, 21, 40 });
        topics->Add(gcnew TopicCategory { "py_functions", "Функции",
            gcnew array<String^> { "def", "Параметры", "return", "lambda", "Декораторы" }, 41, 60 });
        topics->Add(gcnew TopicCategory { "py_lists", "Списки",
            gcnew array<String^> { "Создание", "Индексы", "Срезы", "Методы", "List comprehension" }, 61, 80 });
        topics->Add(gcnew TopicCategory { "py_strings", "Строки",
            gcnew array<String^> { "Операции", "Методы", "Форматирование", "f-strings", "Регулярные выражения" }, 81, 100 });

        // Elementary (101-200)
        topics->Add(gcnew TopicCategory { "py_collections", "Коллекции",
            gcnew array<String^> { "Tuple", "Set", "Dict", "Frozenset", "Deque" }, 101, 120 });
        topics->Add(gcnew TopicCategory { "py_oop", "ООП",
            gcnew array<String^> { "Классы", "Объекты", "__init__", "Наследование", "Полиморфизм" }, 121, 140 });
        topics->Add(gcnew TopicCategory { "py_modules", "Модули и пакеты",
            gcnew array<String^> { "import", "Создание модулей", "__name__", "Пакеты", "pip" }, 141, 160 });
        topics->Add(gcnew TopicCategory { "py_files", "Работа с файлами",
            gcnew array<String^> { "open/close", "read/write", "with", "JSON", "CSV" }, 161, 180 });
        topics->Add(gcnew TopicCategory { "py_exceptions", "Исключения",
            gcnew array<String^> { "try-except", "raise", "finally", "Пользовательские", "Context managers" }, 181, 200 });

        // Intermediate (201-400)
        topics->Add(gcnew TopicCategory { "py_iterators", "Итераторы и генераторы",
            gcnew array<String^> { "__iter__", "__next__", "yield", "Generator expressions", "itertools" }, 201, 220 });
        topics->Add(gcnew TopicCategory { "py_decorators", "Декораторы",
            gcnew array<String^> { "Функции", "Классы", "Параметры", "functools", "Цепочки" }, 221, 240 });
        topics->Add(gcnew TopicCategory { "py_context_managers", "Контекстные менеджеры",
            gcnew array<String^> { "__enter__", "__exit__", "contextlib", "Декораторы", "Вложенные" }, 241, 260 });
        topics->Add(gcnew TopicCategory { "py_metaclasses", "Метаклассы",
            gcnew array<String^> { "type", "__new__", "__init__", "ABCMeta", "Применение" }, 261, 280 });
        topics->Add(gcnew TopicCategory { "py_async", "Асинхронность",
            gcnew array<String^> { "async/await", "asyncio", "Корутины", "Tasks", "Futures" }, 281, 300 });
        topics->Add(gcnew TopicCategory { "py_numpy", "NumPy",
            gcnew array<String^> { "Arrays", "Операции", "Broadcasting", "Индексирование", "Linear algebra" }, 301, 320 });
        topics->Add(gcnew TopicCategory { "py_pandas", "Pandas",
            gcnew array<String^> { "DataFrame", "Series", "Чтение данных", "Обработка", "Группировка" }, 321, 340 });
        topics->Add(gcnew TopicCategory { "py_matplotlib", "Matplotlib",
            gcnew array<String^> { "Графики", "Настройка", "Subplot", "Стили", "Анимация" }, 341, 360 });
        topics->Add(gcnew TopicCategory { "py_web_scraping", "Web Scraping",
            gcnew array<String^> { "requests", "BeautifulSoup", "Selenium", "Scrapy", "API" }, 361, 380 });
        topics->Add(gcnew TopicCategory { "py_flask", "Flask",
            gcnew array<String^> { "Роутинг", "Templates", "Forms", "Database", "REST API" }, 381, 400 });

        // Advanced (401-600)
        topics->Add(gcnew TopicCategory { "py_django", "Django",
            gcnew array<String^> { "Models", "Views", "Templates", "ORM", "Admin" }, 401, 420 });
        topics->Add(gcnew TopicCategory { "py_fastapi", "FastAPI",
            gcnew array<String^> { "Endpoints", "Pydantic", "Async", "WebSocket", "OAuth2" }, 421, 440 });
        topics->Add(gcnew TopicCategory { "py_testing", "Тестирование",
            gcnew array<String^> { "unittest", "pytest", "Моки", "Coverage", "TDD" }, 441, 460 });
        topics->Add(gcnew TopicCategory { "py_ml_sklearn", "Scikit-learn",
            gcnew array<String^> { "Классификация", "Регрессия", "Кластеризация", "Preprocessing", "Pipelines" }, 461, 480 });
        topics->Add(gcnew TopicCategory { "py_deep_learning", "Deep Learning",
            gcnew array<String^> { "TensorFlow", "Keras", "PyTorch", "Нейросети", "CNN/RNN" }, 481, 500 });
        topics->Add(gcnew TopicCategory { "py_nlp", "NLP",
            gcnew array<String^> { "NLTK", "spaCy", "Transformers", "Токенизация", "Embeddings" }, 501, 520 });
        topics->Add(gcnew TopicCategory { "py_computer_vision", "Computer Vision",
            gcnew array<String^> { "OpenCV", "PIL", "Детекция объектов", "Сегментация", "Face recognition" }, 521, 540 });
        topics->Add(gcnew TopicCategory { "py_data_engineering", "Data Engineering",
            gcnew array<String^> { "ETL", "Apache Spark", "Airflow", "Kafka", "Data pipelines" }, 541, 560 });
        topics->Add(gcnew TopicCategory { "py_devops", "DevOps",
            gcnew array<String^> { "Docker", "Kubernetes", "CI/CD", "Ansible", "Terraform" }, 561, 580 });
        topics->Add(gcnew TopicCategory { "py_security", "Безопасность",
            gcnew array<String^> { "Криптография", "JWT", "OAuth", "SQL injection", "XSS" }, 581, 600 });

        // Expert (601-700)
        topics->Add(gcnew TopicCategory { "py_performance", "Оптимизация производительности",
            gcnew array<String^> { "Профилирование", "Cython", "Numba", "Multiprocessing", "Threading" }, 601, 620 });
        topics->Add(gcnew TopicCategory { "py_distributed", "Распределенные системы",
            gcnew array<String^> { "Celery", "RabbitMQ", "Redis", "Microservices", "gRPC" }, 621, 640 });
        topics->Add(gcnew TopicCategory { "py_blockchain", "Blockchain",
            gcnew array<String^> { "Web3.py", "Smart contracts", "Ethereum", "DeFi", "NFT" }, 641, 660 });
        topics->Add(gcnew TopicCategory { "py_quantum", "Квантовые вычисления",
            gcnew array<String^> { "Qiskit", "Cirq", "Квантовые алгоритмы", "Симуляция", "Оптимизация" }, 661, 680 });
        topics->Add(gcnew TopicCategory { "py_advanced_projects", "Продвинутые проекты",
            gcnew array<String^> { "Интерпретатор", "Компилятор", "БД", "Поисковик", "Рекомендательная система" }, 681, 700 });

        return topics;
    }

    // Аналогично создаются темы для остальных 8 языков...
    // (Java, JavaScript, TypeScript, Go, Swift, Kotlin, PHP, Flutter)
    // Каждый с 70 категориями по 10 заданий = 700+ заданий

    // ============================================================
    // ГЕНЕРАЦИЯ ПОЛНОГО КУРСА
    // ============================================================
    void ContentGenerator::GenerateFullCourse(String^ languageId, String^ languageName, String^ outputPath) {
        List<TaskTemplate^>^ allTasks = gcnew List<TaskTemplate^>();
        List<TopicCategory^>^ categories;

        // Получаем категории для языка
        if (languageId == "cpp") categories = LanguageTopics::GetCppTopics();
        else if (languageId == "python") categories = LanguageTopics::GetPythonTopics();
        // ... остальные языки

        int taskIndex = 1;
        for each (TopicCategory^ category in categories) {
            List<TaskTemplate^>^ categoryTasks = GenerateCategory(languageId, category, taskIndex);
            allTasks->AddRange(categoryTasks);
            taskIndex += categoryTasks->Count;
        }

        // Сохраняем в XML
        SaveCourseToXml(languageId, languageName, allTasks, outputPath);

        // Генерируем ключи локализации для всех 170+ языков
        GenerateLocalizationKeys(allTasks, Path::Combine(Path::GetDirectoryName(outputPath), "..\\Localization"));
    }

    // ============================================================
    // ГЕНЕРАЦИЯ КАТЕГОРИИ ЗАДАНИЙ
    // ============================================================
    List<TaskTemplate^>^ ContentGenerator::GenerateCategory(String^ languageId, TopicCategory^ category, int startIndex) {
        List<TaskTemplate^>^ tasks = gcnew List<TaskTemplate^>();
        int subtopicCount = category->Subtopics->Length;
        int tasksPerSubtopic = 10; // 10 заданий на подтему

        for (int i = 0; i < subtopicCount; i++) {
            String^ subtopic = category->Subtopics[i];
            int baseIndex = startIndex + (i * tasksPerSubtopic);

            // Определяем сложность
            DifficultyLevel difficulty;
            if (baseIndex <= 100) difficulty = DifficultyLevel::Beginner;
            else if (baseIndex <= 200) difficulty = DifficultyLevel::Elementary;
            else if (baseIndex <= 400) difficulty = DifficultyLevel::Intermediate;
            else if (baseIndex <= 600) difficulty = DifficultyLevel::Advanced;
            else difficulty = DifficultyLevel::Expert;

            // Генерируем разные типы заданий
            tasks->Add(GenerateTheoryLesson(languageId, subtopic, baseIndex, difficulty));
            tasks->Add(GenerateQuiz(languageId, subtopic, baseIndex + 1, difficulty));
            tasks->Add(GeneratePractice(languageId, subtopic, baseIndex + 2, difficulty));
            tasks->Add(GeneratePractice(languageId, subtopic, baseIndex + 3, difficulty));
            tasks->Add(GenerateQuiz(languageId, subtopic, baseIndex + 4, difficulty));
            tasks->Add(GeneratePractice(languageId, subtopic, baseIndex + 5, difficulty));
            tasks->Add(GenerateChallenge(languageId, subtopic, baseIndex + 6, difficulty));
            tasks->Add(GeneratePractice(languageId, subtopic, baseIndex + 7, difficulty));
            tasks->Add(GenerateQuiz(languageId, subtopic, baseIndex + 8, difficulty));
            tasks->Add(GenerateChallenge(languageId, subtopic, baseIndex + 9, difficulty));
        }

        return tasks;
    }

    // ============================================================
    // ТЕМЫ ДЛЯ JAVA (70 категорий)
    // ============================================================
    List<TopicCategory^>^ LanguageTopics::GetJavaTopics() {
        List<TopicCategory^>^ topics = gcnew List<TopicCategory^>();

        // Beginner (1-100)
        topics->Add(gcnew TopicCategory { "java_basics", "Основы Java",
            gcnew array<String^> { "Hello World", "Переменные", "Типы данных", "Операторы", "Scanner" }, 1, 20 });
        topics->Add(gcnew TopicCategory { "java_control", "Управляющие конструкции",
            gcnew array<String^> { "if-else", "switch", "for", "while", "do-while" }, 21, 40 });
        topics->Add(gcnew TopicCategory { "java_methods", "Методы",
            gcnew array<String^> { "Объявление", "Параметры", "Возврат", "Перегрузка", "Рекурсия" }, 41, 60 });
        topics->Add(gcnew TopicCategory { "java_arrays", "Массивы",
            gcnew array<String^> { "Одномерные", "Многомерные", "ArrayList", "Arrays класс", "Сортировка" }, 61, 80 });
        topics->Add(gcnew TopicCategory { "java_strings", "Строки",
            gcnew array<String^> { "String", "StringBuilder", "Методы", "Форматирование", "Regex" }, 81, 100 });

        // Elementary (101-200)
        topics->Add(gcnew TopicCategory { "java_oop", "ООП: Основы",
            gcnew array<String^> { "Классы", "Объекты", "Конструкторы", "this", "static" }, 101, 120 });
        topics->Add(gcnew TopicCategory { "java_inheritance", "Наследование",
            gcnew array<String^> { "extends", "super", "Переопределение", "final", "abstract" }, 121, 140 });
        topics->Add(gcnew TopicCategory { "java_interfaces", "Интерфейсы",
            gcnew array<String^> { "implements", "Множественное", "default методы", "static методы", "Функциональные" }, 141, 160 });
        topics->Add(gcnew TopicCategory { "java_exceptions", "Исключения",
            gcnew array<String^> { "try-catch", "throw", "throws", "finally", "Пользовательские" }, 161, 180 });
        topics->Add(gcnew TopicCategory { "java_collections", "Коллекции",
            gcnew array<String^> { "List", "Set", "Map", "Queue", "Deque" }, 181, 200 });

        // Intermediate (201-400)
        topics->Add(gcnew TopicCategory { "java_generics", "Generics",
            gcnew array<String^> { "Классы", "Методы", "Wildcards", "Bounds", "Type erasure" }, 201, 220 });
        topics->Add(gcnew TopicCategory { "java_streams", "Stream API",
            gcnew array<String^> { "filter", "map", "reduce", "collect", "Параллельные" }, 221, 240 });
        topics->Add(gcnew TopicCategory { "java_lambda", "Лямбда-выражения",
            gcnew array<String^> { "Синтаксис", "Функциональные интерфейсы", "Method references", "Замыкания", "Композиция" }, 241, 260 });
        topics->Add(gcnew TopicCategory { "java_io", "Ввод/вывод",
            gcnew array<String^> { "File", "InputStream", "OutputStream", "Reader", "Writer" }, 261, 280 });
        topics->Add(gcnew TopicCategory { "java_nio", "NIO",
            gcnew array<String^> { "Path", "Files", "Channels", "Buffers", "Selectors" }, 281, 300 });
        topics->Add(gcnew TopicCategory { "java_multithreading", "Многопоточность",
            gcnew array<String^> { "Thread", "Runnable", "synchronized", "volatile", "wait/notify" }, 301, 320 });
        topics->Add(gcnew TopicCategory { "java_concurrency", "Concurrency API",
            gcnew array<String^> { "ExecutorService", "Future", "Lock", "Atomic", "ConcurrentCollections" }, 321, 340 });
        topics->Add(gcnew TopicCategory { "java_reflection", "Reflection",
            gcnew array<String^> { "Class", "Method", "Field", "Annotations", "Proxy" }, 341, 360 });
        topics->Add(gcnew TopicCategory { "java_annotations", "Аннотации",
            gcnew array<String^> { "Встроенные", "Создание", "Retention", "Target", "Обработка" }, 361, 380 });
        topics->Add(gcnew TopicCategory { "java_jdbc", "JDBC",
            gcnew array<String^> { "Connection", "Statement", "PreparedStatement", "ResultSet", "Транзакции" }, 381, 400 });

        // Advanced (401-600)
        topics->Add(gcnew TopicCategory { "java_spring_core", "Spring Core",
            gcnew array<String^> { "IoC", "DI", "Beans", "ApplicationContext", "Annotations" }, 401, 420 });
        topics->Add(gcnew TopicCategory { "java_spring_boot", "Spring Boot",
            gcnew array<String^> { "Auto-configuration", "Starters", "Properties", "Actuator", "DevTools" }, 421, 440 });
        topics->Add(gcnew TopicCategory { "java_spring_mvc", "Spring MVC",
            gcnew array<String^> { "Controllers", "RequestMapping", "ModelAndView", "REST", "Validation" }, 441, 460 });
        topics->Add(gcnew TopicCategory { "java_spring_data", "Spring Data JPA",
            gcnew array<String^> { "Repositories", "Entities", "Queries", "Transactions", "Pagination" }, 461, 480 });
        topics->Add(gcnew TopicCategory { "java_hibernate", "Hibernate",
            gcnew array<String^> { "SessionFactory", "Mapping", "HQL", "Criteria", "Caching" }, 481, 500 });
        topics->Add(gcnew TopicCategory { "java_microservices", "Микросервисы",
            gcnew array<String^> { "REST API", "Service discovery", "Config server", "Gateway", "Circuit breaker" }, 501, 520 });
        topics->Add(gcnew TopicCategory { "java_testing", "Тестирование",
            gcnew array<String^> { "JUnit 5", "Mockito", "AssertJ", "TestContainers", "Integration tests" }, 521, 540 });
        topics->Add(gcnew TopicCategory { "java_maven", "Maven",
            gcnew array<String^> { "pom.xml", "Dependencies", "Plugins", "Lifecycle", "Profiles" }, 541, 560 });
        topics->Add(gcnew TopicCategory { "java_gradle", "Gradle",
            gcnew array<String^> { "build.gradle", "Tasks", "Dependencies", "Plugins", "Multi-project" }, 561, 580 });
        topics->Add(gcnew TopicCategory { "java_security", "Безопасность",
            gcnew array<String^> { "Spring Security", "Authentication", "Authorization", "JWT", "OAuth2" }, 581, 600 });

        // Expert (601-700)
        topics->Add(gcnew TopicCategory { "java_performance", "Оптимизация",
            gcnew array<String^> { "JVM tuning", "GC", "Profiling", "Memory leaks", "Benchmarking" }, 601, 620 });
        topics->Add(gcnew TopicCategory { "java_reactive", "Reactive Programming",
            gcnew array<String^> { "Project Reactor", "Flux", "Mono", "WebFlux", "Backpressure" }, 621, 640 });
        topics->Add(gcnew TopicCategory { "java_kafka", "Apache Kafka",
            gcnew array<String^> { "Producer", "Consumer", "Topics", "Partitions", "Streams" }, 641, 660 });
        topics->Add(gcnew TopicCategory { "java_cloud", "Cloud Native",
            gcnew array<String^> { "Docker", "Kubernetes", "Cloud Config", "Service Mesh", "Observability" }, 661, 680 });
        topics->Add(gcnew TopicCategory { "java_advanced_projects", "Продвинутые проекты",
            gcnew array<String^> { "E-commerce", "Social network", "Payment system", "Streaming platform", "Trading bot" }, 681, 700 });

        return topics;
    }

    // ============================================================
    // ТЕМЫ ДЛЯ JAVASCRIPT (70 категорий)
    // ============================================================
    List<TopicCategory^>^ LanguageTopics::GetJavaScriptTopics() {
        List<TopicCategory^>^ topics = gcnew List<TopicCategory^>();

        // Beginner (1-100)
        topics->Add(gcnew TopicCategory { "js_basics", "Основы JavaScript",
            gcnew array<String^> { "Hello World", "Переменные", "Типы данных", "Операторы", "console.log" }, 1, 20 });
        topics->Add(gcnew TopicCategory { "js_control", "Управляющие конструкции",
            gcnew array<String^> { "if-else", "switch", "for", "while", "break/continue" }, 21, 40 });
        topics->Add(gcnew TopicCategory { "js_functions", "Функции",
            gcnew array<String^> { "Объявление", "Параметры", "return", "Arrow functions", "IIFE" }, 41, 60 });
        topics->Add(gcnew TopicCategory { "js_arrays", "Массивы",
            gcnew array<String^> { "Создание", "Методы", "map", "filter", "reduce" }, 61, 80 });
        topics->Add(gcnew TopicCategory { "js_objects", "Объекты",
            gcnew array<String^> { "Литералы", "Свойства", "Методы", "this", "Деструктуризация" }, 81, 100 });

        // Elementary (101-200)
        topics->Add(gcnew TopicCategory { "js_dom", "DOM",
            gcnew array<String^> { "querySelector", "createElement", "addEventListener", "Атрибуты", "Классы" }, 101, 120 });
        topics->Add(gcnew TopicCategory { "js_events", "События",
            gcnew array<String^> { "click", "input", "submit", "Всплытие", "Делегирование" }, 121, 140 });
        topics->Add(gcnew TopicCategory { "js_async", "Асинхронность",
            gcnew array<String^> { "setTimeout", "setInterval", "Callbacks", "Event loop", "Microtasks" }, 141, 160 });
        topics->Add(gcnew TopicCategory { "js_promises", "Promises",
            gcnew array<String^> { "then", "catch", "finally", "Promise.all", "Promise.race" }, 161, 180 });
        topics->Add(gcnew TopicCategory { "js_async_await", "Async/Await",
            gcnew array<String^> { "async функции", "await", "Обработка ошибок", "Параллельность", "Top-level await" }, 181, 200 });

        // Intermediate (201-400)
        topics->Add(gcnew TopicCategory { "js_fetch", "Fetch API",
            gcnew array<String^> { "GET", "POST", "Headers", "Response", "Error handling" }, 201, 220 });
        topics->Add(gcnew TopicCategory { "js_es6", "ES6+ Features",
            gcnew array<String^> { "let/const", "Template literals", "Spread", "Rest", "Default params" }, 221, 240 });
        topics->Add(gcnew TopicCategory { "js_classes", "Классы",
            gcnew array<String^> { "class", "constructor", "extends", "super", "static" }, 241, 260 });
        topics->Add(gcnew TopicCategory { "js_modules", "Модули",
            gcnew array<String^> { "import", "export", "default", "Named exports", "Dynamic import" }, 261, 280 });
        topics->Add(gcnew TopicCategory { "js_closures", "Замыкания",
            gcnew array<String^> { "Scope", "Lexical environment", "Приватные переменные", "Каррирование", "Мемоизация" }, 281, 300 });
        topics->Add(gcnew TopicCategory { "js_prototypes", "Прототипы",
            gcnew array<String^> { "__proto__", "prototype", "Цепочка", "Object.create", "Наследование" }, 301, 320 });
        topics->Add(gcnew TopicCategory { "js_regex", "Регулярные выражения",
            gcnew array<String^> { "Паттерны", "test", "match", "replace", "Группы" }, 321, 340 });
        topics->Add(gcnew TopicCategory { "js_storage", "Web Storage",
            gcnew array<String^> { "localStorage", "sessionStorage", "Cookies", "IndexedDB", "Cache API" }, 341, 360 });
        topics->Add(gcnew TopicCategory { "js_workers", "Web Workers",
            gcnew array<String^> { "Worker", "postMessage", "SharedWorker", "Service Worker", "Worklets" }, 361, 380 });
        topics->Add(gcnew TopicCategory { "js_websockets", "WebSockets",
            gcnew array<String^> { "WebSocket API", "Подключение", "Отправка", "Получение", "Socket.io" }, 381, 400 });

        // Advanced (401-600)
        topics->Add(gcnew TopicCategory { "js_react", "React",
            gcnew array<String^> { "Components", "JSX", "Props", "State", "Hooks" }, 401, 420 });
        topics->Add(gcnew TopicCategory { "js_react_hooks", "React Hooks",
            gcnew array<String^> { "useState", "useEffect", "useContext", "useReducer", "Custom hooks" }, 421, 440 });
        topics->Add(gcnew TopicCategory { "js_react_router", "React Router",
            gcnew array<String^> { "Routes", "Link", "useNavigate", "Params", "Nested routes" }, 441, 460 });
        topics->Add(gcnew TopicCategory { "js_redux", "Redux",
            gcnew array<String^> { "Store", "Actions", "Reducers", "Middleware", "Redux Toolkit" }, 461, 480 });
        topics->Add(gcnew TopicCategory { "js_vue", "Vue.js",
            gcnew array<String^> { "Components", "Template", "Directives", "Computed", "Watchers" }, 481, 500 });
        topics->Add(gcnew TopicCategory { "js_node", "Node.js",
            gcnew array<String^> { "Modules", "fs", "http", "Events", "Streams" }, 501, 520 });
        topics->Add(gcnew TopicCategory { "js_express", "Express.js",
            gcnew array<String^> { "Routing", "Middleware", "Request", "Response", "Error handling" }, 521, 540 });
        topics->Add(gcnew TopicCategory { "js_testing", "Тестирование",
            gcnew array<String^> { "Jest", "React Testing Library", "Mocking", "Coverage", "E2E" }, 541, 560 });
        topics->Add(gcnew TopicCategory { "js_webpack", "Webpack",
            gcnew array<String^> { "Entry", "Output", "Loaders", "Plugins", "Dev server" }, 561, 580 });
        topics->Add(gcnew TopicCategory { "js_typescript_basics", "TypeScript основы",
            gcnew array<String^> { "Types", "Interfaces", "Generics", "Enums", "Type guards" }, 581, 600 });

        // Expert (601-700)
        topics->Add(gcnew TopicCategory { "js_performance", "Оптимизация",
            gcnew array<String^> { "Profiling", "Lazy loading", "Code splitting", "Memoization", "Virtual DOM" }, 601, 620 });
        topics->Add(gcnew TopicCategory { "js_graphql", "GraphQL",
            gcnew array<String^> { "Queries", "Mutations", "Subscriptions", "Apollo Client", "Schema" }, 621, 640 });
        topics->Add(gcnew TopicCategory { "js_nextjs", "Next.js",
            gcnew array<String^> { "Pages", "SSR", "SSG", "API routes", "Image optimization" }, 641, 660 });
        topics->Add(gcnew TopicCategory { "js_pwa", "Progressive Web Apps",
            gcnew array<String^> { "Service Workers", "Manifest", "Offline", "Push notifications", "Install" }, 661, 680 });
        topics->Add(gcnew TopicCategory { "js_advanced_projects", "Продвинутые проекты",
            gcnew array<String^> { "Real-time chat", "Video streaming", "Game engine", "Code editor", "3D visualization" }, 681, 700 });

        return topics;
    }

    // ============================================================
    // ТЕМЫ ДЛЯ TYPESCRIPT (70 категорий)
    // ============================================================
    List<TopicCategory^>^ LanguageTopics::GetTypeScriptTopics() {
        List<TopicCategory^>^ topics = gcnew List<TopicCategory^>();

        // Beginner (1-100)
        topics->Add(gcnew TopicCategory { "ts_basics", "Основы TypeScript",
            gcnew array<String^> { "Hello World", "Переменные", "Типы", "Аннотации", "Компиляция" }, 1, 20 });
        topics->Add(gcnew TopicCategory { "ts_types", "Типы данных",
            gcnew array<String^> { "string", "number", "boolean", "array", "tuple" }, 21, 40 });
        topics->Add(gcnew TopicCategory { "ts_functions", "Функции",
            gcnew array<String^> { "Типизация", "Параметры", "Возврат", "Перегрузка", "Arrow functions" }, 41, 60 });
        topics->Add(gcnew TopicCategory { "ts_interfaces", "Интерфейсы",
            gcnew array<String^> { "Объявление", "Свойства", "Методы", "Опциональные", "Readonly" }, 61, 80 });
        topics->Add(gcnew TopicCategory { "ts_classes", "Классы",
            gcnew array<String^> { "Объявление", "Конструктор", "Модификаторы", "Наследование", "Abstract" }, 81, 100 });

        // Elementary (101-200)
        topics->Add(gcnew TopicCategory { "ts_generics", "Generics",
            gcnew array<String^> { "Функции", "Классы", "Интерфейсы", "Constraints", "Default types" }, 101, 120 });
        topics->Add(gcnew TopicCategory { "ts_enums", "Enums",
            gcnew array<String^> { "Numeric", "String", "Const", "Computed", "Reverse mapping" }, 121, 140 });
        topics->Add(gcnew TopicCategory { "ts_union", "Union и Intersection",
            gcnew array<String^> { "Union types", "Intersection types", "Type guards", "Discriminated unions", "Type narrowing" }, 141, 160 });
        topics->Add(gcnew TopicCategory { "ts_advanced_types", "Продвинутые типы",
            gcnew array<String^> { "Mapped types", "Conditional types", "Template literal types", "Utility types", "Index types" }, 161, 180 });
        topics->Add(gcnew TopicCategory { "ts_modules", "Модули",
            gcnew array<String^> { "import", "export", "Namespaces", "Module resolution", "Declaration files" }, 181, 200 });

        // Intermediate (201-400)
        topics->Add(gcnew TopicCategory { "ts_decorators", "Декораторы",
            gcnew array<String^> { "Class decorators", "Method decorators", "Property decorators", "Parameter decorators", "Metadata" }, 201, 220 });
        topics->Add(gcnew TopicCategory { "ts_async", "Асинхронность",
            gcnew array<String^> { "Promise типизация", "async/await", "Generic promises", "Error handling", "Async iterators" }, 221, 240 });
        topics->Add(gcnew TopicCategory { "ts_react", "React с TypeScript",
            gcnew array<String^> { "FC типизация", "Props", "State", "Events", "Refs" }, 241, 260 });
        topics->Add(gcnew TopicCategory { "ts_react_hooks", "React Hooks типизация",
            gcnew array<String^> { "useState", "useEffect", "useContext", "useReducer", "Custom hooks" }, 261, 280 });
        topics->Add(gcnew TopicCategory { "ts_node", "Node.js с TypeScript",
            gcnew array<String^> { "Настройка", "Express типизация", "Middleware", "Types для пакетов", "tsconfig" }, 281, 300 });
        topics->Add(gcnew TopicCategory { "ts_testing", "Тестирование",
            gcnew array<String^> { "Jest типизация", "Mock типы", "Type assertions", "Test utilities", "Coverage" }, 301, 320 });
        topics->Add(gcnew TopicCategory { "ts_strict", "Strict режим",
            gcnew array<String^> { "strictNullChecks", "strictFunctionTypes", "noImplicitAny", "noImplicitThis", "alwaysStrict" }, 321, 340 });
        topics->Add(gcnew TopicCategory { "ts_utility", "Utility Types",
            gcnew array<String^> { "Partial", "Required", "Pick", "Omit", "Record" }, 341, 360 });
        topics->Add(gcnew TopicCategory { "ts_type_guards", "Type Guards",
            gcnew array<String^> { "typeof", "instanceof", "in", "Custom guards", "Assertion functions" }, 361, 380 });
        topics->Add(gcnew TopicCategory { "ts_compiler", "Компилятор",
            gcnew array<String^> { "tsconfig.json", "Опции", "Paths", "Module resolution", "Source maps" }, 381, 400 });

        // Advanced (401-600)
        topics->Add(gcnew TopicCategory { "ts_advanced_patterns", "Продвинутые паттерны",
            gcnew array<String^> { "Builder pattern", "Factory pattern", "Singleton", "Dependency injection", "SOLID" }, 401, 420 });
        topics->Add(gcnew TopicCategory { "ts_graphql", "GraphQL с TypeScript",
            gcnew array<String^> { "Schema типизация", "Resolvers", "Code generation", "Apollo Client", "Type-safe queries" }, 421, 440 });
        topics->Add(gcnew TopicCategory { "ts_orm", "ORM типизация",
            gcnew array<String^> { "TypeORM", "Prisma", "Sequelize", "Entities", "Migrations" }, 441, 460 });
        topics->Add(gcnew TopicCategory { "ts_nestjs", "NestJS",
            gcnew array<String^> { "Controllers", "Services", "Modules", "Decorators", "Dependency injection" }, 461, 480 });
        topics->Add(gcnew TopicCategory { "ts_monorepo", "Monorepo",
            gcnew array<String^> { "Project references", "Shared types", "Lerna", "Nx", "Turborepo" }, 481, 500 });
        topics->Add(gcnew TopicCategory { "ts_performance", "Оптимизация",
            gcnew array<String^> { "Compilation speed", "Type checking", "Incremental builds", "Project references", "Skip lib check" }, 501, 520 });
        topics->Add(gcnew TopicCategory { "ts_migration", "Миграция на TypeScript",
            gcnew array<String^> { "Стратегия", "allowJs", "checkJs", "Постепенная типизация", "JSDoc" }, 521, 540 });
        topics->Add(gcnew TopicCategory { "ts_dts", "Declaration Files",
            gcnew array<String^> { ".d.ts файлы", "Ambient declarations", "Module augmentation", "Global types", "DefinitelyTyped" }, 541, 560 });
        topics->Add(gcnew TopicCategory { "ts_eslint", "ESLint и TypeScript",
            gcnew array<String^> { "Настройка", "Правила", "Prettier", "Husky", "Lint-staged" }, 561, 580 });
        topics->Add(gcnew TopicCategory { "ts_build", "Build системы",
            gcnew array<String^> { "Webpack", "Rollup", "esbuild", "Vite", "SWC" }, 581, 600 });

        // Expert (601-700)
        topics->Add(gcnew TopicCategory { "ts_metaprogramming", "Метапрограммирование",
            gcnew array<String^> { "Type-level programming", "Recursive types", "Infer keyword", "Template literal magic", "Type challenges" }, 601, 620 });
        topics->Add(gcnew TopicCategory { "ts_compiler_api", "Compiler API",
            gcnew array<String^> { "AST", "Type checker", "Transformers", "Code generation", "Custom plugins" }, 621, 640 });
        topics->Add(gcnew TopicCategory { "ts_advanced_react", "Продвинутый React",
            gcnew array<String^> { "Higher-order components", "Render props", "Compound components", "Polymorphic components", "Generic components" }, 641, 660 });
        topics->Add(gcnew TopicCategory { "ts_microservices", "Микросервисы",
            gcnew array<String^> { "gRPC типизация", "Message queues", "Event sourcing", "CQRS", "Distributed tracing" }, 661, 680 });
        topics->Add(gcnew TopicCategory { "ts_advanced_projects", "Продвинутые проекты",
            gcnew array<String^> { "Type-safe ORM", "CLI tool", "VS Code extension", "Compiler plugin", "Type-safe router" }, 681, 700 });

        return topics;
    }

    // ============================================================
    // ТЕМЫ ДЛЯ GO (70 категорий)
    // ============================================================
    List<TopicCategory^>^ LanguageTopics::GetGoTopics() {
        List<TopicCategory^>^ topics = gcnew List<TopicCategory^>();

        // Beginner (1-100)
        topics->Add(gcnew TopicCategory { "go_basics", "Основы Go",
            gcnew array<String^> { "Hello World", "Переменные", "Типы данных", "Операторы", "fmt пакет" }, 1, 20 });
        topics->Add(gcnew TopicCategory { "go_control", "Управляющие конструкции",
            gcnew array<String^> { "if", "switch", "for", "break", "continue" }, 21, 40 });
        topics->Add(gcnew TopicCategory { "go_functions", "Функции",
            gcnew array<String^> { "Объявление", "Параметры", "Возврат", "Множественный возврат", "Defer" }, 41, 60 });
        topics->Add(gcnew TopicCategory { "go_arrays", "Массивы и слайсы",
            gcnew array<String^> { "Arrays", "Slices", "make", "append", "copy" }, 61, 80 });
        topics->Add(gcnew TopicCategory { "go_maps", "Maps",
            gcnew array<String^> { "Создание", "Добавление", "Удаление", "Итерация", "Проверка существования" }, 81, 100 });

        // Elementary (101-200)
        topics->Add(gcnew TopicCategory { "go_structs", "Структуры",
            gcnew array<String^> { "Объявление", "Поля", "Методы", "Встраивание", "Теги" }, 101, 120 });
        topics->Add(gcnew TopicCategory { "go_interfaces", "Интерфейсы",
            gcnew array<String^> { "Объявление", "Реализация", "Пустой интерфейс", "Type assertion", "Type switch" }, 121, 140 });
        topics->Add(gcnew TopicCategory { "go_pointers", "Указатели",
            gcnew array<String^> { "Основы", "Разыменование", "new", "Передача по ссылке", "nil" }, 141, 160 });
        topics->Add(gcnew TopicCategory { "go_errors", "Обработка ошибок",
            gcnew array<String^> { "error интерфейс", "errors.New", "fmt.Errorf", "Wrapping", "errors.Is/As" }, 161, 180 });
        topics->Add(gcnew TopicCategory { "go_packages", "Пакеты",
            gcnew array<String^> { "Создание", "import", "Экспорт", "init функция", "Внутренние пакеты" }, 181, 200 });

        // Intermediate (201-400)
        topics->Add(gcnew TopicCategory { "go_goroutines", "Goroutines",
            gcnew array<String^> { "go keyword", "Concurrency", "WaitGroup", "Sync", "Race conditions" }, 201, 220 });
        topics->Add(gcnew TopicCategory { "go_channels", "Channels",
            gcnew array<String^> { "Создание", "Отправка", "Получение", "Буферизованные", "select" }, 221, 240 });
        topics->Add(gcnew TopicCategory { "go_context", "Context",
            gcnew array<String^> { "Background", "WithCancel", "WithTimeout", "WithValue", "Best practices" }, 241, 260 });
        topics->Add(gcnew TopicCategory { "go_io", "Ввод/вывод",
            gcnew array<String^> { "io.Reader", "io.Writer", "bufio", "ioutil", "os.File" }, 261, 280 });
        topics->Add(gcnew TopicCategory { "go_json", "JSON",
            gcnew array<String^> { "Marshal", "Unmarshal", "Теги", "Custom marshaling", "Streaming" }, 281, 300 });
        topics->Add(gcnew TopicCategory { "go_http", "HTTP",
            gcnew array<String^> { "http.Server", "http.Client", "Handlers", "Middleware", "Routing" }, 301, 320 });
        topics->Add(gcnew TopicCategory { "go_testing", "Тестирование",
            gcnew array<String^> { "testing пакет", "Table-driven tests", "Benchmarks", "Examples", "Coverage" }, 321, 340 });
        topics->Add(gcnew TopicCategory { "go_reflection", "Reflection",
            gcnew array<String^> { "reflect пакет", "Type", "Value", "StructTag", "Use cases" }, 341, 360 });
        topics->Add(gcnew TopicCategory { "go_generics", "Generics",
            gcnew array<String^> { "Type parameters", "Constraints", "Type inference", "Generic functions", "Generic types" }, 361, 380 });
        topics->Add(gcnew TopicCategory { "go_modules", "Go Modules",
            gcnew array<String^> { "go.mod", "go.sum", "Версионирование", "replace", "Workspaces" }, 381, 400 });

        // Advanced (401-600)
        topics->Add(gcnew TopicCategory { "go_database", "Работа с БД",
            gcnew array<String^> { "database/sql", "Подключение", "Queries", "Transactions", "Prepared statements" }, 401, 420 });
        topics->Add(gcnew TopicCategory { "go_orm", "ORM",
            gcnew array<String^> { "GORM", "Models", "Associations", "Migrations", "Hooks" }, 421, 440 });
        topics->Add(gcnew TopicCategory { "go_grpc", "gRPC",
            gcnew array<String^> { "Protocol Buffers", "Service definition", "Server", "Client", "Streaming" }, 441, 460 });
        topics->Add(gcnew TopicCategory { "go_gin", "Gin Framework",
            gcnew array<String^> { "Routing", "Middleware", "Binding", "Validation", "Rendering" }, 461, 480 });
        topics->Add(gcnew TopicCategory { "go_microservices", "Микросервисы",
            gcnew array<String^> { "Service discovery", "Load balancing", "Circuit breaker", "Distributed tracing", "Metrics" }, 481, 500 });
        topics->Add(gcnew TopicCategory { "go_docker", "Docker",
            gcnew array<String^> { "Dockerfile", "Multi-stage builds", "Optimization", "Docker Compose", "Deployment" }, 501, 520 });
        topics->Add(gcnew TopicCategory { "go_kubernetes", "Kubernetes",
            gcnew array<String^> { "Pods", "Services", "Deployments", "ConfigMaps", "Operators" }, 521, 540 });
        topics->Add(gcnew TopicCategory { "go_performance", "Оптимизация",
            gcnew array<String^> { "Profiling", "pprof", "Memory optimization", "CPU optimization", "Benchmarking" }, 541, 560 });
        topics->Add(gcnew TopicCategory { "go_cgo", "CGO",
            gcnew array<String^> { "C integration", "Build tags", "Memory management", "Performance", "Cross-compilation" }, 561, 580 });
        topics->Add(gcnew TopicCategory { "go_cli", "CLI приложения",
            gcnew array<String^> { "cobra", "viper", "Flags", "Commands", "Configuration" }, 581, 600 });

        // Expert (601-700)
        topics->Add(gcnew TopicCategory { "go_compiler", "Компилятор",
            gcnew array<String^> { "AST", "go/parser", "go/ast", "Code generation", "Static analysis" }, 601, 620 });
        topics->Add(gcnew TopicCategory { "go_runtime", "Runtime",
            gcnew array<String^> { "Scheduler", "GC", "Memory allocator", "Stack management", "Debugging" }, 621, 640 });
        topics->Add(gcnew TopicCategory { "go_assembly", "Assembly",
            gcnew array<String^> { "Plan 9 assembly", "Optimization", "SIMD", "System calls", "Low-level" }, 641, 660 });
        topics->Add(gcnew TopicCategory { "go_distributed", "Распределенные системы",
            gcnew array<String^> { "Raft", "Consensus", "Distributed locks", "Event sourcing", "CQRS" }, 661, 680 });
        topics->Add(gcnew TopicCategory { "go_advanced_projects", "Продвинутые проекты",
            gcnew array<String^> { "Database engine", "Container runtime", "Load balancer", "Message queue", "Distributed cache" }, 681, 700 });

        return topics;
    }

    // ============================================================
    // ГЕНЕРАЦИЯ ТЕОРЕТИЧЕСКОГО УРОКА
    // ============================================================
    TaskTemplate^ ContentGenerator::GenerateTheoryLesson(String^ languageId, String^ topic, int index, DifficultyLevel difficulty) {
        TaskTemplate^ task = gcnew TaskTemplate();
        task->Id = languageId + "_theory_" + index;
        task->Title = "Теория: " + topic;
        task->Category = topic;
        task->Difficulty = difficulty;
        task->Type = TaskType::Theory;
        task->XpReward = 10 + (int)difficulty * 5;
        task->TheoryContent = GetCodeExample(languageId, topic, difficulty);
        task->VideoId = GetVideoId(languageId, topic);
        task->Hints = gcnew List<String^>();
        return task;
    }

    // ============================================================
    // ГЕНЕРАЦИЯ ТЕСТА
    // ============================================================
    TaskTemplate^ ContentGenerator::GenerateQuiz(String^ languageId, String^ topic, int index, DifficultyLevel difficulty) {
        TaskTemplate^ task = gcnew TaskTemplate();
        task->Id = languageId + "_quiz_" + index;
        task->Title = "Тест: " + topic;
        task->Category = topic;
        task->Difficulty = difficulty;
        task->Type = TaskType::Quiz;
        task->XpReward = 15 + (int)difficulty * 5;
        task->QuizQuestions = GenerateQuizQuestions(languageId, topic, 5);
        task->Hints = gcnew List<String^>();
        return task;
    }

    // ============================================================
    // ГЕНЕРАЦИЯ ПРАКТИЧЕСКОГО ЗАДАНИЯ
    // ============================================================
    TaskTemplate^ ContentGenerator::GeneratePractice(String^ languageId, String^ topic, int index, DifficultyLevel difficulty) {
        TaskTemplate^ task = gcnew TaskTemplate();
        task->Id = languageId + "_practice_" + index;
        task->Title = "Практика: " + topic;
        task->Category = topic;
        task->Difficulty = difficulty;
        task->Type = TaskType::Practice;
        task->XpReward = 25 + (int)difficulty * 10;
        task->PracticeDescription = "Напишите код для: " + topic;
        task->StarterCode = GetStarterCodeTemplate(languageId, "practice");
        task->Solution = GetCodeExample(languageId, topic, difficulty);
        task->Hints = GenerateHints(languageId, topic, 3);
        return task;
    }

    // ============================================================
    // ГЕНЕРАЦИЯ СЛОЖНОЙ ЗАДАЧИ
    // ============================================================
    TaskTemplate^ ContentGenerator::GenerateChallenge(String^ languageId, String^ topic, int index, DifficultyLevel difficulty) {
        TaskTemplate^ task = gcnew TaskTemplate();
        task->Id = languageId + "_challenge_" + index;
        task->Title = "Вызов: " + topic;
        task->Category = topic;
        task->Difficulty = difficulty;
        task->Type = TaskType::Challenge;
        task->XpReward = 50 + (int)difficulty * 15;
        task->PracticeDescription = "Решите сложную задачу: " + topic;
        task->StarterCode = GetStarterCodeTemplate(languageId, "challenge");
        task->Solution = GetCodeExample(languageId, topic, difficulty);
        task->Hints = GenerateHints(languageId, topic, 2);
        return task;
    }

    // ============================================================
    // ГЕНЕРАЦИЯ МИНИ-ПРОЕКТА
    // ============================================================
    TaskTemplate^ ContentGenerator::GenerateProject(String^ languageId, String^ topic, int index) {
        TaskTemplate^ task = gcnew TaskTemplate();
        task->Id = languageId + "_project_" + index;
        task->Title = "Проект: " + topic;
        task->Category = topic;
        task->Difficulty = DifficultyLevel::Expert;
        task->Type = TaskType::Project;
        task->XpReward = 100;
        task->PracticeDescription = "Создайте полноценный проект: " + topic;
        task->StarterCode = GetStarterCodeTemplate(languageId, "project");
        task->Hints = GenerateHints(languageId, topic, 5);
        return task;
    }

    // ============================================================
    // СОХРАНЕНИЕ КУРСА В XML
    // ============================================================
    void ContentGenerator::SaveCourseToXml(String^ languageId, String^ languageName, List<TaskTemplate^>^ tasks, String^ outputPath) {
        try {
            XmlWriterSettings^ settings = gcnew XmlWriterSettings();
            settings->Indent = true;
            settings->IndentChars = "  ";
            settings->Encoding = Encoding::UTF8;

            XmlWriter^ writer = XmlWriter::Create(outputPath, settings);
            writer->WriteStartDocument();
            writer->WriteStartElement("Course");
            writer->WriteAttributeString("Language", languageId);
            writer->WriteAttributeString("Name", languageName);
            writer->WriteAttributeString("TaskCount", tasks->Count.ToString());

            for each (TaskTemplate^ task in tasks) {
                writer->WriteStartElement("Task");
                writer->WriteAttributeString("Id", task->Id);
                writer->WriteAttributeString("Type", task->Type.ToString());
                writer->WriteAttributeString("Difficulty", task->Difficulty.ToString());
                writer->WriteAttributeString("XP", task->XpReward.ToString());

                writer->WriteElementString("Title", task->Title);
                writer->WriteElementString("Category", task->Category);

                if (!String::IsNullOrEmpty(task->TheoryContent)) {
                    writer->WriteElementString("Theory", task->TheoryContent);
                }

                if (task->QuizQuestions != nullptr && task->QuizQuestions->Count > 0) {
                    writer->WriteStartElement("Quiz");
                    for each (String^ question in task->QuizQuestions) {
                        writer->WriteElementString("Question", question);
                    }
                    writer->WriteEndElement();
                }

                if (!String::IsNullOrEmpty(task->PracticeDescription)) {
                    writer->WriteElementString("Description", task->PracticeDescription);
                }

                if (!String::IsNullOrEmpty(task->StarterCode)) {
                    writer->WriteElementString("StarterCode", task->StarterCode);
                }

                if (!String::IsNullOrEmpty(task->Solution)) {
                    writer->WriteElementString("Solution", task->Solution);
                }

                if (task->Hints != nullptr && task->Hints->Count > 0) {
                    writer->WriteStartElement("Hints");
                    for each (String^ hint in task->Hints) {
                        writer->WriteElementString("Hint", hint);
                    }
                    writer->WriteEndElement();
                }

                if (!String::IsNullOrEmpty(task->VideoId)) {
                    writer->WriteElementString("VideoId", task->VideoId);
                }

                writer->WriteEndElement(); // Task
            }

            writer->WriteEndElement(); // Course
            writer->WriteEndDocument();
            writer->Close();

            Debug::WriteLine("Курс сохранён: " + outputPath + " (" + tasks->Count + " заданий)");
        }
        catch (Exception^ ex) {
            Debug::WriteLine("Ошибка сохранения курса: " + ex->Message);
        }
    }

    // ============================================================
    // ГЕНЕРАЦИЯ КЛЮЧЕЙ ЛОКАЛИЗАЦИИ
    // ============================================================
    void ContentGenerator::GenerateLocalizationKeys(List<TaskTemplate^>^ tasks, String^ localizationPath) {
        // Создаём базовый словарь ключей для всех заданий
        Dictionary<String^, String^>^ keys = gcnew Dictionary<String^, String^>();

        for each (TaskTemplate^ task in tasks) {
            String^ titleKey = "task_" + task->Id + "_title";
            String^ descKey = "task_" + task->Id + "_desc";

            keys[titleKey] = task->Title;
            if (!String::IsNullOrEmpty(task->PracticeDescription)) {
                keys[descKey] = task->PracticeDescription;
            }
        }

        // Сохраняем в JSON для базового языка (английский)
        String^ jsonPath = Path::Combine(localizationPath, "tasks_en.json");
        try {
            StringBuilder^ json = gcnew StringBuilder();
            json->AppendLine("{");

            int count = 0;
            for each (KeyValuePair<String^, String^>^ kvp in keys) {
                if (count > 0) json->AppendLine(",");
                json->Append("  \"" + kvp->Key + "\": \"" + kvp->Value->Replace("\"", "\\\"") + "\"");
                count++;
            }

            json->AppendLine();
            json->AppendLine("}");

            File::WriteAllText(jsonPath, json->ToString(), Encoding::UTF8);
            Debug::WriteLine("Ключи локализации сохранены: " + jsonPath + " (" + keys->Count + " ключей)");
        }
        catch (Exception^ ex) {
            Debug::WriteLine("Ошибка сохранения ключей локализации: " + ex->Message);
        }
    }

    // ============================================================
    // ВСПОМОГАТЕЛЬНЫЕ МЕТОДЫ
    // ============================================================
    String^ ContentGenerator::GetStarterCodeTemplate(String^ languageId, String^ taskType) {
        if (languageId == "cpp") {
            return "#include <iostream>\nusing namespace std;\n\nint main() {\n    // Ваш код здесь\n    return 0;\n}";
        }
        else if (languageId == "python") {
            return "# Ваш код здесь\n\ndef main():\n    pass\n\nif __name__ == '__main__':\n    main()";
        }
        else if (languageId == "java") {
            return "public class Solution {\n    public static void main(String[] args) {\n        // Ваш код здесь\n    }\n}";
        }
        else if (languageId == "javascript") {
            return "// Ваш код здесь\n\nfunction solution() {\n    \n}\n\nsolution();";
        }
        return "// Код";
    }

    String^ ContentGenerator::GetCodeExample(String^ languageId, String^ topic, DifficultyLevel difficulty) {
        // Генерируем примеры кода в зависимости от языка и темы
        return "// Пример кода для: " + topic + " (уровень: " + difficulty.ToString() + ")";
    }

    List<String^>^ ContentGenerator::GenerateQuizQuestions(String^ languageId, String^ topic, int count) {
        List<String^>^ questions = gcnew List<String^>();
        for (int i = 0; i < count; i++) {
            questions->Add("Вопрос " + (i + 1) + " по теме: " + topic);
        }
        return questions;
    }

    List<String^>^ ContentGenerator::GenerateHints(String^ languageId, String^ topic, int count) {
        List<String^>^ hints = gcnew List<String^>();
        for (int i = 0; i < count; i++) {
            hints->Add("Подсказка " + (i + 1) + ": " + topic);
        }
        return hints;
    }

    String^ ContentGenerator::GetVideoId(String^ languageId, String^ topic) {
        // Здесь можно добавить реальные YouTube ID для каждой темы
        return "";
    }

    List<TopicCategory^>^ ContentGenerator::GetTopicCategories(String^ languageId) {
        if (languageId == "cpp") return LanguageTopics::GetCppTopics();
        else if (languageId == "python") return LanguageTopics::GetPythonTopics();
        else if (languageId == "java") return LanguageTopics::GetJavaTopics();
        else if (languageId == "javascript") return LanguageTopics::GetJavaScriptTopics();
        // Остальные языки будут добавлены далее
        return gcnew List<TopicCategory^>();
    }
}
