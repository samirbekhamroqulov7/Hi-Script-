#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""Translate all lesson XML files to 14 locales using Google Translate."""
import xml.etree.ElementTree as ET
import os, time, hashlib, json
from deep_translator import GoogleTranslator

OUTPUT_DIR = r"C:\Projects\Hi Script!\Debug\Content"
CACHE_FILE = r"C:\Projects\Hi Script!\gen_content\translation_cache.json"

# Load cache
cache = {}
if os.path.exists(CACHE_FILE):
    with open(CACHE_FILE, "r", encoding="utf-8") as f:
        cache = json.load(f)

def save_cache():
    with open(CACHE_FILE, "w", encoding="utf-8") as f:
        json.dump(cache, f, ensure_ascii=False)

LOCALES = {
    "en": "en",
    "uz": "uz",
    "zh-CN": "zh-CN",
    "hi": "hi",
    "es": "es",
    "fr": "fr",
    "ar": "ar",
    "bn": "bn",
    "pt-BR": "pt",
    "ur": "ur",
    "ky": "ky",
    "kk": "kk",
    "tg": "tg",
    "fa": "fa",
}

def get_cache_key(text, target):
    h = hashlib.md5((text + "|" + target).encode()).hexdigest()[:12]
    return h

def translate_text(text, target_lang):
    """Translate text, using cache. Skip code."""
    if not text or len(text.strip()) < 3:
        return text
    # Don't translate code-like content
    if text.strip().startswith(("//", "#", "/*", "def ", "int ", "void ", "func ", "<?", "package ", "import ", "class ", "public ")):
        return text
    
    key = get_cache_key(text, target_lang)
    if key in cache:
        return cache[key]
    
    try:
        result = GoogleTranslator(source="en", target=target_lang).translate(text[:500])
        if result:
            cache[key] = result
            return result
    except:
        pass
    return text

def translate_xml(src_path, dst_path, locale_code):
    """Translate a single XML file."""
    target = LOCALES[locale_code]
    tree = ET.parse(src_path)
    root = tree.getroot()
    
    count = 0
    for q in root.findall(".//Question"):
        # Translate question text
        t = q.find("Text")
        if t is not None and t.text:
            t.text = translate_text(t.text, target)
            count += 1
        # Translate options (but not code)
        for opt in q.findall(".//Option"):
            if opt.text and not any(c in opt.text for c in "{}()[];=<>"):
                opt.text = translate_text(opt.text, target)
        # Translate explanation
        exp = q.find("Explanation")
        if exp is not None and exp.text:
            exp.text = translate_text(exp.text, target)
    
    # Translate practice descriptions
    for p in root.findall(".//Practice"):
        desc = p.find("Description")
        if desc is not None and desc.text:
            desc.text = translate_text(desc.text, target)
        title = p.find("Title")
        if title is not None and title.text:
            title.text = translate_text(title.text, target)
        for hint in p.findall(".//Hint"):
            if hint.text:
                hint.text = translate_text(hint.text, target)
    
    tree.write(dst_path, encoding="utf-8", xml_declaration=True)
    return count

# Main
langs = ["python", "cpp", "java", "javascript", "typescript", "swift", "kotlin", "flutter", "go", "php"]
total_translated = 0

for locale_code in LOCALES:
    if locale_code == "en":
        # English = source, just copy
        locale_dir = os.path.join(OUTPUT_DIR, locale_code)
        os.makedirs(locale_dir, exist_ok=True)
        for lang in langs:
            src = os.path.join(OUTPUT_DIR, f"lessons_{lang}.xml")
            if os.path.exists(src):
                dst = os.path.join(locale_dir, f"lessons_{lang}.xml")
                import shutil
                shutil.copy2(src, dst)
        print(f"en: copied (source)")
        continue
    
    print(f"\n🌍 Translating to {locale_code}...")
    locale_dir = os.path.join(OUTPUT_DIR, locale_code)
    os.makedirs(locale_dir, exist_ok=True)
    
    for lang in langs:
        src = os.path.join(OUTPUT_DIR, f"lessons_{lang}.xml")
        if not os.path.exists(src):
            continue
        dst = os.path.join(locale_dir, f"lessons_{lang}.xml")
        count = translate_xml(src, dst, locale_code)
        total_translated += count
        print(f"  {lang}: {count} texts translated")
        
        # Save cache periodically
        if total_translated % 100 == 0:
            save_cache()

save_cache()
print(f"\n✅ Done! Total translations: {total_translated}")
print(f"Cache size: {len(cache)} entries")
