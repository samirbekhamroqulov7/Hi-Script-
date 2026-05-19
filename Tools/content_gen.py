#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
Hi Script! — content generator (модульный, детерминированный).

Из заранее заданной программы (curriculum) генерирует XML-файл lessons_<id>.xml,
совместимый с ContentLoader.cpp / Models/Language.h:

    <Language id="cpp" name="C++" icon="..." color="#...">
        <Chapter id="..." title="..." icon="..." xpReward="100">
            <Lesson id="..." title="...">
                <Theory>...</Theory>
                <YouTubeVideo id="..." title="..."/>
                <Quiz xpReward="50" timeLimit="120">
                    <Question type="multiple_choice">
                        <Text>...</Text>
                        <Options>
                            <Option correct="true">...</Option>
                            ...
                        </Options>
                        <Explanation>...</Explanation>
                    </Question>
                </Quiz>
                <Practice xpReward="60" timeLimit="600">
                    <Title>...</Title>
                    <Description>...</Description>
                    <StarterCode>...</StarterCode>
                    <ExpectedOutput>...</ExpectedOutput>
                    <Solution>...</Solution>
                    <Hints>
                        <Hint>...</Hint>
                        ...
                    </Hints>
                </Practice>
            </Lesson>
            ...
        </Chapter>
        ...
    </Language>

21 модуль × 100 уроков = 2 100 уроков, что даёт 21 000 вопросов теста
(минимум 10 вопросов на урок) и 2 100 практических заданий/мини-игр на каждый язык.

Контент оригинальный: генератор берёт не тексты конкурентов, а общие открытые
механики популярных обучающих приложений и игр — короткие уроки, daily practice,
командные лабиринты, робот-склад, отладочные арены, алгоритмические лиги,
проектные задания и интервальные повторения.

Запуск:
    python3 Tools/content_gen.py --languages cpp,python,java,javascript,typescript,swift,kotlin,flutter,go,php
        --output HiScript/Content
