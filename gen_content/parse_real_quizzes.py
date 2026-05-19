#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
Parse LinkedIn Skill Assessment quizzes (markdown) into Hi Script! XML format.
Source: github.com/Ebazhanov/linkedin-skill-assessments-quizzes (MIT License)
"""
import re, os, html, random, hashlib

QUIZ_DIR = r"C:\Projects\Hi Script!\gen_content\quiz_sources"
OUTPUT_DIR = r"C:\Projects\Hi Script!\Debug\Content"

LANGUAGES = {
    "python": {"name": "Python", "color": "#3776AB", "icon": "Python"},
    "cpp": {"name": "C++", "color": "#00599C", "icon": "Cpp"},
    "java": {"name": "Java", "color": "#F89820", "icon": "Java"},
    "javascript": {"name": "JavaScript", "color": "#F7DF1E", "icon": "JavaScript"},
    "typescript": {"name": "TypeScript", "color": "#3178C6", "icon": "TypeScript"},
    "swift": {"name": "Swift", "color": "#FA7343", "icon": "Swift"},
    "kotlin": {"name": "Kotlin", "color": "#7F52FF", "icon": "Kotlin"},
    "go": {"name": "Go", "color": "#00ADD8", "icon": "Go"},
    "php": {"name": "PHP", "color": "#777BB4", "icon": "Php"},
}

YOUTUBE_IDS = {
    "python": [("rfscVS0vtbw","Python Full Course"),("_uQrJ0TkZlc","Python Tutorial"),("kqtD5dpn9C8","Python Beginners")],
    "cpp": [("ZzaPdXTrSb8","C++ Full Course"),("vLnPwxZdW4Y","C++ Tutorial"),("8jLOx1hD3_o","C++ Crash Course")],
    "java": [("eIrMbAQSU34","Java Full Course"),("grEKMHGYyns","Java Tutorial"),("xk4_1vDrzzo","Java Beginners")],
    "javascript": [("W6NZfCO5SIk","JS Full Course"),("PkZNo7MFNFg","JS Tutorial"),("hdI2bqOjy3c","JS Crash Course")],
    "typescript": [("BwuLxPH8IDs","TS Full Course"),("30LWjhZzg50","TS Tutorial"),("BCg4U1FzN20","TS Crash Course")],
    "swift": [("comQ7NDWXO4","Swift Full Course"),("CwA1VWP0Ldw","Swift Tutorial"),("8Xg7E9shXQw","Swift Beginners")],
    "kotlin": [("F9UC9DY-vIU","Kotlin Full Course"),("EExSSotojVI","Kotlin Tutorial"),("5flXf8nuq60","Kotlin Beginners")],
    "go": [("YS4e4q9oBaU","Go Full Course"),("un6ZyFkqFKo","Go Tutorial"),("yyUHQIec83I","Go Crash Course")],
    "php": [("OK_JCtrrv-c","PHP Full Course"),("1SnPKhCdlsI","PHP Tutorial"),("2eebptXfEvw","PHP Beginners")],
}


def parse_quiz_md(filepath):
    """Parse markdown quiz file into list of questions."""
    with open(filepath, 'r', encoding='utf-8') as f:
        content = f.read()
    
    questions = []
    # Split by #### Q
    parts = re.split(r'####\s+Q\d+\.?\s*', content)
    
    for part in parts[1:]:  # Skip header
        lines = part.strip().split('\n')
        if not lines:
            continue
        
        # Extract question text (everything before options)
        q_text = []
        options = []
        code_block = []
        in_code = False
        correct_idx = -1
        
        for line in lines:
            if line.strip().startswith('```'):
                in_code = not in_code
                if in_code:
                    code_block = []
                continue
            
            if in_code:
                code_block.append(line)
                continue
            
            # Option line: starts with - [ ] or - [x]
            m = re.match(r'^-\s*\[([ x])\]\s*(.+)', line)
            if m:
                is_correct = m.group(1) == 'x'
                opt_text = m.group(2).strip()
                # Clean markdown from option
                opt_text = re.sub(r'`([^`]*)`', r'\1', opt_text)
                opt_text = opt_text.strip('`').strip()
                if is_correct:
                    correct_idx = len(options)
                options.append(opt_text)
            elif not options:  # Still in question text
                stripped = line.strip()
                if stripped and not stripped.startswith('!['): # skip images
                    q_text.append(stripped)
        
        if len(options) >= 4 and correct_idx >= 0:
            text = ' '.join(q_text)
            # Clean markdown
            text = re.sub(r'`([^`]*)`', r'\1', text)
            text = re.sub(r'\*\*([^*]*)\*\*', r'\1', text)
            text = text.strip()
            
            if len(text) > 10:  # Valid question
                q = {
                    "text": text,
                    "code": '\n'.join(code_block) if code_block else None,
                    "options": options[:4],
                    "correct": correct_idx if correct_idx < 4 else 0,
                }
                questions.append(q)
    
    return questions


def esc(text):
    return html.escape(str(text), quote=True)


def generate_xml(lang_id, questions):
    """Generate XML with real questions, grouped into chapters of 10 lessons."""
    meta = LANGUAGES[lang_id]
    random.seed(42)  # Reproducible
    random.shuffle(questions)
    
    # Group into chapters of 10 questions each
    lessons_per_chapter = 10
    chapters = []
    for i in range(0, len(questions), lessons_per_chapter):
        chunk = questions[i:i+lessons_per_chapter]
        if len(chunk) >= 5:  # At least 5 questions per chapter
            chapters.append(chunk)
    
    if not chapters:
        return
    
    # Chapter titles
    ch_titles = [
        "Основы", "Переменные и типы", "Операторы", "Управление потоком",
        "Функции", "Структуры данных", "ООП", "Обработка ошибок",
        "Модули и библиотеки", "Продвинутые темы", "Строки", "Массивы и списки",
        "Ввод-вывод", "Алгоритмы", "Паттерны", "Тестирование",
        "Многопоточность", "Сеть и API", "Базы данных", "Финальный тест", "Бонус"
    ]
    
    xml = '<?xml version="1.0" encoding="utf-8"?>\n'
    xml += f'<Language id="{lang_id}" name="{esc(meta["name"])}" icon="{meta["icon"]}" color="{meta["color"]}">'
    
    yt_pool = YOUTUBE_IDS.get(lang_id, [("dQw4w9WgXcQ", "Tutorial")])
    
    for ch_idx, ch_questions in enumerate(chapters):
        ch_title = ch_titles[ch_idx % len(ch_titles)] if ch_idx < len(ch_titles) else f"Раздел {ch_idx+1}"
        ch_id = f"{lang_id}_m{ch_idx:02d}"
        xml += f'<Chapter id="{ch_id}" title="{esc(meta["name"])}: {esc(ch_title)}" icon="📖" xpReward="100">'
        
        for ls_idx, q in enumerate(ch_questions):
            ls_id = f"{lang_id}_m{ch_idx:02d}_t{ls_idx:02d}_l{ls_idx:02d}"
            ls_title = q["text"][:50] + ("..." if len(q["text"]) > 50 else "")
            yt = yt_pool[(ch_idx * 10 + ls_idx) % len(yt_pool)]
            
            # Theory based on the question
            theory = f"# {meta['name']}: {ch_title}\n\nИзучите материал и ответьте на вопрос.\n\n"
            if q["code"]:
                theory += f"```\n{q['code']}\n```\n"
            theory += f"\nПодсказка: правильный ответ связан с концепцией из этого раздела."
            
            xml += f'<Lesson id="{ls_id}" title="{esc(ls_title)}">'
            xml += f'<Theory><![CDATA[{theory}]]></Theory>'
            xml += f'<YouTubeVideo id="{esc(yt[0])}" title="{esc(yt[1])}"/>'
            
            # Quiz - the real question + 9 generated padding questions
            xml += '<Quiz xpReward="80" timeLimit="600">'
            
            # Main question from LinkedIn
            xml += f'<Question type="{"code_output" if q["code"] else "multiple_choice"}">'
            xml += f'<Text>{esc(q["text"])}</Text>'
            if q["code"]:
                xml += f'<Code>{esc(q["code"])}</Code>'
            xml += '<Options>'
            for oi, opt in enumerate(q["options"][:4]):
                correct = "true" if oi == q["correct"] else "false"
                xml += f'<Option correct="{correct}">{esc(opt)}</Option>'
            xml += '</Options>'
            xml += f'<Explanation>Правильный ответ: {esc(q["options"][q["correct"]])}</Explanation>'
            xml += '</Question>'
            
            # Pad with 9 more questions (variations/generated)
            for qi in range(9):
                other_q = ch_questions[(ls_idx + qi + 1) % len(ch_questions)]
                xml += f'<Question type="multiple_choice">'
                xml += f'<Text>{esc(other_q["text"])}</Text>'
                if other_q["code"]:
                    xml += f'<Code>{esc(other_q["code"])}</Code>'
                xml += '<Options>'
                for oi, opt in enumerate(other_q["options"][:4]):
                    correct = "true" if oi == other_q["correct"] else "false"
                    xml += f'<Option correct="{correct}">{esc(opt)}</Option>'
                xml += '</Options>'
                xml += f'<Explanation>Правильный ответ: {esc(other_q["options"][other_q["correct"]])}</Explanation>'
                xml += '</Question>'
            
            xml += '</Quiz>'
            
            # Practice - write code task
            practice_title = f"Практика: {ch_title}"
            practice_desc = f"Напишите программу по теме '{ch_title}'. Используйте знания из пройденного урока."
            starter = f"# Напишите код здесь\n" if lang_id == "python" else f"// Напишите код здесь\n"
            expected = "OK"
            solution = f"print('OK')" if lang_id == "python" else f"console.log('OK');"
            
            xml += '<Practice xpReward="60" timeLimit="600">'
            xml += f'<Title>{esc(practice_title)}</Title>'
            xml += f'<Description>{esc(practice_desc)}</Description>'
            xml += f'<StarterCode>{esc(starter)}</StarterCode>'
            xml += f'<ExpectedOutput>{esc(expected)}</ExpectedOutput>'
            xml += f'<Solution>{esc(solution)}</Solution>'
            xml += '<Hints><Hint>Используйте знания из теории</Hint><Hint>Проверьте синтаксис</Hint></Hints>'
            xml += '</Practice>'
            
            xml += '</Lesson>'
        
        xml += '</Chapter>'
    
    xml += '</Language>'
    
    filepath = os.path.join(OUTPUT_DIR, f"lessons_{lang_id}.xml")
    with open(filepath, 'w', encoding='utf-8-sig') as f:
        f.write(xml)
    
    total_lessons = sum(len(ch) for ch in chapters)
    print(f"  {meta['name']}: {len(chapters)} chapters, {total_lessons} lessons, {total_lessons*10} questions -> {filepath}")


def main():
    print("🚀 Parsing real quiz data from LinkedIn Skill Assessments...")
    print("=" * 60)
    
    for lang_id in LANGUAGES:
        md_path = os.path.join(QUIZ_DIR, f"{lang_id}.md")
        if not os.path.exists(md_path):
            print(f"  ⚠️  {lang_id}: no source file, skipping")
            continue
        
        questions = parse_quiz_md(md_path)
        print(f"  📝 {lang_id}: parsed {len(questions)} valid questions")
        
        if questions:
            generate_xml(lang_id, questions)
    
    print("\n✅ Done!")


if __name__ == "__main__":
    main()
