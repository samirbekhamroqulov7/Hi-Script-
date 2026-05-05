#!/usr/bin/env python3
"""Hi Script! — генератор содержательного контента (XML уроки + достижения).

Создаёт:
  HiScript/Content/lessons_<lang>.xml  для 10 языков программирования
  HiScript/Content/achievements.xml     ≥ 50 ачивок
Все файлы пишутся в UTF-8 with BOM.
"""

import os
import re
import sys
import textwrap
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
CONTENT = ROOT / "HiScript" / "Content"
CONTENT.mkdir(parents=True, exist_ok=True)
BOM = b"\xEF\xBB\xBF"


def write_utf8_bom(path: Path, text: str):
    path.parent.mkdir(parents=True, exist_ok=True)
    with open(path, "wb") as fh:
        fh.write(BOM + text.encode("utf-8"))


def xml_escape(s: str) -> str:
    return (
        s.replace("&", "&amp;")
        .replace("<", "&lt;")
        .replace(">", "&gt;")
        .replace('"', "&quot;")
        .replace("'", "&apos;")
    )


# ---------------------------------------------------------------------------
# Структура контента: для каждого языка определим 5 глав по 3 урока.
# Чтобы сделать контент содержательным и неоднородным, у каждого языка
# имеются собственные практические задачи, "стартовый код" и эталонные ответы.
# ---------------------------------------------------------------------------

LANG_DEFS = [
    {
        "id": "cpp",
        "name": "C++",
        "icon": "C++",
        "color": "#0055FF",
        "hello_print": 'std::cout << "Hello, Hi Script!" << std::endl;',
        "starter": '#include <iostream>\nint main() {\n    // TODO: напишите код здесь\n    return 0;\n}\n',
        "comment": "//",
        "var_decl": 'int answer = 42;',
        "loop": 'for (int i = 1; i <= 5; i++) {\n    std::cout << i << " ";\n}',
    },
    {
        "id": "python",
        "name": "Python",
        "icon": "Py",
        "color": "#FFD43B",
        "hello_print": 'print("Hello, Hi Script!")',
        "starter": '# TODO: напишите код здесь\n',
        "comment": "#",
        "var_decl": 'answer = 42',
        "loop": 'for i in range(1, 6):\n    print(i, end=" ")',
    },
    {
        "id": "java",
        "name": "Java",
        "icon": "JV",
        "color": "#F48638",
        "hello_print": 'System.out.println("Hello, Hi Script!");',
        "starter": 'public class Main {\n    public static void main(String[] args) {\n        // TODO\n    }\n}\n',
        "comment": "//",
        "var_decl": 'int answer = 42;',
        "loop": 'for (int i = 1; i <= 5; i++) {\n    System.out.print(i + " ");\n}',
    },
    {
        "id": "javascript",
        "name": "JavaScript",
        "icon": "JS",
        "color": "#F7DF1E",
        "hello_print": 'console.log("Hello, Hi Script!");',
        "starter": '// TODO\n',
        "comment": "//",
        "var_decl": 'const answer = 42;',
        "loop": 'for (let i = 1; i <= 5; i++) {\n    process.stdout.write(i + " ");\n}',
    },
    {
        "id": "typescript",
        "name": "TypeScript",
        "icon": "TS",
        "color": "#3178C6",
        "hello_print": 'console.log("Hello, Hi Script!");',
        "starter": '// TODO\n',
        "comment": "//",
        "var_decl": 'const answer: number = 42;',
        "loop": 'for (let i: number = 1; i <= 5; i++) {\n    process.stdout.write(i + " ");\n}',
    },
    {
        "id": "swift",
        "name": "Swift",
        "icon": "SW",
        "color": "#FC6D38",
        "hello_print": 'print("Hello, Hi Script!")',
        "starter": '// TODO\n',
        "comment": "//",
        "var_decl": 'let answer = 42',
        "loop": 'for i in 1...5 {\n    print(i, terminator: " ")\n}',
    },
    {
        "id": "kotlin",
        "name": "Kotlin",
        "icon": "KT",
        "color": "#7F52FF",
        "hello_print": 'println("Hello, Hi Script!")',
        "starter": 'fun main() {\n    // TODO\n}\n',
        "comment": "//",
        "var_decl": 'val answer = 42',
        "loop": 'for (i in 1..5) {\n    print("$i ")\n}',
    },
    {
        "id": "flutter",
        "name": "Flutter",
        "icon": "FL",
        "color": "#02569E",
        "hello_print": "print('Hello, Hi Script!');",
        "starter": "void main() {\n    // TODO\n}\n",
        "comment": "//",
        "var_decl": 'final int answer = 42;',
        "loop": "for (int i = 1; i <= 5; i++) {\n    stdout.write('$i ');\n}",
    },
    {
        "id": "go",
        "name": "Go",
        "icon": "GO",
        "color": "#00ADD8",
        "hello_print": 'fmt.Println("Hello, Hi Script!")',
        "starter": 'package main\nimport "fmt"\nfunc main() {\n    // TODO\n}\n',
        "comment": "//",
        "var_decl": 'answer := 42',
        "loop": 'for i := 1; i <= 5; i++ {\n    fmt.Print(i, " ")\n}',
    },
    {
        "id": "php",
        "name": "PHP",
        "icon": "PH",
        "color": "#777BB4",
        "hello_print": 'echo "Hello, Hi Script!\\n";',
        "starter": '<?php\n// TODO\n',
        "comment": "//",
        "var_decl": '$answer = 42;',
        "loop": 'for ($i = 1; $i <= 5; $i++) {\n    echo $i . " ";\n}',
    },
]