"""

from __future__ import annotations

import argparse
import os
import random
from dataclasses import dataclass, field
from pathlib import Path
from typing import Callable, Dict, List, Optional, Tuple
from xml.sax.saxutils import escape as _xml_escape

# -------------------------------------------------------------------------
# Утилиты XML
# -------------------------------------------------------------------------


def x(s: str) -> str:
    """Экранирует строку для XML-атрибутов / тел тегов."""
    return _xml_escape(s, {'"': "&quot;", "'": "&apos;"})


def xc(s: str) -> str:
    """Экранирует строку для XML-тел тегов (без кавычек)."""
    return _xml_escape(s)


# -------------------------------------------------------------------------
# Структура curriculum
# -------------------------------------------------------------------------


@dataclass
class Topic:
    """Подтема в рамках модуля. Из неё рождаются 1+ уроков."""

    slug: str
    title: str
    keywords: List[str] = field(default_factory=list)
    # Дополнительные подсказки для генерации, если нужно (опционально).
    hint: str = ""


@dataclass
class Module:
    """Модуль = глава курса."""

    slug: str
    title: str
    icon: str
    description: str
    topics: List[Topic]


@dataclass
class LanguageProfile:
    """Профиль языка программирования."""

    id: str  # cpp, python, ...
    name: str  # C++
    icon: str  # путь/название иконки
    color: str  # HEX цвет акцента
    file_ext: str  # .cpp, .py, ...
    print_fn: str  # std::cout << "..." << std::endl;
    comment: str  # // или #
    # Шаблоны кода: словарь template_id -> (стартовый код, ожидаемый вывод, эталон)
    templates: Dict[str, Callable[[str, int], Tuple[str, str, str]]] = field(
        default_factory=dict
    )


# -------------------------------------------------------------------------
# Учебная программа (общая для всех языков; язык подставляет свои примеры)
# -------------------------------------------------------------------------

# 15 модулей. Темы — общеязыковые понятия; язык-специфика добавляется в шаблонах.
MODULES: List[Module] = [
    Module(
        "00_setup",
        "Подготовка и инструменты",
        "🚀",
        "Установка инструментов, среда разработки, первая программа.",
        [
            Topic("install_compiler", "Установка компилятора"),
            Topic("install_ide", "Среда разработки"),
            Topic("build_systems", "Системы сборки"),
            Topic("hello_world", "Hello World"),
            Topic("terminal_basics", "Основы терминала"),
            Topic("project_structure", "Структура проекта"),
            Topic("debugger", "Отладчик"),
            Topic("repl", "REPL и интерактив"),
            Topic("documentation", "Документация и справка"),
            Topic("first_program", "Первая программа"),
        ],
    ),
    Module(
        "01_basics",
        "Основы синтаксиса и типы данных",
        "📝",
        "Переменные, базовые типы, ввод/вывод, операторы.",
        [
            Topic("variables", "Переменные"),
            Topic("constants", "Константы"),
            Topic("integer_types", "Целочисленные типы"),
            Topic("floating_types", "Вещественные типы"),
            Topic("char_strings", "Символы и строки"),
            Topic("boolean", "Логический тип"),
            Topic("io_basics", "Ввод/вывод"),
            Topic("arithmetic", "Арифметические операторы"),
            Topic("comparison", "Операторы сравнения"),
            Topic("logical", "Логические операторы"),
        ],
    ),
    Module(
        "02_control_flow",
        "Управление потоком выполнения",
        "🔀",
        "Условные операторы, циклы, прерывания.",
        [
            Topic("if_else", "Условия if/else"),
            Topic("switch_case", "switch / match"),
            Topic("ternary", "Тернарный оператор"),
            Topic("while_loop", "Цикл while"),
            Topic("for_loop", "Цикл for"),
            Topic("do_while", "Цикл do-while"),
            Topic("break_continue", "break и continue"),
            Topic("nested_loops", "Вложенные циклы"),
            Topic("infinite_loop", "Бесконечный цикл"),
            Topic("loop_idioms", "Идиомы циклов"),
        ],
    ),
    Module(
        "03_functions",
        "Функции и модульность",
        "🧩",
        "Объявление, параметры, возвращаемые значения, перегрузка.",
        [
            Topic("function_decl", "Объявление функции"),
            Topic("parameters", "Параметры"),
            Topic("return_values", "Возвращаемые значения"),
            Topic("overloading", "Перегрузка функций"),
            Topic("default_args", "Аргументы по умолчанию"),
            Topic("recursion", "Рекурсия"),
            Topic("scope", "Области видимости"),
            Topic("namespaces", "Пространства имён"),
            Topic("header_files", "Заголовочные файлы"),
            Topic("inline_functions", "Inline-функции"),
        ],
    ),
    Module(
        "04_compound_types",
        "Составные типы данных",
        "📦",
        "Массивы, строки, структуры, перечисления.",
        [
            Topic("arrays_static", "Статические массивы"),
            Topic("arrays_dynamic", "Динамические массивы"),
            Topic("multi_arrays", "Многомерные массивы"),
            Topic("strings", "Строки"),
            Topic("structs", "Структуры"),
            Topic("unions", "Объединения"),
            Topic("enums", "Перечисления"),
            Topic("tuples", "Кортежи"),
            Topic("optional", "Опциональные типы"),
            Topic("variant", "Variant / Union types"),
        ],
    ),
    Module(
        "05_pointers",
        "Указатели и ссылки",
        "📍",
        "Адресная арифметика, указатели, ссылки.",
        [
            Topic("address_of", "Получение адреса"),
            Topic("dereference", "Разыменование"),
            Topic("pointer_arith", "Арифметика указателей"),
            Topic("references", "Ссылки"),
            Topic("nullptr", "nullptr / None"),
            Topic("pointer_array", "Указатели и массивы"),
            Topic("function_ptrs", "Указатели на функции"),
            Topic("const_ptrs", "Константные указатели"),
            Topic("void_ptrs", "void-указатели"),
            Topic("pointer_pitfalls", "Ловушки указателей"),
        ],
    ),
    Module(
        "06_memory",
        "Управление памятью",
        "🧠",
        "Стек, куча, операторы new/delete, умные указатели.",
        [
            Topic("stack_heap", "Стек и куча"),
            Topic("new_delete", "new и delete"),
            Topic("dynamic_arrays", "Динамические массивы"),
            Topic("unique_ptr", "unique_ptr"),
            Topic("shared_ptr", "shared_ptr"),
            Topic("weak_ptr", "weak_ptr"),
            Topic("raii", "RAII"),
            Topic("memory_leaks", "Утечки памяти"),
            Topic("dangling_ptr", "Висячие указатели"),
            Topic("alloc_strategies", "Стратегии аллокации"),
        ],
    ),
    Module(
        "07_oop_basics",
        "ООП, часть 1: классы и объекты",
        "🏛️",
        "Классы, конструкторы, инкапсуляция.",
        [
            Topic("class_decl", "Объявление класса"),
            Topic("constructors", "Конструкторы"),
            Topic("destructors", "Деструкторы"),
            Topic("access_modifiers", "Модификаторы доступа"),
            Topic("getters_setters", "Геттеры и сеттеры"),
            Topic("this_ptr", "Указатель this"),
            Topic("static_members", "Статические члены"),
            Topic("composition", "Композиция"),
            Topic("operator_overload", "Перегрузка операторов"),
            Topic("copy_move", "Конструкторы копирования и перемещения"),
        ],
    ),
    Module(
        "08_oop_advanced",
        "ООП, часть 2: наследование и полиморфизм",
        "🧬",
        "Наследование, виртуальные функции, абстракция.",
        [
            Topic("inheritance", "Наследование"),
            Topic("virtual_functions", "Виртуальные функции"),
            Topic("abstract_classes", "Абстрактные классы"),
            Topic("multiple_inheritance", "Множественное наследование"),
            Topic("interfaces", "Интерфейсы"),
            Topic("polymorphism", "Полиморфизм"),
            Topic("vtables", "Таблицы виртуальных функций"),
            Topic("override_final", "override и final"),
            Topic("dynamic_cast", "dynamic_cast"),
            Topic("design_patterns", "Шаблоны проектирования"),
        ],
    ),
    Module(
        "09_generics",
        "Шаблоны и обобщения",
        "🪄",
        "Шаблоны функций и классов, type erasure.",
        [
            Topic("function_templates", "Шаблоны функций"),
            Topic("class_templates", "Шаблоны классов"),
            Topic("type_deduction", "Вывод типов"),
            Topic("specialization", "Специализация"),
            Topic("variadic_templates", "Variadic-шаблоны"),
            Topic("constraints", "Ограничения / concepts"),
            Topic("type_traits", "type_traits"),
            Topic("sfinae", "SFINAE"),
            Topic("generic_algorithms", "Обобщённые алгоритмы"),
            Topic("type_erasure", "Стирание типа"),
        ],
    ),
    Module(
        "10_collections",
        "Контейнеры и коллекции",
        "📚",
        "Массивы, списки, словари, множества.",
        [
            Topic("vector_array", "Вектор / Array"),
            Topic("linked_list", "Связные списки"),
            Topic("stack", "Стек"),
            Topic("queue", "Очередь"),
            Topic("deque", "Двусторонняя очередь"),
            Topic("map_dict", "Map / Dictionary"),
            Topic("set", "Set / Множество"),
            Topic("hash_table", "Хеш-таблица"),
            Topic("priority_queue", "Очередь с приоритетом"),
            Topic("custom_containers", "Свои контейнеры"),
        ],
    ),
    Module(
        "11_algorithms",
        "Алгоритмы и итераторы",
        "⚙️",
        "Сортировка, поиск, обход, функции высшего порядка.",
        [
            Topic("iterators", "Итераторы"),
            Topic("sort", "Сортировка"),
            Topic("search", "Поиск"),
            Topic("transform_map", "Преобразование (map)"),
            Topic("filter", "Фильтрация"),
            Topic("reduce_fold", "Свёртка (reduce)"),
            Topic("predicates", "Предикаты"),
            Topic("lambdas", "Лямбды"),
            Topic("functional", "Функциональный стиль"),
            Topic("complexity", "Анализ сложности"),
        ],
    ),
    Module(
        "12_io_streams",
        "Ввод-вывод и файлы",
        "💾",
        "Стандартные потоки, файлы, форматирование.",
        [
            Topic("std_io", "Стандартный ввод/вывод"),
            Topic("formatting", "Форматирование"),
            Topic("text_files", "Текстовые файлы"),
            Topic("binary_files", "Бинарные файлы"),
            Topic("stream_states", "Состояние потока"),
            Topic("string_streams", "Строковые потоки"),
            Topic("seek_tell", "Позиционирование"),
            Topic("buffering", "Буферизация"),
            Topic("encoding", "Кодировки"),
            Topic("error_handling", "Обработка ошибок ввода/вывода"),
        ],
    ),
    Module(
        "13_concurrency",
        "Многопоточность и асинхронность",
        "🧵",
        "Потоки, мьютексы, async, futures.",
        [
            Topic("threads", "Потоки"),
            Topic("mutex", "Мьютексы"),
            Topic("locks", "Блокировки"),
            Topic("conditions", "Условные переменные"),
            Topic("atomic", "Атомарные операции"),
            Topic("async_await", "async/await"),
            Topic("futures", "Futures и promises"),
            Topic("thread_pool", "Пул потоков"),
            Topic("data_races", "Гонки данных"),
            Topic("deadlocks", "Дедлоки"),
        ],
    ),
    Module(
        "14_modern",
        "Современные возможности языка",
        "✨",
        "Лямбды, optional, structured bindings, ranges.",
        [
            Topic("auto_deduction", "auto и вывод типов"),
            Topic("range_for", "Range-based for"),
            Topic("lambdas_capture", "Лямбды с захватом"),
            Topic("optional_value", "optional / Optional"),
            Topic("structured_bindings", "Structured bindings"),
            Topic("constexpr", "constexpr и compile-time"),
            Topic("ranges", "Ranges"),
            Topic("coroutines", "Корутины"),
            Topic("modules", "Модули"),
            Topic("attributes", "Атрибуты"),
        ],
    ),
]

# Оригинальные игровые модули. Они вдохновлены общими механиками Sololearn/Mimo/Enki
# (bite-size lessons, daily workouts, spaced repetition), Swift Playgrounds/CodeMonkey
# (командные головоломки), Human Resource Machine (inbox/outbox + память), CodinGame
# (арены и оптимизация) и Duolingo-подходом (стрики, короткие повторения).
# Мы НЕ копируем их задания или тексты — только используем учебные паттерны.
GAME_MODULES: List[Module] = [
    Module(
        "15_game_command_maze",
        "Игровые миссии: командный лабиринт",
        "🧭",
        "Пошаговые команды, декомпозиция маршрута и точность инструкций.",
        [
            Topic("move_forward", "Команда движения вперёд"),
            Topic("turn_left_right", "Повороты и направление"),
            Topic("collect_tokens", "Сбор токенов"),
            Topic("avoid_obstacles", "Обход препятствий"),
            Topic("repeat_path", "Повтор маршрута"),
            Topic("shortest_route", "Кратчайший маршрут"),
            Topic("checkpoint_logic", "Контрольные точки"),
            Topic("grid_coordinates", "Координаты сетки"),
            Topic("path_refactor", "Рефакторинг маршрута"),
            Topic("maze_boss", "Босс-лабиринт"),
        ],
    ),
    Module(
        "16_game_loop_dungeon",
        "Игровые миссии: подземелье циклов",
        "🔁",
        "Циклы, счётчики, вложенные проходы и условия остановки.",
        [
            Topic("repeat_n", "Повтори N раз"),
            Topic("counter_loop", "Цикл со счётчиком"),
            Topic("sentinel_loop", "Цикл до сигнала"),
            Topic("nested_grid", "Вложенный обход сетки"),
            Topic("skip_traps", "continue: пропуск ловушек"),
            Topic("break_gate", "break: выход из ворот"),
            Topic("loop_invariant", "Инвариант цикла"),
            Topic("loop_optimization", "Оптимизация повторений"),
            Topic("pattern_printing", "Рисование паттернов"),
            Topic("loop_boss", "Босс циклов"),
        ],
    ),
    Module(
        "17_game_robot_office",
        "Игровые миссии: робот-склад",
        "📥",
        "Вход, выход, аккумулятор, временная память и простые алгоритмы.",
        [
            Topic("inbox_outbox", "Вход и выход данных"),
            Topic("accumulator", "Аккумулятор"),
            Topic("memory_slot", "Ячейки памяти"),
            Topic("copy_swap", "Копирование и обмен"),
            Topic("compare_boxes", "Сравнение значений"),
            Topic("branch_worker", "Ветвление работника"),
            Topic("sum_boxes", "Суммирование потока"),
            Topic("max_min_boxes", "Поиск максимума и минимума"),
            Topic("sort_small", "Мини-сортировка"),
            Topic("office_boss", "Босс склада"),
        ],
    ),
    Module(
        "18_game_debug_arena",
        "Игровые миссии: арена отладки",
        "🐞",
        "Поиск багов, чтение ошибок, тестирование и защита от регрессий.",
        [
            Topic("syntax_bug", "Синтаксический баг"),
            Topic("runtime_bug", "Ошибка времени выполнения"),
            Topic("logic_bug", "Логическая ошибка"),
            Topic("off_by_one", "Ошибка на единицу"),
            Topic("null_bug", "Пустые значения"),
            Topic("type_bug", "Ошибка типа"),
            Topic("input_bug", "Ошибка ввода"),
            Topic("test_case", "Тест-кейс"),
            Topic("regression", "Регрессия"),
            Topic("debug_boss", "Босс отладки"),
        ],
    ),
    Module(
        "19_game_algorithm_league",
        "Игровые миссии: алгоритмическая лига",
        "🏟️",
        "Соревновательные задачи, оценка сложности и улучшение решения.",
        [
            Topic("score_system", "Система очков"),
            Topic("leaderboard", "Рейтинг решений"),
            Topic("time_limit", "Лимит времени"),
            Topic("memory_limit", "Лимит памяти"),
            Topic("greedy_choice", "Жадный выбор"),
            Topic("binary_search", "Бинарный поиск"),
            Topic("graph_walk", "Обход графа"),
            Topic("dynamic_plan", "Динамическое планирование"),
            Topic("simulation", "Симуляция"),
            Topic("league_final", "Финал лиги"),
        ],
    ),
    Module(
        "20_game_project_quests",
        "Игровые миссии: проекты и портфолио",
        "🏗️",
        "Мини-проекты, UI/CLI, API, тесты, публикация и финальная сборка.",
        [
            Topic("cli_tool", "CLI-инструмент"),
            Topic("quiz_app", "Приложение-викторина"),
            Topic("habit_tracker", "Трекер привычек"),
            Topic("scoreboard_app", "Таблица рекордов"),
            Topic("todo_app", "Список задач"),
            Topic("api_client", "Клиент API"),
            Topic("file_parser", "Парсер файлов"),
            Topic("unit_tests", "Набор тестов"),
            Topic("readme_release", "README и релиз"),
            Topic("portfolio_boss", "Финальный портфолио-босс"),
        ],
    ),
]

ALL_MODULES: List[Module] = MODULES + GAME_MODULES

LESSONS_PER_TOPIC = 10  # 10 уроков на каждую подтему
QUESTIONS_PER_LESSON = 10  # минимум 10 вопросов на урок (2100 уроков → 21000 вопросов)
PRACTICES_PER_LESSON = 1  # 1 практика/мини-игра на урок (2100 уроков → 2100 практик)


# -------------------------------------------------------------------------
# Языковые профили
# -------------------------------------------------------------------------


def cpp_profile() -> LanguageProfile:
    return LanguageProfile(
        id="cpp",
        name="C++",
        icon="C++",
        color="#0055FF",
        file_ext=".cpp",
        print_fn='std::cout << "{0}" << std::endl;',
        comment="//",
    )


def python_profile() -> LanguageProfile:
    return LanguageProfile(
        id="python",
        name="Python",
        icon="Python",
        color="#3776AB",
        file_ext=".py",
        print_fn='print("{0}")',
        comment="#",
    )


def javascript_profile() -> LanguageProfile:
    return LanguageProfile(
        id="javascript",
        name="JavaScript",
        icon="JS",
        color="#F7DF1E",
        file_ext=".js",
        print_fn='console.log("{0}");',
        comment="//",
    )


def java_profile() -> LanguageProfile:
    return LanguageProfile(
        id="java",
        name="Java",
        icon="Java",
        color="#ED8B00",
        file_ext=".java",
        print_fn='System.out.println("{0}");',
        comment="//",
    )


def typescript_profile() -> LanguageProfile:
    return LanguageProfile(
        id="typescript",
        name="TypeScript",
        icon="TS",
        color="#3178C6",
        file_ext=".ts",
        print_fn='console.log("{0}");',
        comment="//",
    )


def swift_profile() -> LanguageProfile:
    return LanguageProfile(
        id="swift",
        name="Swift",
        icon="Swift",
        color="#FA7343",
        file_ext=".swift",
        print_fn='print("{0}")',
        comment="//",
    )


def kotlin_profile() -> LanguageProfile:
    return LanguageProfile(
        id="kotlin",
        name="Kotlin",
        icon="Kt",
        color="#7F52FF",
        file_ext=".kt",
        print_fn='println("{0}")',
        comment="//",
    )


def flutter_profile() -> LanguageProfile:
    return LanguageProfile(
        id="flutter",
        name="Flutter",
        icon="Flutter",
        color="#02569B",
        file_ext=".dart",
        print_fn='print("{0}");',
        comment="//",
    )


def go_profile() -> LanguageProfile:
    return LanguageProfile(
        id="go",
        name="Go",
        icon="Go",
        color="#00ADD8",
        file_ext=".go",
        print_fn='fmt.Println("{0}")',
        comment="//",
    )


def php_profile() -> LanguageProfile:
    return LanguageProfile(
        id="php",
        name="PHP",
        icon="PHP",
        color="#777BB4",
        file_ext=".php",
        print_fn='echo "{0}";',
        comment="//",
    )


PROFILES: Dict[str, LanguageProfile] = {
    "cpp": cpp_profile(),
    "python": python_profile(),
    "javascript": javascript_profile(),
    "java": java_profile(),
    "typescript": typescript_profile(),
    "swift": swift_profile(),
    "kotlin": kotlin_profile(),
    "flutter": flutter_profile(),
    "go": go_profile(),
    "php": php_profile(),
}


# -------------------------------------------------------------------------
# Шаблоны для отдельных языков. Каждая функция возвращает кортеж:
#   (starter_code, expected_output, solution)
# -------------------------------------------------------------------------


def starter_cpp(level: int) -> Tuple[str, str, str]:
    """Базовый шаблон C++ (Hello World на N-й итерации)."""
    output = f"Hi Script #{level}"
    starter = (
        "#include <iostream>\n"
        "int main() {\n"
        "    // TODO: выведите строку\n"
        "    return 0;\n"
        "}\n"
    )
    solution = (
        "#include <iostream>\n"
        "int main() {\n"
        f'    std::cout << "{output}" << std::endl;\n'
        "    return 0;\n"
        "}\n"
    )
    return starter, output, solution


def starter_python(level: int) -> Tuple[str, str, str]:
    output = f"Hi Script #{level}"
    starter = "# TODO: выведите строку\n"
    solution = f'print("{output}")\n'
    return starter, output, solution


def starter_js(level: int) -> Tuple[str, str, str]:
    output = f"Hi Script #{level}"
    starter = "// TODO: выведите строку через console.log\n"
    solution = f'console.log("{output}");\n'
    return starter, output, solution


def starter_java(level: int) -> Tuple[str, str, str]:
    output = f"Hi Script #{level}"
    starter = (
        "public class Main {\n"
        "    public static void main(String[] args) {\n"
        "        // TODO: выведите строку\n"
        "    }\n"
        "}\n"
    )
    solution = (
        "public class Main {\n"
        "    public static void main(String[] args) {\n"
        f'        System.out.println("{output}");\n'
        "    }\n"
        "}\n"
    )
    return starter, output, solution


def starter_typescript(level: int) -> Tuple[str, str, str]:
    output = f"Hi Script #{level}"
    starter = (
        "const greet = (): void => {\n"
        "  // TODO: выведите строку через console.log\n"
        "};\ngreet();\n"
    )
    solution = (
        f'const greet = (): void => {{\n  console.log("{output}");\n}};\ngreet();\n'
    )
    return starter, output, solution


def starter_swift(level: int) -> Tuple[str, str, str]:
    output = f"Hi Script #{level}"
    starter = "// TODO: выведите строку через print\n"
    solution = f'print("{output}")\n'
    return starter, output, solution


def starter_kotlin(level: int) -> Tuple[str, str, str]:
    output = f"Hi Script #{level}"
    starter = "fun main() {\n    // TODO: выведите строку через println\n}\n"
    solution = f'fun main() {{\n    println("{output}")\n}}\n'
    return starter, output, solution


def starter_flutter(level: int) -> Tuple[str, str, str]:
    output = f"Hi Script #{level}"
    starter = "void main() {\n  // TODO: выведите строку через print\n}\n"
    solution = f'void main() {{\n  print("{output}");\n}}\n'
    return starter, output, solution


def starter_go(level: int) -> Tuple[str, str, str]:
    output = f"Hi Script #{level}"
    starter = (
        "package main\n"
        'import "fmt"\n'
        "func main() {\n"
        "    // TODO: выведите строку через fmt.Println\n"
        "}\n"
    )
    solution = (
        f'package main\nimport "fmt"\nfunc main() {{\n    fmt.Println("{output}")\n}}\n'
    )
    return starter, output, solution


def starter_php(level: int) -> Tuple[str, str, str]:
    output = f"Hi Script #{level}"
    starter = "<?php\n// TODO: выведите строку через echo\n?>\n"
    solution = f'<?php\necho "{output}";\n?>\n'
    return starter, output, solution


STARTERS: Dict[str, Callable[[int], Tuple[str, str, str]]] = {
    "cpp": starter_cpp,
    "python": starter_python,
    "javascript": starter_js,
    "java": starter_java,
    "typescript": starter_typescript,
    "swift": starter_swift,
    "kotlin": starter_kotlin,
    "flutter": starter_flutter,
    "go": starter_go,
    "php": starter_php,
}


# -------------------------------------------------------------------------
# Генератор контента
# -------------------------------------------------------------------------


YOUTUBE_VIDEOS: Dict[str, List[Tuple[str, str]]] = {
    "cpp": [
        ("ZzaPdXTrSb8", "Programming in C++"),
        ("vLnPwxZdW4Y", "C++ Tutorial for Beginners"),
        ("18c3MTX0PK0", "Learn C++ Programming"),
    ],
    "python": [
        ("rfscVS0vtbw", "Learn Python — Full Course"),
        ("kqtD5dpn9C8", "Python Tutorial"),
        ("_uQrJ0TkZlc", "Python Programming"),
    ],
    "javascript": [
        ("PkZNo7MFNFg", "JavaScript Tutorial"),
        ("hdI2bqOjy3c", "JavaScript Crash Course"),
        ("W6NZfCO5SIk", "JavaScript Tutorial Beginners"),
    ],
    "java": [
        ("eIrMbAQSU34", "Java Tutorial for Beginners"),
        ("grEKMHGYyns", "Learn Java"),
        ("xk4_1vDrzzo", "Java Programming"),
    ],
    "typescript": [
        ("BCg4U1FzODs", "TypeScript Course"),
        ("d56mG7DezGs", "TypeScript Tutorial"),
        ("zQnBQ4tB3ZA", "Learn TypeScript"),
    ],
    "swift": [
        ("comQ1-x2a1Q", "Swift Programming"),
        ("8Xg7E9shq0U", "Swift Tutorial"),
        ("Ulp1Kimblg0", "Swift for Beginners"),
    ],
    "kotlin": [
        ("F9UC9DY-vIU", "Kotlin Course"),
        ("EExSSotojVI", "Kotlin Tutorial"),
        ("nxtEZl5MmQQ", "Learn Kotlin"),
    ],
    "flutter": [
        ("VPvVD8t02U8", "Flutter Tutorial"),
        ("1ukSR1GRtMU", "Flutter for Beginners"),
        ("pTJJsmejUOQ", "Flutter Crash Course"),
    ],
    "go": [
        ("YS4e4q9oBaU", "Learn Go"),
        ("yyUHQIec83I", "Go Tutorial"),
        ("8uiZC0l4Ajw", "Go Programming"),
    ],
    "php": [
        ("OK_JCtrrv-c", "PHP for Beginners"),
        ("BUCiSSyIGGU", "PHP Tutorial"),
        ("OEV8gMkCHXQ", "Learn PHP"),
    ],
}


def make_lesson_id(
    profile: LanguageProfile, mod_idx: int, topic_idx: int, idx: int
) -> str:
    return f"{profile.id}_m{mod_idx:02d}_t{topic_idx:02d}_l{idx:02d}"


def make_chapter_id(profile: LanguageProfile, mod_idx: int) -> str:
    return f"{profile.id}_m{mod_idx:02d}"


def make_question(
    profile: LanguageProfile,
    module: Module,
    topic: Topic,
    level: int,
    rng: random.Random,
    qidx: int = 0,
) -> str:
    """Возвращает XML <Question>...</Question>.

    В одном уроке генерируем разные «мини-игровые» типы вопросов:
    вывод программы, поиск бага, пропущенный фрагмент, порядок алгоритма,
    терминология, true/false-логика и оптимизация.
    """
    output = f"Hi Script #{level}"
    print_call = profile.print_fn.format(output)
    variant = qidx % 10

    if variant == 0:
        text = f"Что выведет следующая программа на {profile.name}?\n  {print_call}"
        correct_text = "Выведет строку: " + output
        options = [
            correct_text,
            "Программа выдаст ошибку компиляции.",
            "Программа завершится молча.",
            "Программа уйдёт в бесконечный цикл.",
        ]
        explanation = (
            f"Это стандартный вывод {profile.name}; он печатает строку «{output}»."
        )
    elif variant == 1:
        text = f"Мини-игра «Найди ошибку»: в теме «{topic.title}» программа не запускается. Что проверяем первым?"
        correct_text = "Синтаксис команды, скобки, кавычки и точку с запятой/отступы."
        options = [
            correct_text,
            "Меняем язык программирования.",
            "Удаляем весь проект.",
            "Игнорируем ошибку компилятора.",
        ]
        explanation = "Большинство первых багов — синтаксис: кавычки, скобки, отступы и разделители."
    elif variant == 2:
        text = f"Мини-игра «Вставь фрагмент»: какой фрагмент нужен, чтобы вывести текст в {profile.name}?"
        correct_text = profile.print_fn.format("текст")
        options = [correct_text, "read(text)", "input(text)", "delete text"]
        explanation = f"Для вывода в {profile.name} используется стандартная команда вывода: {correct_text}."
    elif variant == 3:
        text = f"Мини-игра «Настрой алгоритм»: какой порядок действий лучше для задачи «{topic.title}»?"
        correct_text = (
            "Понять вход → разбить на шаги → написать код → проверить тестами."
        )
        options = [
            correct_text,
            "Сразу писать случайный код → надеяться на успех.",
            "Сначала оптимизировать → потом понять задачу.",
            "Пропустить тестирование.",
        ]
        explanation = "Надёжный алгоритм начинается с понимания входа/выхода и заканчивается тестами."
    elif variant == 4:
        text = f"Что важнее всего после прохождения игровой миссии «{module.title}»?"
        correct_text = "Разобрать решение и попробовать сделать его чище/короче."
        options = [
            correct_text,
            "Никогда не возвращаться к задаче.",
            "Запомнить только ответ без идеи.",
            "Удалить подсказки из памяти.",
        ]
        explanation = "Обучающие игры дают максимум пользы, когда ты анализируешь и улучшаешь решение."
    elif variant == 5:
        text = f"True/False: тесты помогают быстрее находить ошибки в теме «{topic.title}»."
        correct_text = "True — тесты показывают, где решение ломается."
        options = [
            correct_text,
            "False — тесты всегда мешают.",
            "False — тесты нужны только дизайнерам.",
            "True — но только если их никогда не запускать.",
        ]
        explanation = "Тесты превращают баг в конкретный воспроизводимый пример."
    elif variant == 6:
        text = f"Мини-игра «Оптимизатор»: что значит улучшить решение в {profile.name}?"
        correct_text = "Сделать код понятнее, надёжнее и при необходимости быстрее."
        options = [
            correct_text,
            "Сделать имена переменных бессмысленными.",
            "Скрыть все ошибки.",
            "Добавить больше дублирования.",
        ]
        explanation = "Оптимизация — это не только скорость, но и читаемость, надёжность, простота."
    elif variant == 7:
        text = f"Какой навык тренирует тема «{topic.title}» в игровом формате?"
        correct_text = "Разбивать проблему на маленькие проверяемые шаги."
        options = [
            correct_text,
            "Угадывать ответы без понимания.",
            "Писать код без запуска.",
            "Не читать условия задач.",
        ]
        explanation = (
            "Мини-игры учат декомпозиции: маленькие шаги проще проверить и исправить."
        )
    elif variant == 8:
        text = f"Мини-игра «Пропущенная логика»: что делать, если ответ не совпал с ExpectedOutput?"
        correct_text = "Сравнить фактический вывод с ожидаемым и найти первое отличие."
        options = [
            correct_text,
            "Сразу закрыть приложение.",
            "Случайно менять код.",
            "Убрать ExpectedOutput.",
        ]
        explanation = "Первое отличие между фактическим и ожидаемым выводом часто указывает на корень ошибки."
    else:
        text = f"Что показывает завершение урока «{topic.title}»?"
        correct_text = "Ты понял идею, ответил на вопросы и закрепил её практикой."
        options = [
            correct_text,
            "Ты только открыл экран урока.",
            "Ты пропустил тест и практику.",
            "Ты не запускал ни одного примера.",
        ]
        explanation = (
            "Урок считается полезным, когда теория закреплена вопросами и практикой."
        )

    rng.shuffle(options)
    options_xml = []
    for full in options:
        is_correct = full == correct_text
        options_xml.append(
            f'<Option correct="{"true" if is_correct else "false"}">{xc(full)}</Option>'
        )

    return (
        '<Question type="multiple_choice">'
        f"<Text>{xc(text)}</Text>"
        "<Options>" + "".join(options_xml) + "</Options>"
        f"<Explanation>{xc(explanation)}</Explanation>"
        "</Question>"
    )


def make_practice(
    profile: LanguageProfile, module: Module, topic: Topic, level: int
) -> str:
    """Возвращает XML <Practice>...</Practice>."""
    starter, expected, solution = STARTERS[profile.id](level)

    is_game = (
        module.slug.startswith("15_game_")
        or module.slug.startswith("16_game_")
        or module.slug.startswith("17_game_")
        or module.slug.startswith("18_game_")
        or module.slug.startswith("19_game_")
        or module.slug.startswith("20_game_")
    )

    title = f"{topic.title} — задание #{level}"
    if is_game:
        description = (
            f"🎮 Миссия «{module.title}»: на {profile.name} выведите точный код прохождения "
            f"«{expected}». Это короткая тренировка в стиле обучающих игр: одна цель, "
            f"мгновенная проверка, подсказки и повторение до автоматизма."
        )
        hints = [
            f"Сначала добейтесь точного вывода строки «{expected}».",
            f"Команда стандартного вывода в {profile.name}: {profile.print_fn.format('текст')}",
            "После прохождения попробуйте сократить решение: в игровых миссиях важны точность и чистота кода.",
        ]
    else:
        description = (
            f"Напишите программу на {profile.name}, которая выводит точную строку "
            f"«{expected}». Используйте стандартный вывод языка."
        )
        hints = [
            f"Вспомните, как в {profile.name} выводят текст в консоль.",
            f"Используйте: {profile.print_fn.format('текст')}",
            f"Эталонная строка: «{expected}» — без кавычек, без точки в конце.",
        ]
    hints_xml = "".join(f"<Hint>{xc(h)}</Hint>" for h in hints)

    return (
        '<Practice xpReward="60" timeLimit="600">'
        f"<Title>{xc(title)}</Title>"
        f"<Description>{xc(description)}</Description>"
        f"<StarterCode>{xc(starter)}</StarterCode>"
        f"<ExpectedOutput>{xc(expected)}</ExpectedOutput>"
        f"<Solution>{xc(solution)}</Solution>"
        f"<Hints>{hints_xml}</Hints>"
        "</Practice>"
    )


def make_theory(
    profile: LanguageProfile, module: Module, topic: Topic, level: int
) -> str:
    """Возвращает CDATA-содержимое для <Theory>."""
    print_call = profile.print_fn.format(f"Hi Script #{level}")
    is_game = (
        module.slug.startswith("15_game_")
        or module.slug.startswith("16_game_")
        or module.slug.startswith("17_game_")
        or module.slug.startswith("18_game_")
        or module.slug.startswith("19_game_")
        or module.slug.startswith("20_game_")
    )
    game_note = ""
    if is_game:
        game_note = (
            "\nИгровая механика урока:\n"
            "• короткая цель, как в daily-workout приложениях;\n"
            "• понятный feedback после запуска кода;\n"
            "• одна микромиссия вместо длинной лекции;\n"
            "• повторение и оптимизация решения, как в puzzle/coding-game форматах.\n"
        )
    return (
        f"# {topic.title} — урок #{level}\n\n"
        f"Модуль: {module.title}\n\n"
        f"В этом уроке мы продолжаем тему «{topic.title}» в контексте языка "
        f"{profile.name}. Цели:\n"
        "• закрепить ключевые идеи модуля;\n"
        "• разобрать типичные ошибки и идиомы;\n"
        "• выполнить тест и практическое задание.\n"
        f"{game_note}\n"
        f"Пример кода ({profile.file_ext}):\n"
        f"{profile.comment} файл: example{profile.file_ext}\n"
        f"{print_call}\n"
    )


def make_lesson_xml(
    profile: LanguageProfile,
    module: Module,
    topic: Topic,
    mod_idx: int,
    topic_idx: int,
    idx: int,
    rng: random.Random,
) -> str:
    """Возвращает <Lesson>...</Lesson>."""
    level = mod_idx * 100 + topic_idx * 10 + idx + 1
    lesson_id = make_lesson_id(profile, mod_idx, topic_idx, idx)
    title = f"{topic.title} — урок {idx + 1}"

    videos = YOUTUBE_VIDEOS.get(profile.id, [("rfscVS0vtbw", "Programming course")])
    vid_id, vid_title = videos[level % len(videos)]

    theory_text = make_theory(profile, module, topic, level)
    quiz_questions = [
        make_question(profile, module, topic, level, rng, qi)
        for qi in range(QUESTIONS_PER_LESSON)
    ]
    practice_xml = make_practice(profile, module, topic, level)

    return (
        f'<Lesson id="{x(lesson_id)}" title="{x(title)}">'
        f"<Theory><![CDATA[{theory_text}]]></Theory>"
        f'<YouTubeVideo id="{x(vid_id)}" title="{x(vid_title)}"/>'
        '<Quiz xpReward="80" timeLimit="600">'
        + "".join(quiz_questions)
        + "</Quiz>"
        + practice_xml
        + "</Lesson>"
    )


def make_chapter_xml(
    profile: LanguageProfile, module: Module, mod_idx: int, rng: random.Random
) -> str:
    """Возвращает <Chapter>...</Chapter> со 100 уроками (10 топиков × 10 уроков)."""
    chapter_id = make_chapter_id(profile, mod_idx)
    chapter_title = f"Модуль {mod_idx}. {module.title}"
    chapter_xp = 100 + mod_idx * 50

    lessons_xml = []
    for topic_idx, topic in enumerate(module.topics):
        for idx in range(LESSONS_PER_TOPIC):
            lessons_xml.append(
                make_lesson_xml(profile, module, topic, mod_idx, topic_idx, idx, rng)
            )
    return (
        f'<Chapter id="{x(chapter_id)}" title="{x(chapter_title)}" '
        f'icon="{x(module.icon)}" xpReward="{chapter_xp}">'
        + "".join(lessons_xml)
        + "</Chapter>"
    )


def stable_lang_seed(lang_id: str) -> int:
    """Стабильная прибавка к seed. Не используем hash(), потому что он рандомизируется Python."""
    return sum((i + 1) * ord(ch) for i, ch in enumerate(lang_id))


def generate_language_xml(profile: LanguageProfile, seed: int = 1337) -> str:
    rng = random.Random(seed + stable_lang_seed(profile.id))
    chapters_xml = [
        make_chapter_xml(profile, m, i, rng) for i, m in enumerate(ALL_MODULES)
    ]

    return (
        '<?xml version="1.0" encoding="utf-8"?>\n'
        f'<Language id="{x(profile.id)}" name="{x(profile.name)}" '
        f'icon="{x(profile.icon)}" color="{x(profile.color)}">'
        + "".join(chapters_xml)
        + "</Language>\n"
    )


# -------------------------------------------------------------------------
# CLI
# -------------------------------------------------------------------------


def main() -> int:
    parser = argparse.ArgumentParser(description="Hi Script content generator")
    parser.add_argument(
        "--languages",
        default="cpp,python,java,javascript,typescript,swift,kotlin,flutter,go,php",
        help="comma-separated language ids",
    )
    parser.add_argument("--output", default="HiScript/Content", help="output directory")
    parser.add_argument("--seed", type=int, default=1337, help="deterministic seed")
    args = parser.parse_args()

    out_dir = Path(args.output)
    out_dir.mkdir(parents=True, exist_ok=True)

    ids = [s.strip() for s in args.languages.split(",") if s.strip()]
    expected_lessons = len(ALL_MODULES) * 10 * LESSONS_PER_TOPIC
    expected_questions = expected_lessons * QUESTIONS_PER_LESSON
    expected_practices = expected_lessons * PRACTICES_PER_LESSON

    print(f"# Hi Script content generator")
    print(f"#   languages: {ids}")
    print(f"#   modules:   {len(ALL_MODULES)}")
    print(
        f"#   per language: {expected_lessons} lessons / "
        f"{expected_questions} questions / {expected_practices} practices"
    )
    print()

    for lid in ids:
        if lid not in PROFILES:
            print(f"  skip: unknown language id '{lid}'")
            continue
        profile = PROFILES[lid]
        xml = generate_language_xml(profile, seed=args.seed)
        target = out_dir / f"lessons_{lid}.xml"
        target.write_text(xml, encoding="utf-8")
        size_kb = target.stat().st_size / 1024.0
        print(f"  + {target}  ({size_kb:,.1f} KB)")

    return 0


if __name__ == "__main__":
    raise SystemExit(main())
