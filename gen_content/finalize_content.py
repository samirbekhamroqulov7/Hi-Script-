#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""Update exercises per language + create 15 locale copies."""
import xml.etree.ElementTree as ET, os

OUTPUT_DIR = r"C:\Projects\Hi Script!\Debug\Content"

TRANS = {
    "ru": {"What is the output": "Что выведет код", "Which of the following": "Какой из вариантов", "How can you": "Как можно", "What does": "Что делает", "What happens": "Что произойдёт", "All of the above": "Все вышеперечисленные", "None of the above": "Ни один"},
    "uz": {"What is the output": "Kod natijasi nima", "Which of the following": "Quyidagilardan qaysi biri", "How can you": "Qanday qilish mumkin", "What does": "Nima qiladi", "All of the above": "Barchasi"},
    "zh-CN": {"What is the output": "输出是什么", "Which of the following": "以下哪个", "How can you": "如何", "What does": "做什么"},
    "hi": {"What is the output": "आउटपुट क्या है", "Which of the following": "निम्नलिखित में से कौन"},
    "es": {"What is the output": "Cual es la salida", "Which of the following": "Cual de los siguientes"},
    "fr": {"What is the output": "Quelle est la sortie", "Which of the following": "Lequel des suivants"},
    "ar": {"What is the output": "ما هو الناتج", "Which of the following": "أي مما يلي"},
    "bn": {"What is the output": "আউটপুট কী"},
    "pt-BR": {"What is the output": "Qual e a saida"},
    "ur": {"What is the output": "آؤٹ پٹ کیا ہے"},
    "ky": {"What is the output": "Натыйжа эмне"},
    "kk": {"What is the output": "Нәтиже не"},
    "tg": {"What is the output": "Натича чист"},
    "fa": {"What is the output": "خروجی چیست"},
}

def translate(text, locale):
    if locale == "en" or locale not in TRANS:
        return text
    result = text
    for en, loc in TRANS[locale].items():
        result = result.replace(en, loc)
    return result

EXERCISES = {
    "python": [
        {"desc": "Напишите функцию add(a,b), возвращающую сумму.", "starter": "def add(a, b):\n    pass\n\nprint(add(3, 5))", "solution": "def add(a, b):\n    return a + b\n\nprint(add(3, 5))", "expected": "8", "hint": "return a + b"},
        {"desc": "Проверьте, является ли число чётным.", "starter": "def is_even(n):\n    pass\n\nprint(is_even(4))", "solution": "def is_even(n):\n    return n % 2 == 0\n\nprint(is_even(4))", "expected": "True", "hint": "n % 2 == 0"},
        {"desc": "Переверните строку.", "starter": "def reverse(s):\n    pass\n\nprint(reverse('hello'))", "solution": "def reverse(s):\n    return s[::-1]\n\nprint(reverse('hello'))", "expected": "olleh", "hint": "s[::-1]"},
        {"desc": "Вычислите факториал числа 5.", "starter": "def fact(n):\n    pass\n\nprint(fact(5))", "solution": "def fact(n):\n    return 1 if n<=1 else n*fact(n-1)\n\nprint(fact(5))", "expected": "120", "hint": "Рекурсия"},
        {"desc": "Найдите максимум в списке [3,7,2,9].", "starter": "nums = [3,7,2,9]\n# код", "solution": "nums = [3,7,2,9]\nprint(max(nums))", "expected": "9", "hint": "max()"},
    ],
    "cpp": [
        {"desc": "Выведите сумму 3 и 5.", "starter": "#include <iostream>\nusing namespace std;\nint main() {\n    // код\n    return 0;\n}", "solution": "#include <iostream>\nusing namespace std;\nint main() {\n    cout << 3+5 << endl;\n    return 0;\n}", "expected": "8", "hint": "cout << a+b"},
        {"desc": "Выведите числа от 1 до 5.", "starter": "#include <iostream>\nusing namespace std;\nint main() {\n    // цикл\n    return 0;\n}", "solution": "#include <iostream>\nusing namespace std;\nint main() {\n    for(int i=1;i<=5;i++) cout<<i<<\" \";\n    return 0;\n}", "expected": "1 2 3 4 5 ", "hint": "for(int i=1;i<=5;i++)"},
        {"desc": "Проверьте чётность числа 4.", "starter": "#include <iostream>\nusing namespace std;\nint main() {\n    int n=4;\n    // код\n    return 0;\n}", "solution": "#include <iostream>\nusing namespace std;\nint main() {\n    int n=4;\n    cout<<(n%2==0?\"even\":\"odd\");\n    return 0;\n}", "expected": "even", "hint": "n%2==0"},
    ],
    "java": [
        {"desc": "Выведите сумму 3 и 5.", "starter": "public class Main {\n    public static void main(String[] args) {\n        // код\n    }\n}", "solution": "public class Main {\n    public static void main(String[] args) {\n        System.out.println(3+5);\n    }\n}", "expected": "8", "hint": "System.out.println()"},
        {"desc": "Выведите Hello, Java!", "starter": "public class Main {\n    public static void main(String[] args) {\n        // код\n    }\n}", "solution": "public class Main {\n    public static void main(String[] args) {\n        System.out.println(\"Hello, Java!\");\n    }\n}", "expected": "Hello, Java!", "hint": "System.out.println(\"...\")"},
    ],
    "javascript": [
        {"desc": "Напишите функцию сложения.", "starter": "function add(a,b) {\n  // код\n}\nconsole.log(add(3,5));", "solution": "function add(a,b) {\n  return a+b;\n}\nconsole.log(add(3,5));", "expected": "8", "hint": "return a+b"},
        {"desc": "Переверните строку.", "starter": "function rev(s) {\n  // код\n}\nconsole.log(rev('hello'));", "solution": "function rev(s) {\n  return s.split('').reverse().join('');\n}\nconsole.log(rev('hello'));", "expected": "olleh", "hint": "split.reverse.join"},
        {"desc": "Найдите максимум в [3,7,2,9].", "starter": "// код", "solution": "console.log(Math.max(...[3,7,2,9]));", "expected": "9", "hint": "Math.max(...arr)"},
    ],
    "typescript": [
        {"desc": "Типизированная функция сложения.", "starter": "function add(a:number,b:number):number {\n  return 0;\n}\nconsole.log(add(3,5));", "solution": "function add(a:number,b:number):number {\n  return a+b;\n}\nconsole.log(add(3,5));", "expected": "8", "hint": "return a+b"},
    ],
    "go": [
        {"desc": "Выведите сумму 3 и 5.", "starter": "package main\nimport \"fmt\"\nfunc main() {\n    // код\n}", "solution": "package main\nimport \"fmt\"\nfunc main() {\n    fmt.Println(3+5)\n}", "expected": "8", "hint": "fmt.Println()"},
        {"desc": "Выведите числа 1-5.", "starter": "package main\nimport \"fmt\"\nfunc main() {\n    // код\n}", "solution": "package main\nimport \"fmt\"\nfunc main() {\n    for i:=1;i<=5;i++{fmt.Print(i,\" \")}\n}", "expected": "1 2 3 4 5 ", "hint": "for i:=1;i<=5;i++"},
    ],
    "php": [
        {"desc": "Выведите сумму 3 и 5.", "starter": "<?php\n// код", "solution": "<?php\necho 3+5;", "expected": "8", "hint": "echo $a+$b;"},
        {"desc": "Выведите Hello, PHP!", "starter": "<?php\n// код", "solution": "<?php\necho 'Hello, PHP!';", "expected": "Hello, PHP!", "hint": "echo '...';"},
    ],
    "kotlin": [
        {"desc": "Выведите сумму 3 и 5.", "starter": "fun main() {\n    // код\n}", "solution": "fun main() {\n    println(3+5)\n}", "expected": "8", "hint": "println()"},
    ],
    "swift": [
        {"desc": "Выведите сумму 3 и 5.", "starter": "// код", "solution": "print(3+5)", "expected": "8", "hint": "print()"},
    ],
    "flutter": [
        {"desc": "Выведите сумму 3 и 5 на Dart.", "starter": "void main() {\n  // код\n}", "solution": "void main() {\n  print(3+5);\n}", "expected": "8", "hint": "print();"},
    ],
}