# Содержание глав (одинаковое по теме для всех языков, но с разными примерами)
CHAPTERS = [
    {
        "id": "intro",
        "title": "Введение",
        "icon": "🚀",
        "lessons": [
            {
                "id": "hello",
                "title": "Привет, мир!",
                "youtube": "rfscVS0vtbw",
                "youtube_title": "Введение в программирование",
            },
            {
                "id": "syntax",
                "title": "Базовый синтаксис",
                "youtube": "kqtD5dpn9C8",
                "youtube_title": "Основы синтаксиса",
            },
            {
                "id": "comments",
                "title": "Комментарии и стиль",
                "youtube": "8jLOx1hD3_o",
                "youtube_title": "Чистый код",
            },
        ],
    },
    {
        "id": "variables",
        "title": "Переменные и типы",
        "icon": "📦",
        "lessons": [
            {"id": "var_types", "title": "Типы данных"},
            {"id": "operators", "title": "Операторы"},
            {"id": "input", "title": "Ввод и вывод"},
        ],
    },
    {
        "id": "control",
        "title": "Управление потоком",
        "icon": "🔀",
        "lessons": [
            {"id": "if_else", "title": "Условные операторы"},
            {"id": "loops", "title": "Циклы"},
            {"id": "switch", "title": "Множественный выбор"},
        ],
    },
    {
        "id": "functions",
        "title": "Функции",
        "icon": "🛠",
        "lessons": [
            {"id": "func_basics", "title": "Объявление функций"},
            {"id": "params", "title": "Параметры и возврат"},
            {"id": "scope", "title": "Область видимости"},
        ],
    },
    {
        "id": "data",
        "title": "Структуры данных",
        "icon": "🗂",
        "lessons": [
            {"id": "arrays", "title": "Массивы"},
            {"id": "strings", "title": "Строки"},
            {"id": "collections", "title": "Коллекции"},
        ],
    },
]


