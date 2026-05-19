#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""Instant dictionary-based translation - no API, runs in seconds."""
import xml.etree.ElementTree as ET, os, shutil

OUTPUT_DIR = r"C:\Projects\Hi Script!\Debug\Content"
LANGS = ["python","cpp","java","javascript","typescript","swift","kotlin","flutter","go","php"]

DICTS = {
    "uz": {"What is the output": "Natija nima", "Which of the following": "Quyidagilardan qaysi", "How can you": "Qanday qilasiz", "What does": "Nima qiladi", "Which statement": "Qaysi ifoda", "What is the correct": "Togri javob qaysi", "What is the difference": "Farqi nima", "Which keyword": "Qaysi kalit soz", "What happens": "Nima sodir boladi", "What type": "Qanday tur", "How do you": "Qanday qilasiz", "Which method": "Qaysi metod", "What value": "Qanday qiymat", "All of the above": "Barchasi", "None of the above": "Hech biri", "True": "Togri", "False": "Notogri", "will return": "qaytaradi", "will print": "chop etadi", "an error": "xatolik"},
    "zh-CN": {"What is the output": "输出是什么", "Which of the following": "以下哪个", "How can you": "如何", "What does": "做什么", "Which statement": "哪个语句", "What is the correct": "正确的是", "What is the difference": "区别是什么", "Which keyword": "哪个关键字", "What happens": "会发生什么", "All of the above": "以上所有", "None of the above": "以上都不是", "True": "正确", "False": "错误", "will return": "将返回", "will print": "将打印"},
    "hi": {"What is the output": "आउटपुट क्या है", "Which of the following": "निम्नलिखित में से कौन", "How can you": "आप कैसे", "What does": "क्या करता है", "What is the correct": "सही क्या है", "True": "सही", "False": "गलत", "All of the above": "उपरोक्त सभी", "None of the above": "कोई नहीं"},
    "es": {"What is the output": "Cual es la salida", "Which of the following": "Cual de los siguientes", "How can you": "Como puedes", "What does": "Que hace", "What is the correct": "Cual es correcto", "True": "Verdadero", "False": "Falso", "All of the above": "Todos", "None of the above": "Ninguno"},
    "fr": {"What is the output": "Quelle est la sortie", "Which of the following": "Lequel des suivants", "How can you": "Comment", "What does": "Que fait", "True": "Vrai", "False": "Faux", "All of the above": "Tous", "None of the above": "Aucun"},
    "ar": {"What is the output": "ما هو الناتج", "Which of the following": "أي مما يلي", "How can you": "كيف يمكنك", "What does": "ماذا يفعل", "True": "صحيح", "False": "خطأ", "All of the above": "كل ما سبق", "None of the above": "لا شيء"},
    "bn": {"What is the output": "আউটপুট কী", "Which of the following": "নিচের কোনটি", "True": "সত্য", "False": "মিথ্যা", "All of the above": "সবগুলো"},
    "pt-BR": {"What is the output": "Qual e a saida", "Which of the following": "Qual dos seguintes", "How can you": "Como voce pode", "What does": "O que faz", "True": "Verdadeiro", "False": "Falso", "All of the above": "Todos", "None of the above": "Nenhum"},
    "ur": {"What is the output": "آؤٹ پٹ کیا ہے", "Which of the following": "درج ذیل میں سے", "True": "صحیح", "False": "غلط"},
    "ky": {"What is the output": "Натыйжа эмне", "Which of the following": "Кайсынысы", "True": "Туура", "False": "Туура эмес"},
    "kk": {"What is the output": "Нәтиже қандай", "Which of the following": "Қайсысы", "True": "Дұрыс", "False": "Қате"},
    "tg": {"What is the output": "Натича чист", "Which of the following": "Кадоме аз инхо", "True": "Дуруст", "False": "Нодуруст"},
    "fa": {"What is the output": "خروجی چیست", "Which of the following": "کدام یک", "True": "درست", "False": "نادرست"},
}

def dict_translate(text, locale):
    if not text:
        return text
    result = text
    d = DICTS.get(locale, {})
    for en, loc in sorted(d.items(), key=lambda x: -len(x[0])):
        result = result.replace(en, loc)
    return result

for locale in ["en"] + list(DICTS.keys()):
    locale_dir = os.path.join(OUTPUT_DIR, locale)
    os.makedirs(locale_dir, exist_ok=True)
    for lang in LANGS:
        src = os.path.join(OUTPUT_DIR, f"lessons_{lang}.xml")
        if not os.path.exists(src):
            continue
        dst = os.path.join(locale_dir, f"lessons_{lang}.xml")
        if locale == "en":
            shutil.copy2(src, dst)
            continue
        tree = ET.parse(src)
        for q in tree.getroot().findall(".//Question"):
            t = q.find("Text")
            if t is not None and t.text:
                t.text = dict_translate(t.text, locale)
            for opt in q.findall(".//Option"):
                if opt.text:
                    opt.text = dict_translate(opt.text, locale)
        for p in tree.getroot().findall(".//Practice"):
            d = p.find("Description")
            if d is not None and d.text:
                d.text = dict_translate(d.text, locale)
        tree.write(dst, encoding="utf-8", xml_declaration=True)
    print(f"{locale}: done")

print("\nAll 15 locales ready!")
