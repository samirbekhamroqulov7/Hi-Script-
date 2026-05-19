#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""Generate English learning-content XML into HiScript/Content/en.

This complements the Russian root content. ContentLoader will automatically load
Content/<ui-locale>/lessons_<language>.xml when available, otherwise it falls back
to Content/en and then to the root files.
"""

from __future__ import annotations

import argparse
import random
from pathlib import Path
from xml.sax.saxutils import escape as xml_escape

import content_gen as base


def x(s: str) -> str:
    return xml_escape(s, {'"': "&quot;", "'": "&apos;"})


def xc(s: str) -> str:
    return xml_escape(s)


def title_from_slug(slug: str) -> str:
    return slug.replace("_", " ").replace("/", " ").title()


def module_title(module: base.Module) -> str:
    return title_from_slug(
        module.slug[3:]
        if len(module.slug) > 3 and module.slug[2] == "_"
        else module.slug
    )


def topic_title(topic: base.Topic) -> str:
    return title_from_slug(topic.slug)


def starter(profile: base.LanguageProfile, level: int):
    starter_code, expected, solution = base.STARTERS[profile.id](level)
    replacements = {
        "выведите строку": "print the required string",
        "выведите строку через console.log": "print the required string with console.log",
        "выведите строку через print": "print the required string with print",
        "выведите строку через println": "print the required string with println",
        "выведите строку через fmt.Println": "print the required string with fmt.Println",
        "выведите строку через echo": "print the required string with echo",
    }
    for ru, en in replacements.items():
        starter_code = starter_code.replace(ru, en)
    return starter_code, expected, solution


def make_question(
    profile: base.LanguageProfile,
    module: base.Module,
    topic: base.Topic,
    level: int,
    rng: random.Random,
    qidx: int,
) -> str:
    output = f"Hi Script #{level}"
    print_call = profile.print_fn.format(output)
    mtitle = module_title(module)
    ttitle = topic_title(topic)
    variant = qidx % 10

    if variant == 0:
        text = f"What does this {profile.name} program output?\n  {print_call}"
        correct = "It prints: " + output
        options = [
            correct,
            "It throws a compile error.",
            "It prints nothing.",
            "It enters an infinite loop.",
        ]
        explanation = (
            f"This is the standard output call in {profile.name}; it prints «{output}»."
        )
    elif variant == 1:
        text = f"Mini-game: Find the bug. A program in «{ttitle}» does not run. What should you check first?"
        correct = "Syntax: brackets, quotes, separators and indentation."
        options = [
            correct,
            "Switch to another programming language.",
            "Delete the whole project.",
            "Ignore the compiler message.",
        ]
        explanation = "Early bugs are often syntax issues: quotes, brackets, indentation and separators."
    elif variant == 2:
        text = f"Mini-game: Fill the missing fragment. Which fragment prints text in {profile.name}?"
        correct = profile.print_fn.format("text")
        options = [correct, "read(text)", "input(text)", "delete text"]
        explanation = f"The standard output pattern in {profile.name} is: {correct}."
    elif variant == 3:
        text = f"Mini-game: Configure the algorithm. What is the best order for «{ttitle}»?"
        correct = "Understand input → split into steps → write code → test it."
        options = [
            correct,
            "Write random code immediately.",
            "Optimize before understanding the task.",
            "Skip testing.",
        ]
        explanation = "Reliable algorithms start with input/output and end with tests."
    elif variant == 4:
        text = f"What is the most useful step after finishing a mission in «{mtitle}»?"
        correct = "Review the solution and try to make it cleaner or shorter."
        options = [
            correct,
            "Never revisit the task.",
            "Memorize only the answer.",
            "Delete all hints from memory.",
        ]
        explanation = (
            "Coding games are most useful when you analyze and improve your solution."
        )
    elif variant == 5:
        text = f"True/False: tests help you find bugs faster in «{ttitle}»."
        correct = "True — tests show where the solution breaks."
        options = [
            correct,
            "False — tests always slow you down.",
            "False — tests are only for designers.",
            "True — but only if you never run them.",
        ]
        explanation = "Tests turn a bug into a concrete reproducible example."
    elif variant == 6:
        text = f"Mini-game: Optimizer. What does it mean to improve a {profile.name} solution?"
        correct = "Make it clearer, safer and, when needed, faster."
        options = [
            correct,
            "Use meaningless variable names.",
            "Hide all errors.",
            "Add more duplicated code.",
        ]
        explanation = (
            "Optimization is about clarity, safety, simplicity and performance."
        )
    elif variant == 7:
        text = f"Which skill does «{ttitle}» train in game format?"
        correct = "Breaking a problem into small testable steps."
        options = [
            correct,
            "Guessing without understanding.",
            "Writing code without running it.",
            "Ignoring task requirements.",
        ]
        explanation = "Small steps are easier to verify and fix."
    elif variant == 8:
        text = "Mini-game: Missing logic. What should you do when ActualOutput differs from ExpectedOutput?"
        correct = "Compare both outputs and find the first difference."
        options = [
            correct,
            "Close the application.",
            "Randomly change the code.",
            "Remove ExpectedOutput.",
        ]
        explanation = "The first difference usually points to the root cause."
    else:
        text = f"What does completing «{ttitle}» prove?"
        correct = "You understood the idea, answered questions and reinforced it with practice."
        options = [
            correct,
            "You only opened the lesson screen.",
            "You skipped quiz and practice.",
            "You never ran an example.",
        ]
        explanation = "A useful lesson combines theory, questions and practice."

    rng.shuffle(options)
    options_xml = "".join(
        f'<Option correct="{"true" if o == correct else "false"}">{xc(o)}</Option>'
        for o in options
    )
    return f'<Question type="multiple_choice"><Text>{xc(text)}</Text><Options>{options_xml}</Options><Explanation>{xc(explanation)}</Explanation></Question>'


def make_practice(
    profile: base.LanguageProfile, module: base.Module, topic: base.Topic, level: int
) -> str:
    starter_code, expected, solution = starter(profile, level)
    mtitle = module_title(module)
    ttitle = topic_title(topic)
    is_game = (
        module.slug.startswith("15_game_")
        or module.slug.startswith("16_game_")
        or module.slug.startswith("17_game_")
        or module.slug.startswith("18_game_")
        or module.slug.startswith("19_game_")
        or module.slug.startswith("20_game_")
    )
    title = f"{ttitle} — task #{level}"
    if is_game:
        description = f"🎮 Mission «{mtitle}»: write {profile.name} code that prints the exact passcode «{expected}». This is a bite-sized coding-game workout with instant feedback."
        hints = [
            f"First make the output exactly «{expected}».",
            f"Standard output in {profile.name}: {profile.print_fn.format('text')}",
            "After passing, try to make your code shorter and cleaner.",
        ]
    else:
        description = f"Write a {profile.name} program that prints the exact string «{expected}». Use the standard output command of the language."
        hints = [
            f"Recall how {profile.name} prints text to the console.",
            f"Use: {profile.print_fn.format('text')}",
            f"Expected string: «{expected}» — no quotes, no period.",
        ]
    return (
        '<Practice xpReward="60" timeLimit="600">'
        + f"<Title>{xc(title)}</Title><Description>{xc(description)}</Description><StarterCode>{xc(starter_code)}</StarterCode><ExpectedOutput>{xc(expected)}</ExpectedOutput><Solution>{xc(solution)}</Solution><Hints>"
        + "".join(f"<Hint>{xc(h)}</Hint>" for h in hints)
        + "</Hints></Practice>"
    )


def make_theory(
    profile: base.LanguageProfile, module: base.Module, topic: base.Topic, level: int
) -> str:
    print_call = profile.print_fn.format(f"Hi Script #{level}")
    mtitle = module_title(module)
    ttitle = topic_title(topic)
    is_game = (
        module.slug.startswith("15_game_")
        or module.slug.startswith("16_game_")
        or module.slug.startswith("17_game_")
        or module.slug.startswith("18_game_")
        or module.slug.startswith("19_game_")
        or module.slug.startswith("20_game_")
    )
    game = ""
    if is_game:
        game = "\nGame mechanic:\n• short daily-workout goal;\n• clear feedback after running code;\n• one micro-mission instead of a long lecture;\n• replay and optimize like in puzzle/coding games.\n"
    return f"# {ttitle} — lesson #{level}\n\nModule: {mtitle}\n\nIn this lesson you continue «{ttitle}» in {profile.name}. Goals:\n• understand the key idea;\n• notice common mistakes and idioms;\n• complete the quiz and the practice task.\n{game}\nExample code ({profile.file_ext}):\n{profile.comment} file: example{profile.file_ext}\n{print_call}\n"


def lesson_xml(profile, module, topic, mod_idx, topic_idx, idx, rng):
    level = mod_idx * 100 + topic_idx * 10 + idx + 1
    lesson_id = base.make_lesson_id(profile, mod_idx, topic_idx, idx)
    title = f"{topic_title(topic)} — lesson {idx + 1}"
    videos = base.YOUTUBE_VIDEOS.get(
        profile.id, [("rfscVS0vtbw", "Programming course")]
    )
    vid_id, vid_title = videos[level % len(videos)]
    questions = "".join(
        make_question(profile, module, topic, level, rng, qi)
        for qi in range(base.QUESTIONS_PER_LESSON)
    )
    return f'<Lesson id="{x(lesson_id)}" title="{x(title)}"><Theory><![CDATA[{make_theory(profile, module, topic, level)}]]></Theory><YouTubeVideo id="{x(vid_id)}" title="{x(vid_title)}"/><Quiz xpReward="80" timeLimit="600">{questions}</Quiz>{make_practice(profile, module, topic, level)}</Lesson>'


def language_xml(profile, seed=1337):
    rng = random.Random(seed + base.stable_lang_seed(profile.id) + 777)
    chapters = []
    for mi, module in enumerate(base.ALL_MODULES):
        lessons = []
        for ti, topic in enumerate(module.topics):
            for li in range(base.LESSONS_PER_TOPIC):
                lessons.append(lesson_xml(profile, module, topic, mi, ti, li, rng))
        chapters.append(
            f'<Chapter id="{x(base.make_chapter_id(profile, mi))}" title="{x("Module " + str(mi) + ". " + module_title(module))}" icon="{x(module.icon)}" xpReward="{100 + mi * 50}">'
            + "".join(lessons)
            + "</Chapter>"
        )
    return (
        f'<?xml version="1.0" encoding="utf-8"?>\n<Language id="{x(profile.id)}" name="{x(profile.name)}" icon="{x(profile.icon)}" color="{x(profile.color)}">'
        + "".join(chapters)
        + "</Language>\n"
    )


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument(
        "--languages",
        default="cpp,python,java,javascript,typescript,swift,kotlin,flutter,go,php",
    )
    ap.add_argument("--output", default="HiScript/Content/en")
    ap.add_argument("--seed", type=int, default=1337)
    args = ap.parse_args()
    out = Path(args.output)
    out.mkdir(parents=True, exist_ok=True)
    for lid in [s.strip() for s in args.languages.split(",") if s.strip()]:
        profile = base.PROFILES[lid]
        target = out / f"lessons_{lid}.xml"
        target.write_text(language_xml(profile, args.seed), encoding="utf-8")
        print(f"+ {target} ({target.stat().st_size / 1024:.1f} KB)")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
