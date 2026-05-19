#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
Hi Script! — Full Content Generator v2
Generates unique, topic-specific lessons for all 10 languages.
Each language: 21 chapters × 100 lessons = 2100 lessons.
Question types: multiple_choice, true_false, fill_blank, code_output, find_error
"""
import os, sys, html, importlib

OUTPUT_DIR = r"C:\Projects\Hi Script!\Debug\Content"

LANGUAGES = {
    "python": {"name": "Python", "color": "#3776AB", "icon": "Python", "ext": "py"},
    "cpp": {"name": "C++", "color": "#00599C", "icon": "Cpp", "ext": "cpp"},
    "java": {"name": "Java", "color": "#F89820", "icon": "Java", "ext": "java"},
    "javascript": {"name": "JavaScript", "color": "#F7DF1E", "icon": "JavaScript", "ext": "js"},
    "typescript": {"name": "TypeScript", "color": "#3178C6", "icon": "TypeScript", "ext": "ts"},
    "swift": {"name": "Swift", "color": "#FA7343", "icon": "Swift", "ext": "swift"},
    "kotlin": {"name": "Kotlin", "color": "#7F52FF", "icon": "Kotlin", "ext": "kt"},
    "flutter": {"name": "Flutter/Dart", "color": "#02569B", "icon": "Flutter", "ext": "dart"},
    "go": {"name": "Go", "color": "#00ADD8", "icon": "Go", "ext": "go"},
    "php": {"name": "PHP", "color": "#777BB4", "icon": "Php", "ext": "php"},
}

def esc(text):
    return html.escape(str(text), quote=True)

def cdata(text):
    return f"<![CDATA[{text}]]>"

def gen_lesson_xml(lang_id, ch_idx, ls_idx, lesson):
    lid = f"{lang_id}_m{ch_idx:02d}_t{ls_idx:02d}_l{ls_idx:02d}"
    title = esc(lesson["title"])
    num = ch_idx * 100 + ls_idx + 1
    
    x = f'<Lesson id="{lid}" title="{title} — урок {num}">'
    x += f"<Theory>{cdata(lesson['theory'])}</Theory>"
    
    yt = lesson.get("youtube", {"id": "dQw4w9WgXcQ", "title": "Programming"})
    x += f'<YouTubeVideo id="{esc(yt["id"])}" title="{esc(yt["title"])}"/>'
    
    x += '<Quiz xpReward="80" timeLimit="600">'
    for q in lesson["quiz"]:
        qt = q.get("type", "multiple_choice")
        x += f'<Question type="{qt}"><Text>{esc(q["text"])}</Text>'
        if qt in ("multiple_choice", "true_false", "code_output", "find_error"):
            if "code" in q:
                x += f'<Code>{esc(q["code"])}</Code>'
            x += "<Options>"
            for o in q["options"]:
                c = "true" if o.get("correct") else "false"
                x += f'<Option correct="{c}">{esc(o["text"])}</Option>'
            x += "</Options>"
        elif qt == "fill_blank":
            x += f'<Answer>{esc(q["answer"])}</Answer>'
        x += f'<Explanation>{esc(q["explanation"])}</Explanation></Question>'
    x += "</Quiz>"
    
    p = lesson["practice"]
    x += '<Practice xpReward="60" timeLimit="600">'
    x += f'<Title>{esc(p["title"])}</Title>'
    x += f'<Description>{esc(p["description"])}</Description>'
    x += f'<StarterCode>{esc(p["starter"])}</StarterCode>'
    x += f'<ExpectedOutput>{esc(p["expected"])}</ExpectedOutput>'
    x += f'<Solution>{esc(p["solution"])}</Solution><Hints>'
    for h in p.get("hints", []):
        x += f"<Hint>{esc(h)}</Hint>"
    x += "</Hints></Practice></Lesson>"
    return x

def generate_language(lang_id):
    meta = LANGUAGES[lang_id]
    mod = importlib.import_module(f"lang_{lang_id}")
    data = mod.get_data()
    
    xml = '<?xml version="1.0" encoding="utf-8"?>\n'
    xml += f'<Language id="{lang_id}" name="{esc(meta["name"])}" icon="{meta["icon"]}" color="{meta["color"]}">'
    
    for ci, ch in enumerate(data):
        cid = f"{lang_id}_m{ci:02d}"
        xml += f'<Chapter id="{cid}" title="{esc(ch["title"])}" icon="{ch["icon"]}" xpReward="100">'
        for li, lesson in enumerate(ch["lessons"]):
            xml += gen_lesson_xml(lang_id, ci, li, lesson)
        xml += "</Chapter>"
    xml += "</Language>"
    
    path = os.path.join(OUTPUT_DIR, f"lessons_{lang_id}.xml")
    os.makedirs(OUTPUT_DIR, exist_ok=True)
    with open(path, "w", encoding="utf-8-sig") as f:
        f.write(xml)
    
    total = sum(len(ch["lessons"]) for ch in data)
    print(f"  ✅ {meta['name']}: {len(data)} chapters, {total} lessons -> {path}")

def main():
    sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
    print("🚀 Hi Script! Content Generator v2")
    print("=" * 50)
    
    targets = sys.argv[1:] if len(sys.argv) > 1 else list(LANGUAGES.keys())
    for lang_id in targets:
        if lang_id in LANGUAGES:
            print(f"\n📝 {LANGUAGES[lang_id]['name']}...")
            generate_language(lang_id)
    print("\n✅ Готово!")

if __name__ == "__main__":
    main()
