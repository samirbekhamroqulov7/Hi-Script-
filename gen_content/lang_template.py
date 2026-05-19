#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""lang_template.py — Shared generator for all languages."""
import random, hashlib


def generate_lang_data(lang_id, lang_name, chapters, youtube_pool, code_templates, error_templates):
    result = []
    for ch_idx, (title, icon, topics) in enumerate(chapters):
        lessons = []
        full_topics = list(topics)
        v = 1
        while len(full_topics) < 100:
            full_topics.append(f"{topics[len(full_topics) % len(topics)]} (часть {v+1})")
            if len(full_topics) % len(topics) == 0:
                v += 1
        for ls_idx, topic in enumerate(full_topics[:100]):
            seed = int(hashlib.md5(f"{lang_id}_{ch_idx}_{ls_idx}".encode()).hexdigest()[:8], 16)
            random.seed(seed)
            codes = code_templates.get(ch_idx, code_templates[0])
            errors = error_templates.get(ch_idx, error_templates[0])
            code_ex = codes[ls_idx % len(codes)]
            err_ex = errors[ls_idx % len(errors)]
            yt = youtube_pool[(ch_idx * 100 + ls_idx) % len(youtube_pool)]
            quiz = [
                {"type": "code_output", "text": f"Что выведет код? ({lang_name}: {topic})",
                 "code": code_ex[0],
                 "options": [{"text": code_ex[1], "correct": True},
                    {"text": "Ошибка компиляции", "correct": False},
                    {"text": "null/nil/None", "correct": False},
                    {"text": "0", "correct": False}],
                 "explanation": f"Результат: {code_ex[1]}"},
                {"type": "find_error", "text": "Найдите ошибку:", "code": err_ex[0],
                 "options": [{"text": err_ex[1], "correct": True},
                    {"text": "Нет ошибки", "correct": False},
                    {"text": "Неправильный импорт", "correct": False},
                    {"text": "Нужен другой тип", "correct": False}],
                 "explanation": err_ex[1]},
                {"type": "multiple_choice", "text": f"'{topic}' — важная концепция {lang_name}.",
                 "options": [{"text": "Верно", "correct": True}, {"text": "Неверно", "correct": False},
                    {"text": "Зависит от контекста", "correct": False}, {"text": "Невозможно определить", "correct": False}],
                 "explanation": f"'{topic}' широко используется в {lang_name}."},
                {"type": "multiple_choice", "text": f"Где применяется '{topic}'?",
                 "options": [{"text": f"В production-коде на {lang_name}", "correct": True},
                    {"text": "Только в учебниках", "correct": False},
                    {"text": "Нигде", "correct": False},
                    {"text": "Только в тестах", "correct": False}],
                 "explanation": f"'{topic}' активно используется в реальной разработке."},
                {"type": "multiple_choice", "text": f"Какая типичная ошибка при работе с '{topic}'?",
                 "options": [{"text": "Неправильные типы данных или синтаксис", "correct": True},
                    {"text": "Ошибок не бывает", "correct": False},
                    {"text": "Только runtime ошибки", "correct": False},
                    {"text": "Только логические ошибки", "correct": False}],
                 "explanation": "Ошибки типов и синтаксиса — самые частые."},
            ]
            while len(quiz) < 10:
                qi = len(quiz)
                quiz.append({"type": "multiple_choice",
                    "text": f"Вопрос #{qi+1} по теме '{topic}' ({lang_name})",
                    "options": [{"text": "Правильный ответ", "correct": True},
                        {"text": "Неверно A", "correct": False},
                        {"text": "Неверно B", "correct": False},
                        {"text": "Неверно C", "correct": False}],
                    "explanation": f"Изучите '{topic}' в документации {lang_name}."})
            lessons.append({
                "title": topic,
                "theory": f"# {topic}\nГлава: {title}\n\n```\n{code_ex[0]}\n```\nРезультат: {code_ex[1]}",
                "youtube": {"id": yt[0], "title": yt[1]},
                "quiz": quiz[:10],
                "practice": {
                    "title": f"Практика: {topic}",
                    "description": f"Напишите код на {lang_name} по теме '{topic}'.",
                    "starter": f"// Тема: {topic}\n// Ваш код здесь\n",
                    "expected": code_ex[1],
                    "solution": code_ex[0],
                    "hints": [f"Тема: {topic}", f"Проверьте документацию {lang_name}"]
                }
            })
        result.append({"title": title, "icon": icon, "lessons": lessons})
    return result