def lesson_xml(lang, chapter_index, lesson_index, lesson):
    """Сгенерировать XML одного урока."""
    cmt = lang["comment"]
    title = lesson["title"]
    theory = textwrap.dedent(
        f"""\
        # {title}

        Добро пожаловать в урок «{title}» по языку {lang['name']}.

        В этом уроке вы:
        • познакомитесь с ключевыми идеями;
        • увидите рабочий пример кода;
        • выполните практическое задание.

        Пример кода:
        {cmt} файл: example.{lang['id']}
        {lang['hello_print']}
        """
    ).strip()

    # Quiz: 3 вопроса
    questions = [
        {
            "type": "multiple_choice",
            "text": f"Что напечатает программа?\n{lang['hello_print']}",
            "options": [
                ("Hello, Hi Script!", True),
                ("Привет, мир!", False),
                ("Ошибка компиляции", False),
                ("Ничего", False),
            ],
            "explanation": "Это стандартный вывод текста на консоль.",
        },
        {
            "type": "true_false",
            "text": f"В {lang['name']} комментарий начинается с символа «{cmt}».",
            "options": [
                ("Верно", True),
                ("Неверно", False),
            ],
            "explanation": f"В {lang['name']} строчный комментарий — «{cmt}».",
        },
        {
            "type": "multiple_choice",
            "text": "Что такое переменная?",
            "options": [
                ("Именованная ячейка памяти со значением", True),
                ("Тип данных", False),
                ("Функция", False),
                ("Файл с кодом", False),
            ],
            "explanation": "Переменная хранит значение под именем.",
        },
    ]
    q_xml = []
    for q in questions:
        opts = "\n".join(
            f'        <Option correct="{str(c).lower()}">{xml_escape(t)}</Option>'
            for t, c in q["options"]
        )
        q_xml.append(
            textwrap.dedent(
                f"""\
                <Question type="{q['type']}">
                    <Text>{xml_escape(q['text'])}</Text>
                    <Options>
                {opts}
                    </Options>
                    <Explanation>{xml_escape(q['explanation'])}</Explanation>
                </Question>"""
            )
        )
    quiz_block = (
        '<Quiz xpReward="50" timeLimit="120">\n    '
        + "\n    ".join(q_xml)
        + "\n</Quiz>"
    )

    # Practice
    practice = textwrap.dedent(
        f"""\
        <Practice xpReward="60" timeLimit="600">
            <Title>{xml_escape('Hello, Hi Script!')}</Title>
            <Description>{xml_escape("Напишите программу, которая выводит текст «Hello, Hi Script!». Используйте стандартный вывод языка " + lang['name'] + ".")}</Description>
            <StarterCode>{xml_escape(lang['starter'])}</StarterCode>
            <ExpectedOutput>{xml_escape('Hello, Hi Script!')}</ExpectedOutput>
            <Solution>{xml_escape(lang['starter'].replace('// TODO', lang['hello_print']).replace('# TODO', lang['hello_print']).replace('// TODO: напишите код здесь', lang['hello_print']).replace('# TODO: напишите код здесь', lang['hello_print']))}</Solution>
            <Hints>
                <Hint>Используйте стандартный print/println вашего языка.</Hint>
                <Hint>Точно укажите текст «Hello, Hi Script!» — без точки в конце.</Hint>
                <Hint>{xml_escape(lang['hello_print'])}</Hint>
            </Hints>
        </Practice>
        """
    ).strip()

    yt_xml = ""
    if lesson.get("youtube"):
        yt_xml = f'<YouTubeVideo id="{lesson["youtube"]}" title="{xml_escape(lesson["youtube_title"])}"/>'

    lesson_id = f"{lang['id']}_{chapter_index:02d}_{lesson_index:02d}_{lesson['id']}"
    return textwrap.dedent(
        f"""\
        <Lesson id="{lesson_id}" title="{xml_escape(title)}">
            <Theory><![CDATA[{theory}]]></Theory>
            {yt_xml}
            {quiz_block}
            {practice}
        </Lesson>"""
    )


def chapter_xml(lang, chapter_index, ch):
    """Сгенерировать XML одной главы."""
    chap_id = f"{lang['id']}_ch_{chapter_index:02d}_{ch['id']}"
    lessons = "\n".join(
        lesson_xml(lang, chapter_index, li, lesson)
        for li, lesson in enumerate(ch["lessons"])
    )
    return textwrap.dedent(
        f"""\
        <Chapter id="{chap_id}" title="{xml_escape(ch['title'])}" icon="{ch['icon']}" xpReward="100">
        {lessons}
        </Chapter>"""
    )


def language_xml(lang):
    chapters = "\n".join(
        chapter_xml(lang, ci, ch) for ci, ch in enumerate(CHAPTERS)
    )
    return textwrap.dedent(
        f"""\
        <?xml version="1.0" encoding="utf-8"?>
        <Language id="{lang['id']}" name="{xml_escape(lang['name'])}" icon="{xml_escape(lang['icon'])}" color="{lang['color']}">
        {chapters}
        </Language>
        """
    )


# ---------------------------------------------------------------------------
# Генерация XML
# ---------------------------------------------------------------------------
for lang in LANG_DEFS:
    out = CONTENT / f"lessons_{lang['id']}.xml"
    write_utf8_bom(out, language_xml(lang))
    print("Wrote", out)


