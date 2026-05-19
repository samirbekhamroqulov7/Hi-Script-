#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""Generate localized learning content for the selected supported UI languages.

This generator localizes the learning text by using translated reusable templates
and translated module/topic titles. Code snippets stay in the programming language.
Videos fall back to the curated English programming videos.
"""

from __future__ import annotations

import argparse
import json
import random
import re
import time
import urllib.parse
import urllib.request
from pathlib import Path
from xml.sax.saxutils import escape as xml_escape

import content_gen as base

ROOT = Path(__file__).resolve().parents[1]
TARGETS = {
    "zh-CN": "zh-CN",
    "hi": "hi",
    "es": "es",
    "fr": "fr",
    "ar": "ar",
    "bn": "bn",
    "pt-BR": "pt",
    "ur": "ur",
    "uz": "uz",
    "ky": "ky",
    "kk": "kk",
    "tg": "tg",
    "fa": "fa",
}
EN = {
    "module": "Module",
    "lesson": "lesson",
    "task": "task",
    "theory_tpl": "In this lesson you continue «{topic}» in {lang}. Goals:\n• understand the key idea;\n• notice common mistakes and idioms;\n• complete the quiz and the practice task.",
    "game_mechanic": "Game mechanic:\n• short daily-workout goal;\n• clear feedback after running code;\n• one micro-mission instead of a long lecture;\n• replay and optimize like in puzzle/coding games.",
    "example_code": "Example code",
    "file": "file",
    "q_output": "What does this {lang} program output?\n  {call}",
    "a_prints": "It prints: {out}",
    "a_compile": "It throws a compile error.",
    "a_nothing": "It prints nothing.",
    "a_loop": "It enters an infinite loop.",
    "ex_output": "This is the standard output call in {lang}; it prints «{out}».",
    "q_bug": "Mini-game: Find the bug. A program in «{topic}» does not run. What should you check first?",
    "a_bug": "Syntax: brackets, quotes, separators and indentation.",
    "a_change_lang": "Switch to another programming language.",
    "a_delete": "Delete the whole project.",
    "a_ignore": "Ignore the compiler message.",
    "ex_bug": "Early bugs are often syntax issues: quotes, brackets, indentation and separators.",
    "q_fill": "Mini-game: Fill the missing fragment. Which fragment prints text in {lang}?",
    "ex_fill": "The standard output pattern in {lang} is: {fragment}.",
    "q_algo": "Mini-game: Configure the algorithm. What is the best order for «{topic}»?",
    "a_algo": "Understand input → split into steps → write code → test it.",
    "a_random": "Write random code immediately.",
    "a_opt_first": "Optimize before understanding the task.",
    "a_skip_tests": "Skip testing.",
    "ex_algo": "Reliable algorithms start with input/output and end with tests.",
    "q_review": "What is the most useful step after finishing a mission in «{module}»?",
    "a_review": "Review the solution and try to make it cleaner or shorter.",
    "a_never": "Never revisit the task.",
    "a_memorize": "Memorize only the answer.",
    "a_delete_hints": "Delete all hints from memory.",
    "ex_review": "Coding games are most useful when you analyze and improve your solution.",
    "q_true": "True/False: tests help you find bugs faster in «{topic}».",
    "a_true": "True — tests show where the solution breaks.",
    "a_false_slow": "False — tests always slow you down.",
    "a_false_design": "False — tests are only for designers.",
    "a_true_never": "True — but only if you never run them.",
    "ex_tests": "Tests turn a bug into a concrete reproducible example.",
    "q_opt": "Mini-game: Optimizer. What does it mean to improve a {lang} solution?",
    "a_opt": "Make it clearer, safer and, when needed, faster.",
    "a_bad_names": "Use meaningless variable names.",
    "a_hide": "Hide all errors.",
    "a_dup": "Add more duplicated code.",
    "ex_opt": "Optimization is about clarity, safety, simplicity and performance.",
    "q_skill": "Which skill does «{topic}» train in game format?",
    "a_skill": "Breaking a problem into small testable steps.",
    "a_guess": "Guessing without understanding.",
    "a_no_run": "Writing code without running it.",
    "a_ignore_req": "Ignoring task requirements.",
    "ex_skill": "Small steps are easier to verify and fix.",
    "q_missing": "Mini-game: Missing logic. What should you do when ActualOutput differs from ExpectedOutput?",
    "a_missing": "Compare both outputs and find the first difference.",
    "a_close": "Close the application.",
    "a_random_change": "Randomly change the code.",
    "a_remove_expected": "Remove ExpectedOutput.",
    "ex_missing": "The first difference usually points to the root cause.",
    "q_complete": "What does completing «{topic}» prove?",
    "a_complete": "You understood the idea, answered questions and reinforced it with practice.",
    "a_opened": "You only opened the lesson screen.",
    "a_skipped": "You skipped quiz and practice.",
    "a_never_run": "You never ran an example.",
    "ex_complete": "A useful lesson combines theory, questions and practice.",
    "practice_desc": "Write a {lang} program that prints the exact string «{expected}». Use the standard output command of the language.",
    "game_desc": "🎮 Mission «{module}»: write {lang} code that prints the exact passcode «{expected}». This is a bite-sized coding-game workout with instant feedback.",
    "hint1": "Recall how {lang} prints text to the console.",
    "hint2": "Use: {fragment}",
    "hint3": "Expected string: «{expected}» — no quotes, no period.",
    "game_hint1": "First make the output exactly «{expected}».",
    "game_hint2": "Standard output in {lang}: {fragment}",
    "game_hint3": "After passing, try to make your code shorter and cleaner.",
}
PLACEHOLDER_RE = re.compile(r"\{[^{}]+\}")


def x(s):
    return xml_escape(s, {'"': "&quot;", "'": "&apos;"})


def xc(s):
    return xml_escape(s)


def title_from_slug(slug):
    return slug.replace("_", " ").replace("/", " ").title()


def is_game(module):
    return module.slug.startswith(
        ("15_game_", "16_game_", "17_game_", "18_game_", "19_game_", "20_game_")
    )


def protect(s):
    reps = []

    def repl(m):
        token = f"__P{len(reps)}__"
        reps.append((token, m.group(0)))
        return token

    return PLACEHOLDER_RE.sub(repl, s), reps


def unprotect(s, reps):
    for token, val in reps:
        s = s.replace(token, val).replace(token.lower(), val)
    return s


def google_translate_many(values, tl):
    out = []
    delim = "\n<<<HISCRIPT_SPLIT>>>\n"
    for i in range(0, len(values), 35):
        chunk = values[i : i + 35]
        prot = []
        reps = []
        for v in chunk:
            p, r = protect(v)
            prot.append(p)
            reps.append(r)
        try:
            q = urllib.parse.urlencode(
                {
                    "client": "gtx",
                    "sl": "en",
                    "tl": tl,
                    "dt": "t",
                    "q": delim.join(prot),
                }
            )
            raw = (
                urllib.request.urlopen(
                    "https://translate.googleapis.com/translate_a/single?" + q,
                    timeout=30,
                )
                .read()
                .decode("utf-8")
            )
            arr = json.loads(raw)
            translated = "".join(part[0] for part in arr[0] if part and part[0])
            parts = re.split(r"\s*<<<\s*HISCRIPT_SPLIT\s*>>>\s*", translated)
            if len(parts) != len(chunk):
                parts = chunk
            out.extend([unprotect(p.strip(), r) for p, r in zip(parts, reps)])
        except Exception:
            out.extend(chunk)
        time.sleep(0.08)
    return out


def locale_pack(code, tl):
    cache_path = ROOT / "Tools" / "translation_cache_content.json"
    cache = (
        json.loads(cache_path.read_text(encoding="utf-8"))
        if cache_path.exists()
        else {}
    )
    values = list(EN.values())
    names = []
    for m in base.ALL_MODULES:
        names.append(
            title_from_slug(
                m.slug[3:] if len(m.slug) > 3 and m.slug[2] == "_" else m.slug
            )
        )
        for t in m.topics:
            names.append(title_from_slug(t.slug))
    needed = values + names
    missing = [v for v in needed if f"{code}:{v}" not in cache]
    if missing:
        translated = google_translate_many(missing, tl)
        for src, tr in zip(missing, translated):
            cache[f"{code}:{src}"] = tr
        cache_path.write_text(
            json.dumps(cache, ensure_ascii=False, indent=2), encoding="utf-8"
        )
    labels = {k: cache.get(f"{code}:{v}", v) for k, v in EN.items()}
    return labels, cache


def tr_title(cache, code, slug):
    src = title_from_slug(slug[3:] if len(slug) > 3 and slug[2] == "_" else slug)
    return cache.get(f"{code}:{src}", src)


def starter(profile, level, labels):
    starter_code, expected, solution = base.STARTERS[profile.id](level)
    starter_code = starter_code.replace(
        "выведите строку через console.log", labels["hint1"].format(lang=profile.name)
    )
    starter_code = starter_code.replace(
        "выведите строку через print", labels["hint1"].format(lang=profile.name)
    )
    starter_code = starter_code.replace(
        "выведите строку через println", labels["hint1"].format(lang=profile.name)
    )
    starter_code = starter_code.replace(
        "выведите строку через fmt.Println", labels["hint1"].format(lang=profile.name)
    )
    starter_code = starter_code.replace(
        "выведите строку через echo", labels["hint1"].format(lang=profile.name)
    )
    starter_code = starter_code.replace(
        "выведите строку", labels["hint1"].format(lang=profile.name)
    )
    return starter_code, expected, solution


def question(profile, module, topic, level, rng, qi, labels, mt, tt):
    out = f"Hi Script #{level}"
    call = profile.print_fn.format(out)
    v = qi % 10
    cases = [
        (
            labels["q_output"].format(lang=profile.name, call=call),
            labels["a_prints"].format(out=out),
            [labels["a_compile"], labels["a_nothing"], labels["a_loop"]],
            labels["ex_output"].format(lang=profile.name, out=out),
        ),
        (
            labels["q_bug"].format(topic=tt),
            labels["a_bug"],
            [labels["a_change_lang"], labels["a_delete"], labels["a_ignore"]],
            labels["ex_bug"],
        ),
        (
            labels["q_fill"].format(lang=profile.name),
            profile.print_fn.format("text"),
            ["read(text)", "input(text)", "delete text"],
            labels["ex_fill"].format(
                lang=profile.name, fragment=profile.print_fn.format("text")
            ),
        ),
        (
            labels["q_algo"].format(topic=tt),
            labels["a_algo"],
            [labels["a_random"], labels["a_opt_first"], labels["a_skip_tests"]],
            labels["ex_algo"],
        ),
        (
            labels["q_review"].format(module=mt),
            labels["a_review"],
            [labels["a_never"], labels["a_memorize"], labels["a_delete_hints"]],
            labels["ex_review"],
        ),
        (
            labels["q_true"].format(topic=tt),
            labels["a_true"],
            [labels["a_false_slow"], labels["a_false_design"], labels["a_true_never"]],
            labels["ex_tests"],
        ),
        (
            labels["q_opt"].format(lang=profile.name),
            labels["a_opt"],
            [labels["a_bad_names"], labels["a_hide"], labels["a_dup"]],
            labels["ex_opt"],
        ),
        (
            labels["q_skill"].format(topic=tt),
            labels["a_skill"],
            [labels["a_guess"], labels["a_no_run"], labels["a_ignore_req"]],
            labels["ex_skill"],
        ),
        (
            labels["q_missing"],
            labels["a_missing"],
            [labels["a_close"], labels["a_random_change"], labels["a_remove_expected"]],
            labels["ex_missing"],
        ),
        (
            labels["q_complete"].format(topic=tt),
            labels["a_complete"],
            [labels["a_opened"], labels["a_skipped"], labels["a_never_run"]],
            labels["ex_complete"],
        ),
    ]
    text, correct, wrong, ex = cases[v]
    opts = [correct] + wrong
    rng.shuffle(opts)
    return (
        '<Question type="multiple_choice"><Text>'
        + xc(text)
        + "</Text><Options>"
        + "".join(
            f'<Option correct="{"true" if o == correct else "false"}">{xc(o)}</Option>'
            for o in opts
        )
        + "</Options><Explanation>"
        + xc(ex)
        + "</Explanation></Question>"
    )


def lesson_xml(profile, module, topic, mi, ti, li, rng, labels, cache, code):
    level = mi * 100 + ti * 10 + li + 1
    mt = tr_title(cache, code, module.slug)
    tt = tr_title(cache, code, topic.slug)
    sid = base.make_lesson_id(profile, mi, ti, li)
    videos = base.YOUTUBE_VIDEOS.get(
        profile.id, [("rfscVS0vtbw", "Programming course")]
    )
    vid, vt = videos[level % len(videos)]
    starter_code, expected, solution = starter(profile, level, labels)
    game = labels["game_mechanic"] if is_game(module) else ""
    theory = (
        f"# {tt} — {labels['lesson']} #{level}\n\n{labels['module']}: {mt}\n\n"
        + labels["theory_tpl"].format(topic=tt, lang=profile.name)
        + "\n"
        + game
        + f"\n{labels['example_code']} ({profile.file_ext}):\n{profile.comment} {labels['file']}: example{profile.file_ext}\n{profile.print_fn.format('Hi Script #' + str(level))}\n"
    )
    questions = "".join(
        question(profile, module, topic, level, rng, qi, labels, mt, tt)
        for qi in range(base.QUESTIONS_PER_LESSON)
    )
    if is_game(module):
        desc = labels["game_desc"].format(
            module=mt, lang=profile.name, expected=expected
        )
        hints = [
            labels["game_hint1"].format(expected=expected),
            labels["game_hint2"].format(
                lang=profile.name, fragment=profile.print_fn.format("text")
            ),
            labels["game_hint3"],
        ]
    else:
        desc = labels["practice_desc"].format(lang=profile.name, expected=expected)
        hints = [
            labels["hint1"].format(lang=profile.name),
            labels["hint2"].format(fragment=profile.print_fn.format("text")),
            labels["hint3"].format(expected=expected),
        ]
    prac = (
        f'<Practice xpReward="60" timeLimit="600"><Title>{xc(tt + " — " + labels["task"] + " #" + str(level))}</Title><Description>{xc(desc)}</Description><StarterCode>{xc(starter_code)}</StarterCode><ExpectedOutput>{xc(expected)}</ExpectedOutput><Solution>{xc(solution)}</Solution><Hints>'
        + "".join(f"<Hint>{xc(h)}</Hint>" for h in hints)
        + "</Hints></Practice>"
    )
    return f'<Lesson id="{x(sid)}" title="{x(tt + " — " + labels["lesson"] + " " + str(li + 1))}"><Theory><![CDATA[{theory}]]></Theory><YouTubeVideo id="{x(vid)}" title="{x(vt)}"/><Quiz xpReward="80" timeLimit="600">{questions}</Quiz>{prac}</Lesson>'


def generate_locale(code, tl, outroot, seed=1337):
    labels, cache = locale_pack(code, tl)
    outdir = Path(outroot) / code
    outdir.mkdir(parents=True, exist_ok=True)
    for lid, profile in base.PROFILES.items():
        rng = random.Random(
            seed + base.stable_lang_seed(profile.id) + hash(code) % 9999
        )
        chapters = []
        for mi, module in enumerate(base.ALL_MODULES):
            mt = tr_title(cache, code, module.slug)
            lessons = []
            for ti, topic in enumerate(module.topics):
                for li in range(base.LESSONS_PER_TOPIC):
                    lessons.append(
                        lesson_xml(
                            profile, module, topic, mi, ti, li, rng, labels, cache, code
                        )
                    )
            chapters.append(
                f'<Chapter id="{x(base.make_chapter_id(profile, mi))}" title="{x(labels["module"] + " " + str(mi) + ". " + mt)}" icon="{x(module.icon)}" xpReward="{100 + mi * 50}">'
                + "".join(lessons)
                + "</Chapter>"
            )
        xml = (
            f'<?xml version="1.0" encoding="utf-8"?>\n<Language id="{x(profile.id)}" name="{x(profile.name)}" icon="{x(profile.icon)}" color="{x(profile.color)}">'
            + "".join(chapters)
            + "</Language>\n"
        )
        (outdir / f"lessons_{lid}.xml").write_text(xml, encoding="utf-8")
    print(code, "done")


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--codes", default=",".join(TARGETS))
    ap.add_argument("--output", default="HiScript/Content")
    args = ap.parse_args()
    for code in [c.strip() for c in args.codes.split(",") if c.strip()]:
        generate_locale(code, TARGETS[code], args.output)


if __name__ == "__main__":
    main()
