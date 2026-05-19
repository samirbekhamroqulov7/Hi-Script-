import os
import re

# Список файлов форм для обновления
forms = [
    'ProfileSelectorForm.h',
    'LanguageSelectForm.h',
    'ChapterMapForm.h',
    'LessonForm.h',
    'QuizForm.h',
    'PracticeForm.h',
    'ResultsForm.h',
    'VideoForm.h',
    'AchievementsForm.h',
    'LeaderboardForm.h',
    'SettingsForm.h',
    'LoginForm.h',
    'DailyChallengeForm.h',
    'AiTutorForm.h',
    'MiniGamesForm.h',
    'EditProfileForm.h'
]

forms_dir = r'c:\Projects\Hi Script!\HiScript\Forms'

for form_file in forms:
    file_path = os.path.join(forms_dir, form_file)

    if not os.path.exists(file_path):
        print(f"Пропущен {form_file} - файл не найден")
        continue

    with open(file_path, 'r', encoding='utf-8') as f:
        content = f.read()

    # Проверяем, не добавлен ли уже вызов
    if 'AppIcon::ApplyToForm(this)' in content:
        print(f"Пропущен {form_file} - уже содержит AppIcon::ApplyToForm")
        continue

    # Ищем конструктор и добавляем вызов после InitializeComponent()
    # Паттерн: InitializeComponent(); с возможными пробелами и переносами строк
    pattern = r'(InitializeComponent\(\);)'
    replacement = r'\1\n            AppIcon::ApplyToForm(this);'

    new_content = re.sub(pattern, replacement, content, count=1)

    if new_content != content:
        with open(file_path, 'w', encoding='utf-8') as f:
            f.write(new_content)
        print(f"Обновлён {form_file}")
    else:
        print(f"Не удалось обновить {form_file} - паттерн не найден")

print("\nГотово!")