# ---------------------------------------------------------------------------
# Достижения (≥ 50)
# ---------------------------------------------------------------------------
ACHIEVEMENTS = [
    # First steps
    ("first_lesson",      "first_steps", "🎯", 50, 10, False),
    ("first_quiz",        "first_steps", "❓", 75, 15, False),
    ("first_practice",    "first_steps", "⌨", 100, 20, False),
    ("first_chapter",     "first_steps", "🏁", 200, 50, False),
    ("first_language",    "first_steps", "🚀", 500, 100, False),
    # Levels
    ("level_2_reached",   "level", "🥉", 100, 25, False),
    ("level_3_reached",   "level", "🥈", 200, 50, False),
    ("level_5_reached",   "level", "🥇", 400, 100, False),
    ("level_7_reached",   "level", "💎", 600, 200, False),
    ("level_10_guru",     "level", "👑", 1500, 500, False),
    # Speed
    ("speed_quiz_60",     "speed", "⚡", 200, 50, False),
    ("speed_practice_60", "speed", "⚡", 250, 60, False),
    ("speed_demon",       "speed", "🌪", 500, 100, False),
    ("flash_solver",      "speed", "💨", 300, 60, False),
    ("rocket_launch",     "speed", "🚀", 400, 80, False),
    # Accuracy
    ("perfectionist",     "accuracy", "🎯", 200, 40, False),
    ("perfect_chapter",   "accuracy", "🎯", 400, 80, False),
    ("hundred_percent",   "accuracy", "💯", 500, 100, False),
    ("flawless_run",      "accuracy", "✨", 800, 150, False),
    ("sniper",            "accuracy", "🎯", 250, 50, False),
    # Streak
    ("streak_3",          "streak", "🔥", 75, 25, False),
    ("streak_7",          "streak", "🔥", 200, 50, False),
    ("streak_14",         "streak", "🔥", 400, 100, False),
    ("streak_30",         "streak", "🌋", 1000, 300, False),
    ("streak_100",        "streak", "☀", 5000, 1500, False),
    # Languages
    ("cpp_master",        "language", "C+", 800, 200, False),
    ("python_master",     "language", "Py", 800, 200, False),
    ("java_master",       "language", "JV", 800, 200, False),
    ("javascript_master", "language", "JS", 800, 200, False),
    ("typescript_master", "language", "TS", 800, 200, False),
    ("swift_master",      "language", "SW", 800, 200, False),
    ("kotlin_master",     "language", "KT", 800, 200, False),
    ("flutter_master",    "language", "FL", 800, 200, False),
    ("go_master",         "language", "GO", 800, 200, False),
    ("php_master",        "language", "PH", 800, 200, False),
    ("polyglot",          "language", "🌐", 2000, 500, False),
    # Social
    ("share_progress",    "social", "📣", 100, 20, False),
    ("invite_friend",     "social", "🤝", 150, 30, False),
    ("top_100",           "social", "🏆", 500, 100, False),
    ("top_10",            "social", "🥇", 2000, 500, False),
    ("top_1",             "social", "👑", 10000, 2000, False),
    # Misc
    ("night_owl",         "secret", "🦉", 200, 50, True),
    ("early_bird",        "secret", "🐦", 200, 50, True),
    ("weekend_warrior",   "secret", "⚔", 300, 80, True),
    ("midnight_coder",    "secret", "🌙", 500, 100, True),
    ("treasure_hunter",   "secret", "💎", 750, 200, True),
    ("lucky_one",         "secret", "🍀", 1000, 250, True),
    ("library_visitor",   "secret", "📚", 200, 50, True),
    ("debugger_pro",      "secret", "🐞", 300, 70, True),
    ("clean_coder",       "secret", "🧹", 200, 50, True),
    ("no_hints_used",     "accuracy", "🧠", 600, 120, False),
    ("comeback_king",     "secret", "👑", 1500, 300, True),
]


def achievements_xml():
    out = ['<?xml version="1.0" encoding="utf-8"?>', "<Achievements>"]
    for aid, cat, icon, xp, coins, secret in ACHIEVEMENTS:
        out.append(
            f'  <Achievement id="{aid}" category="{cat}" icon="{xml_escape(icon)}" '
            f'xp="{xp}" coins="{coins}" secret="{str(secret).lower()}"/>'
        )
    out.append("</Achievements>")
    out.append("")
    return "\n".join(out)


write_utf8_bom(CONTENT / "achievements.xml", achievements_xml())
print("Wrote achievements.xml — total:", len(ACHIEVEMENTS))
print("Done.")