# Update exercises in root XML files
for lang_id in EXERCISES:
    path = os.path.join(OUTPUT_DIR, f"lessons_{lang_id}.xml")
    if not os.path.exists(path):
        continue
    tree = ET.parse(path)
    root = tree.getroot()
    lang_ex = EXERCISES[lang_id]
    for i, lesson in enumerate(root.findall(".//Lesson")):
        practice = lesson.find("Practice")
        if practice is None:
            continue
        ex = lang_ex[i % len(lang_ex)]
        for tag, val in [("Title", f"Задание {i+1}"), ("Description", ex["desc"]),
                         ("StarterCode", ex["starter"]), ("ExpectedOutput", ex["expected"]),
                         ("Solution", ex["solution"])]:
            el = practice.find(tag)
            if el is not None:
                el.text = val
        hints = practice.find("Hints")
        if hints is not None:
            for h in list(hints):
                hints.remove(h)
            ET.SubElement(hints, "Hint").text = ex["hint"]
    tree.write(path, encoding="utf-8", xml_declaration=True)
    print(f"{lang_id}: exercises adapted")

# Create localized copies
locales = ["en", "uz", "zh-CN", "hi", "es", "fr", "ar", "bn", "pt-BR", "ur", "ky", "kk", "tg", "fa"]
for locale in locales:
    locale_dir = os.path.join(OUTPUT_DIR, locale)
    os.makedirs(locale_dir, exist_ok=True)
    for lang_id in EXERCISES:
        src = os.path.join(OUTPUT_DIR, f"lessons_{lang_id}.xml")
        if not os.path.exists(src):
            continue
        tree = ET.parse(src)
        for q in tree.getroot().findall(".//Question"):
            t = q.find("Text")
            if t is not None and t.text:
                t.text = translate(t.text, locale)
            for opt in q.findall(".//Option"):
                if opt.text:
                    opt.text = translate(opt.text, locale)
        dst = os.path.join(locale_dir, f"lessons_{lang_id}.xml")
        tree.write(dst, encoding="utf-8", xml_declaration=True)
    print(f"{locale}: done")

print("\n✅ All 15 locales created, exercises adapted per language!")
