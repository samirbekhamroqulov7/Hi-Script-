#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
quiz_engine.py — Generates diverse quiz questions from topic-specific templates.
Types: multiple_choice, true_false, code_output, find_error, fill_blank
"""
import random, hashlib

def seed_for(lang, ch, ls, q):
    """Deterministic seed so output is reproducible."""
    s = f"{lang}_{ch}_{ls}_{q}"
    return int(hashlib.md5(s.encode()).hexdigest()[:8], 16)

def mc(text, correct, wrong, explanation, code=None):
    """Build a multiple_choice question dict."""
    opts = [{"text": correct, "correct": True}]
    for w in wrong[:3]:
        opts.append({"text": w, "correct": False})
    random.shuffle(opts)
    q = {"type": "multiple_choice", "text": text, "options": opts, "explanation": explanation}
    if code:
        q["type"] = "code_output"
        q["code"] = code
    return q

def tf(text, answer_true, explanation):
    """Build a true_false question."""
    opts = [
        {"text": "Верно", "correct": answer_true},
        {"text": "Неверно", "correct": not answer_true},
    ]
    return {"type": "true_false", "text": text, "options": opts, "explanation": explanation}

def fb(text, answer, explanation):
    """Build a fill_blank question."""
    return {"type": "fill_blank", "text": text, "answer": answer, "explanation": explanation}

def fe(text, code, correct, wrong, explanation):
    """Build a find_error question."""
    opts = [{"text": correct, "correct": True}]
    for w in wrong[:3]:
        opts.append({"text": w, "correct": False})
    random.shuffle(opts)
    return {"type": "find_error", "text": text, "code": code, "options": opts, "explanation": explanation}

def co(text, code, correct, wrong, explanation):
    """Build a code_output question."""
    opts = [{"text": correct, "correct": True}]
    for w in wrong[:3]:
        opts.append({"text": w, "correct": False})
    random.shuffle(opts)
    return {"type": "code_output", "text": text, "code": code, "options": opts, "explanation": explanation}
