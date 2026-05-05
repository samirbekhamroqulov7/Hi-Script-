#!/usr/bin/env python3
"""Hi Script! — генератор JSON-локализаций.

Создаёт файлы HiScript/Localization/<code>.json в UTF-8 with BOM.
* en.json и ru.json — полные переводы всех UI ключей.
* Для ~12 крупнейших языков (es, pt-BR, fr, de, it, zh-CN, zh-TW, ja, ko,
  ar, hi, tr, pl, uk, uz, kk) — частичные/полные переводы.
* Для остальных 150+ зарегистрированных в LocalizationManager локалей
  создаются "stub"-файлы с английским fallback'ом, чтобы выбор локали из UI
  работал, а отсутствующие ключи подхватывались из en.json.
"""
import json
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
LOC_DIR = ROOT / "HiScript" / "Localization"
LOC_DIR.mkdir(parents=True, exist_ok=True)
BOM = b"\xEF\xBB\xBF"

# ------------------------------------------------------------------
# Полный набор ключей и английский fallback.
# ------------------------------------------------------------------
EN = {
    # splash
    "splash_subtitle": "Educational programming game",
    "splash_loading":  "Loading…",
    # profile
    "profile_title":          "Choose your hero",
    "profile_hint":            "Select an existing profile or create a new one.",
    "profile_name":            "Name",
    "profile_language":        "Interface language",
    "profile_avatar":          "Avatar",
    "profile_existing":        "Existing profiles",
    "profile_play":            "Play",
    "profile_new":             "New profile",
    "profile_delete":          "Delete",
    "profile_need_name":       "Please enter a name or pick a profile.",
    "profile_delete_confirm":  "Delete this profile and all its progress?",
    # menu
    "menu_title":          "Main menu",
    "menu_subtitle":       "Code. Quest. Conquer.",
    "menu_play":           "Play",
    "menu_leaderboards":   "Leaderboards",
    "menu_achievements":   "Achievements",
    "menu_settings":       "Settings",
    "menu_exit":           "Exit",
    "days":                "days",
    # language select
    "language_select_title": "Choose a programming language",
    "language_select_hint":  "Each language has 5 chapters with theory, quiz and practice.",
    "chapters":              "chapters",
    "chapter_n":             "Chapter {0}",
    # chapter map
    "chapters_title":        "Chapters",
    "lessons":               "lessons",
    # buttons
    "button_back":           "Back",
    "button_select":         "Select",
    "button_open":           "Open",
    "button_video":          "Video",
    "button_quiz":           "Quiz",
    "button_practice":       "Practice",
    "button_complete":       "Complete",
    "button_close":          "Close",
    "button_open_external":  "Open in browser",
    "button_continue":       "Continue",
    "button_next":           "Next",
    "button_run":            "Run",
    "button_hint":           "Hint",
    "button_reset":          "Reset",
    # lesson
    "lesson_no_theory":      "No theory text for this lesson.",
    # quiz
    "quiz_title":            "Quiz",
    "quiz_results_title":    "Quiz finished",
    # practice
    "practice_title":            "Practice",
    "practice_results_title":    "Practice complete",
    "practice_output":           "Output",
    "practice_no_more_hints":    "No more hints. You're on your own!",
    # results
    "results_title":         "Results",
    "results_level":         "Level {0} • {1} XP",
    "done":                  "Done!",
    # leaderboard
    "leaderboard_title":     "Leaderboards",
    "col_player":            "Player",
    "col_level":             "Lv",
    "col_value":             "Score",
    "col_badge":             "Badge",
    "lb_global_xp":          "Global XP",
    "lb_speed_quiz":         "Speed: Quiz",
    "lb_speed_practice":     "Speed: Practice",
    "lb_perfect_scores":     "Perfect Scores",
    "lb_streak_days":        "Streak Days",
    "lb_cpp_masters":        "C++ Masters",
    "lb_python_masters":     "Python Masters",
    "lb_java_masters":       "Java Masters",
    "lb_javascript_masters": "JavaScript Masters",
    "lb_typescript_masters": "TypeScript Masters",
    "lb_swift_masters":      "Swift Masters",
    "lb_kotlin_masters":     "Kotlin Masters",
    "lb_flutter_masters":    "Flutter Masters",
    "lb_go_masters":         "Go Masters",
    "lb_php_masters":        "PHP Masters",
    # achievements
    "achievements_title":    "Achievements",
    "achievements_stats":    "Unlocked {0} of {1}",
    # settings
    "settings_title":         "Settings",
    "settings_language":      "Interface language",
    "settings_lang_count":    "{0} languages supported",
    "settings_sound":         "Sound effects",
    "settings_about":         "About",
    "settings_about_body":    "Hi Script! is an educational programming game by Hamroqulov Samirbek. Learn 10 popular languages, earn XP, unlock achievements and climb leaderboards.",
    # level titles
    "level_1_title":  "Newbie",
    "level_2_title":  "Apprentice",
    "level_3_title":  "Coder",
    "level_4_title":  "Programmer",
    "level_5_title":  "Developer",
    "level_6_title":  "Engineer",
    "level_7_title":  "Architect",
    "level_8_title":  "Hacker",
    "level_9_title":  "Master",
    "level_10_title": "Code Guru",
}

# Названия и описания достижений (52 шт. × 2 ключа)
ACH = [
    ("first_lesson",      "First lesson",         "Complete your very first lesson."),
    ("first_quiz",        "First quiz",           "Take your first quiz."),
    ("first_practice",    "First practice",       "Solve your first practice task."),
    ("first_chapter",     "Chapter cleared",      "Complete an entire chapter."),
    ("first_language",    "Language pioneer",     "Pick your first programming language."),
    ("level_2_reached",   "Apprentice",           "Reach level 2."),
    ("level_3_reached",   "Coder",                "Reach level 3."),
    ("level_5_reached",   "Developer",            "Reach level 5."),
    ("level_7_reached",   "Architect",            "Reach level 7."),
    ("level_10_guru",     "Code Guru",            "Reach the maximum level."),
    ("speed_quiz_60",     "Speed quiz",           "Finish a quiz in less than 60 seconds."),
    ("speed_practice_60", "Speed practice",       "Solve a practice task under 60 seconds."),
    ("speed_demon",       "Speed demon",          "5 quizzes solved at warp speed."),
    ("flash_solver",      "Flash solver",         "Solve a task on the first attempt."),
    ("rocket_launch",     "Rocket launch",        "10 perfect speed runs in a row."),
    ("perfectionist",     "Perfectionist",        "Get 100% on a quiz."),
    ("perfect_chapter",   "Perfect chapter",      "Get 100% in every quiz of a chapter."),
    ("hundred_percent",   "Hundred percent",      "Reach 100% completion in a language."),
    ("flawless_run",      "Flawless run",         "Finish a chapter without losing lives."),
    ("sniper",            "Sniper",               "Answer 20 questions in a row correctly."),
    ("streak_3",          "Streak: 3 days",       "Play for 3 days in a row."),
    ("streak_7",          "Streak: 1 week",       "Play for 7 days in a row."),
    ("streak_14",         "Streak: 2 weeks",      "Play for 14 days in a row."),
    ("streak_30",         "Streak: 1 month",      "Play for 30 days in a row."),
    ("streak_100",        "Streak: 100 days",     "Legendary 100-day streak!"),
    ("cpp_master",        "C++ master",           "Complete the C++ track."),
    ("python_master",     "Python master",        "Complete the Python track."),
    ("java_master",       "Java master",          "Complete the Java track."),
    ("javascript_master", "JavaScript master",    "Complete the JavaScript track."),
    ("typescript_master", "TypeScript master",    "Complete the TypeScript track."),
    ("swift_master",      "Swift master",         "Complete the Swift track."),
    ("kotlin_master",     "Kotlin master",        "Complete the Kotlin track."),
    ("flutter_master",    "Flutter master",       "Complete the Flutter track."),
    ("go_master",         "Go master",            "Complete the Go track."),
    ("php_master",        "PHP master",           "Complete the PHP track."),
    ("polyglot",          "Polyglot",             "Complete tracks in 5+ languages."),
    ("share_progress",    "Sharing is caring",    "Share your progress."),
    ("invite_friend",     "Invite a friend",      "Bring a friend to learn with you."),
    ("top_100",           "Top 100",              "Reach the top-100 leaderboard."),
    ("top_10",            "Top 10",               "Reach the top-10 leaderboard."),
    ("top_1",             "Number one",           "Reach #1 on the global leaderboard."),
    ("night_owl",         "Night owl",            "Play between 00:00 and 04:00."),
    ("early_bird",        "Early bird",           "Play between 05:00 and 07:00."),
    ("weekend_warrior",   "Weekend warrior",      "Play on Saturday and Sunday."),
    ("midnight_coder",    "Midnight coder",       "Solve a task at exactly midnight."),
    ("treasure_hunter",   "Treasure hunter",      "Discover a hidden achievement."),
    ("lucky_one",         "Lucky one",            "Get a critical XP roll."),
    ("library_visitor",   "Library visitor",      "Read 50 lessons in total."),
    ("debugger_pro",      "Debugger pro",         "Fix 10 incorrect submissions."),
    ("clean_coder",       "Clean coder",          "Complete 10 practices without hints."),
    ("no_hints_used",     "No hints needed",      "Solve 25 practices without hints."),
    ("comeback_king",     "Comeback king",        "Return after a 30-day break."),
]
for aid, t, d in ACH:
    EN[f"ach_{aid}_title"] = t
    EN[f"ach_{aid}_desc"]  = d


def write_json(code: str, data: dict):
    """Записать JSON с BOM."""
    text = json.dumps(data, ensure_ascii=False, indent=2, sort_keys=True) + "\n"
    out = LOC_DIR / f"{code}.json"
    with open(out, "wb") as fh:
        fh.write(BOM + text.encode("utf-8"))


# ------------------------------------------------------------------
# Полные переводы для основных языков
# ------------------------------------------------------------------
RU_BASE = {
    "splash_subtitle": "Образовательная игра по программированию",
    "splash_loading":  "Загрузка…",
    "profile_title":            "Выберите героя",
    "profile_hint":             "Выберите существующий профиль или создайте новый.",
    "profile_name":             "Имя",
    "profile_language":         "Язык интерфейса",
    "profile_avatar":           "Аватар",
    "profile_existing":         "Существующие профили",
    "profile_play":             "Играть",
    "profile_new":              "Новый профиль",
    "profile_delete":           "Удалить",
    "profile_need_name":        "Введите имя или выберите профиль.",
    "profile_delete_confirm":   "Удалить этот профиль и весь его прогресс?",
    "menu_title":         "Главное меню",
    "menu_subtitle":      "Код. Квест. Победа.",
    "menu_play":          "Играть",
    "menu_leaderboards":  "Рейтинги",
    "menu_achievements":  "Достижения",
    "menu_settings":      "Настройки",
    "menu_exit":          "Выйти",
    "days":               "дн.",
    "language_select_title": "Выберите язык программирования",
    "language_select_hint":  "В каждом языке 5 глав: теория, тесты и практика.",
    "chapters":              "глав",
    "chapter_n":             "Глава {0}",
    "chapters_title":        "Главы",
    "lessons":               "уроков",
    "button_back":           "Назад",
    "button_select":         "Выбрать",
    "button_open":           "Открыть",
    "button_video":          "Видео",
    "button_quiz":           "Тест",
    "button_practice":       "Практика",
    "button_complete":       "Завершить",
    "button_close":          "Закрыть",
    "button_open_external":  "В браузере",
    "button_continue":       "Продолжить",
    "button_next":           "Дальше",
    "button_run":            "Запустить",
    "button_hint":           "Подсказка",
    "button_reset":          "Сбросить",
    "lesson_no_theory":      "К этому уроку нет текста теории.",
    "quiz_title":            "Тест",
    "quiz_results_title":    "Тест завершён",
    "practice_title":            "Практика",
    "practice_results_title":    "Практика завершена",
    "practice_output":           "Вывод",
    "practice_no_more_hints":    "Подсказки закончились. Дальше — только сами!",
    "results_title":         "Результаты",
    "results_level":         "Уровень {0} • {1} XP",
    "done":                  "Готово!",
    "leaderboard_title":     "Рейтинги",
    "col_player":            "Игрок",
    "col_level":             "Ур",
    "col_value":             "Очки",
    "col_badge":             "Знак",
    "lb_global_xp":          "Глобальный XP",
    "lb_speed_quiz":         "Скорость: Тест",
    "lb_speed_practice":     "Скорость: Практика",
    "lb_perfect_scores":     "100% результаты",
    "lb_streak_days":        "Серия дней",
    "lb_cpp_masters":        "Мастера C++",
    "lb_python_masters":     "Мастера Python",
    "lb_java_masters":       "Мастера Java",
    "lb_javascript_masters": "Мастера JavaScript",
    "lb_typescript_masters": "Мастера TypeScript",
    "lb_swift_masters":      "Мастера Swift",
    "lb_kotlin_masters":     "Мастера Kotlin",
    "lb_flutter_masters":    "Мастера Flutter",
    "lb_go_masters":         "Мастера Go",
    "lb_php_masters":        "Мастера PHP",
    "achievements_title":    "Достижения",
    "achievements_stats":    "Открыто {0} из {1}",
    "settings_title":         "Настройки",
    "settings_language":      "Язык интерфейса",
    "settings_lang_count":    "Поддерживается {0} языков",
    "settings_sound":         "Звуковые эффекты",
    "settings_about":         "О программе",
    "settings_about_body":    "Hi Script! — образовательная игра по программированию от Hamroqulov Samirbek. Изучайте 10 популярных языков, зарабатывайте XP, открывайте достижения и поднимайтесь в рейтингах.",
    "level_1_title":  "Новичок",
    "level_2_title":  "Ученик",
    "level_3_title":  "Кодер",
    "level_4_title":  "Программист",
    "level_5_title":  "Разработчик",
    "level_6_title":  "Инженер",
    "level_7_title":  "Архитектор",
    "level_8_title":  "Хакер",
    "level_9_title":  "Мастер",
    "level_10_title": "Гуру кода",
}

# Краткие частичные переводы для основных языков (только ключевые UI строки).
# Отсутствующие ключи будут взяты из en.json.
PARTIAL = {
    "es": {
        "splash_subtitle": "Juego educativo de programación",
        "splash_loading":  "Cargando…",
        "menu_title": "Menú principal", "menu_play": "Jugar",
        "menu_leaderboards": "Tablas", "menu_achievements": "Logros",
        "menu_settings": "Ajustes", "menu_exit": "Salir",
        "button_back": "Atrás", "button_continue": "Continuar",
        "settings_title": "Ajustes", "settings_language": "Idioma de la interfaz",
        "leaderboard_title": "Clasificaciones",
        "achievements_title": "Logros",
        "results_title": "Resultados",
        "level_1_title": "Novato", "level_5_title": "Desarrollador", "level_10_title": "Gurú del código",
    },
    "pt-BR": {
        "splash_subtitle": "Jogo educativo de programação",
        "splash_loading":  "Carregando…",
        "menu_title": "Menu principal", "menu_play": "Jogar",
        "menu_leaderboards": "Ranking", "menu_achievements": "Conquistas",
        "menu_settings": "Configurações", "menu_exit": "Sair",
        "button_back": "Voltar", "button_continue": "Continuar",
        "settings_title": "Configurações", "settings_language": "Idioma da interface",
        "leaderboard_title": "Rankings",
        "achievements_title": "Conquistas",
        "results_title": "Resultados",
    },
    "fr": {
        "splash_subtitle": "Jeu éducatif de programmation",
        "splash_loading":  "Chargement…",
        "menu_title": "Menu principal", "menu_play": "Jouer",
        "menu_leaderboards": "Classements", "menu_achievements": "Succès",
        "menu_settings": "Paramètres", "menu_exit": "Quitter",
        "button_back": "Retour", "button_continue": "Continuer",
        "settings_title": "Paramètres", "settings_language": "Langue de l'interface",
        "leaderboard_title": "Classements",
        "achievements_title": "Succès",
        "results_title": "Résultats",
    },
    "de": {
        "splash_subtitle": "Lernspiel für Programmierung",
        "splash_loading":  "Wird geladen…",
        "menu_title": "Hauptmenü", "menu_play": "Spielen",
        "menu_leaderboards": "Bestenliste", "menu_achievements": "Erfolge",
        "menu_settings": "Einstellungen", "menu_exit": "Beenden",
        "button_back": "Zurück", "button_continue": "Weiter",
        "settings_title": "Einstellungen", "settings_language": "Sprache der Benutzeroberfläche",
        "leaderboard_title": "Bestenlisten",
        "achievements_title": "Erfolge",
        "results_title": "Ergebnisse",
    },
    "it": {
        "splash_subtitle": "Gioco educativo di programmazione",
        "splash_loading":  "Caricamento…",
        "menu_title": "Menu principale", "menu_play": "Gioca",
        "menu_leaderboards": "Classifiche", "menu_achievements": "Obiettivi",
        "menu_settings": "Impostazioni", "menu_exit": "Esci",
        "button_back": "Indietro", "button_continue": "Continua",
        "settings_title": "Impostazioni", "settings_language": "Lingua dell'interfaccia",
        "leaderboard_title": "Classifiche",
    },
    "zh-CN": {
        "splash_subtitle": "编程教育游戏",
        "splash_loading":  "加载中…",
        "menu_title": "主菜单", "menu_play": "开始游戏",
        "menu_leaderboards": "排行榜", "menu_achievements": "成就",
        "menu_settings": "设置", "menu_exit": "退出",
        "button_back": "返回", "button_continue": "继续",
        "settings_title": "设置", "settings_language": "界面语言",
        "leaderboard_title": "排行榜",
        "achievements_title": "成就",
        "results_title": "结果",
        "level_1_title": "新手", "level_5_title": "开发者", "level_10_title": "代码大师",
    },
    "zh-TW": {
        "splash_subtitle": "程式設計教育遊戲",
        "splash_loading":  "載入中…",
        "menu_title": "主選單", "menu_play": "開始遊戲",
        "menu_leaderboards": "排行榜", "menu_achievements": "成就",
        "menu_settings": "設定", "menu_exit": "離開",
        "button_back": "返回", "button_continue": "繼續",
    },
    "ja": {
        "splash_subtitle": "プログラミング学習ゲーム",
        "splash_loading":  "読み込み中…",
        "menu_title": "メインメニュー", "menu_play": "プレイ",
        "menu_leaderboards": "ランキング", "menu_achievements": "実績",
        "menu_settings": "設定", "menu_exit": "終了",
        "button_back": "戻る", "button_continue": "続行",
        "settings_title": "設定", "settings_language": "インターフェイス言語",
        "leaderboard_title": "ランキング",
        "achievements_title": "実績",
        "results_title": "結果",
        "level_1_title": "新人", "level_5_title": "開発者", "level_10_title": "コードの達人",
    },
    "ko": {
        "splash_subtitle": "프로그래밍 교육 게임",
        "splash_loading":  "불러오는 중…",
        "menu_title": "메인 메뉴", "menu_play": "플레이",
        "menu_leaderboards": "리더보드", "menu_achievements": "업적",
        "menu_settings": "설정", "menu_exit": "종료",
        "button_back": "뒤로", "button_continue": "계속",
    },
    "ar": {
        "splash_subtitle": "لعبة تعليمية للبرمجة",
        "splash_loading":  "جارٍ التحميل…",
        "menu_title": "القائمة الرئيسية", "menu_play": "العب",
        "menu_leaderboards": "لوحة الصدارة", "menu_achievements": "الإنجازات",
        "menu_settings": "الإعدادات", "menu_exit": "خروج",
        "button_back": "رجوع", "button_continue": "متابعة",
    },
    "hi": {
        "splash_subtitle": "प्रोग्रामिंग सीखने का खेल",
        "splash_loading":  "लोड हो रहा है…",
        "menu_title": "मुख्य मेनू", "menu_play": "खेलें",
        "menu_leaderboards": "लीडरबोर्ड", "menu_achievements": "उपलब्धियाँ",
        "menu_settings": "सेटिंग्स", "menu_exit": "बाहर निकलें",
        "button_back": "वापस", "button_continue": "जारी रखें",
    },
    "tr": {
        "splash_subtitle": "Eğitici programlama oyunu",
        "splash_loading":  "Yükleniyor…",
        "menu_title": "Ana menü", "menu_play": "Oyna",
        "menu_leaderboards": "Sıralamalar", "menu_achievements": "Başarımlar",
        "menu_settings": "Ayarlar", "menu_exit": "Çıkış",
        "button_back": "Geri", "button_continue": "Devam",
    },
    "pl": {
        "splash_subtitle": "Edukacyjna gra programistyczna",
        "splash_loading":  "Ładowanie…",
        "menu_title": "Menu główne", "menu_play": "Graj",
        "menu_leaderboards": "Rankingi", "menu_achievements": "Osiągnięcia",
        "menu_settings": "Ustawienia", "menu_exit": "Wyjście",
        "button_back": "Wstecz", "button_continue": "Dalej",
    },
    "uk": {
        "splash_subtitle": "Освітня гра з програмування",
        "splash_loading":  "Завантаження…",
        "menu_title": "Головне меню", "menu_play": "Грати",
        "menu_leaderboards": "Рейтинги", "menu_achievements": "Досягнення",
        "menu_settings": "Налаштування", "menu_exit": "Вихід",
        "button_back": "Назад", "button_continue": "Продовжити",
    },
    "uz": {
        "splash_subtitle": "Dasturlashga oid o‘qitish o‘yini",
        "splash_loading":  "Yuklanmoqda…",
        "menu_title": "Asosiy menyu", "menu_play": "O‘ynash",
        "menu_leaderboards": "Reytinglar", "menu_achievements": "Yutuqlar",
        "menu_settings": "Sozlamalar", "menu_exit": "Chiqish",
        "button_back": "Orqaga", "button_continue": "Davom",
        "settings_title": "Sozlamalar", "settings_language": "Interfeys tili",
    },
    "kk": {
        "splash_subtitle": "Бағдарламалауды үйрететін ойын",
        "splash_loading":  "Жүктелуде…",
        "menu_title": "Басты мәзір", "menu_play": "Ойнау",
        "menu_leaderboards": "Рейтингтер", "menu_achievements": "Жетістіктер",
        "menu_settings": "Параметрлер", "menu_exit": "Шығу",
        "button_back": "Артқа", "button_continue": "Жалғастыру",
    },
    "vi": {
        "splash_subtitle": "Trò chơi giáo dục lập trình",
        "splash_loading":  "Đang tải…",
        "menu_title": "Menu chính", "menu_play": "Chơi",
        "menu_leaderboards": "Bảng xếp hạng", "menu_achievements": "Thành tựu",
        "menu_settings": "Cài đặt", "menu_exit": "Thoát",
        "button_back": "Quay lại", "button_continue": "Tiếp tục",
    },
    "id": {
        "splash_subtitle": "Permainan edukasi pemrograman",
        "splash_loading":  "Memuat…",
        "menu_title": "Menu utama", "menu_play": "Main",
        "menu_leaderboards": "Papan peringkat", "menu_achievements": "Pencapaian",
        "menu_settings": "Pengaturan", "menu_exit": "Keluar",
    },
    "th": {
        "splash_subtitle": "เกมสอนการเขียนโปรแกรม",
        "splash_loading":  "กำลังโหลด…",
        "menu_title": "เมนูหลัก", "menu_play": "เล่น",
        "menu_leaderboards": "อันดับ", "menu_achievements": "ความสำเร็จ",
        "menu_settings": "ตั้งค่า", "menu_exit": "ออก",
    },
    "he": {
        "splash_subtitle": "משחק חינוכי לתכנות",
        "splash_loading":  "טוען…",
        "menu_title": "תפריט ראשי", "menu_play": "שחק",
        "menu_leaderboards": "טבלאות מובילים", "menu_achievements": "הישגים",
        "menu_settings": "הגדרות", "menu_exit": "יציאה",
    },
    "fa": {
        "splash_subtitle": "بازی آموزشی برنامه‌نویسی",
        "splash_loading":  "در حال بارگذاری…",
        "menu_title": "منوی اصلی", "menu_play": "بازی",
        "menu_leaderboards": "رتبه‌بندی‌ها", "menu_achievements": "دستاوردها",
        "menu_settings": "تنظیمات", "menu_exit": "خروج",
    },
}

# Полные коды локалей, которые регистрирует LocalizationManager (см. .cpp).
# Дублируем их здесь, чтобы создать stub-файл для каждой.
ALL_LOCALES = [
    # европейские латиница
    "en", "en-US", "en-GB", "es", "es-ES", "es-MX", "es-AR", "pt", "pt-BR", "pt-PT",
    "fr", "fr-CA", "de", "de-AT", "de-CH", "it", "nl", "nl-BE", "sv", "no",
    "nb", "nn", "da", "fi", "is", "fo", "ga", "gd", "cy", "br", "eu", "ca", "gl",
    "oc", "ast", "an", "co", "fur", "rm", "lb", "wa", "scn", "vec", "lij", "nap",
    "lmo", "pms", "sc",
    "pl", "cs", "sk", "sl", "hr", "bs", "sr-Latn", "me", "hu", "ro", "mo",
    "lt", "lv", "et", "mt", "tr", "az", "tk", "uz", "uz-Latn", "uz-Cyrl",
    "kk", "kk-Latn", "ky", "tg", "mn",
    # кириллица
    "ru", "ru-RU", "be", "uk", "bg", "mk", "sr", "sr-Cyrl", "ab", "os",
    "tt", "ba", "cv", "ce", "cu",
    # греч/арм/груз
    "el", "el-CY", "hy", "ka",
    # семитские
    "he", "yi", "ar", "ar-EG", "ar-SA", "ar-AE", "ar-MA", "fa", "fa-AF", "ur",
    "ps", "ku", "ckb", "sd", "ug", "dv",
    # CJK + ВСЕ азия
    "zh", "zh-CN", "zh-TW", "zh-HK", "zh-SG", "ja", "ko", "ko-KP", "vi",
    "th", "lo", "km", "my", "id", "ms", "fil", "tl", "ceb", "ilo",
    "haw", "mi", "sm", "to", "fj",
    # индийские
    "hi", "mr", "ne", "sa", "kok", "bn", "as", "ta", "te", "kn", "ml",
    "or", "gu", "pa", "si",
    # африка
    "am", "ti", "om", "so", "sw", "rw", "rn", "lg", "ny", "sn", "st",
    "tn", "ts", "ve", "xh", "zu", "af", "yo", "ig", "ha", "ff", "wo",
    "bm", "ee", "ak", "tw",
    # центральная азия
    "bo", "dz", "ii",
    # америка коренные
    "qu", "ay", "gn", "nah",
    # эсперанто и конланги
    "eo", "ia", "ie", "vo", "io", "jbo", "tlh",
    # прочие
    "la", "fy", "li", "vls", "kw", "se",
]

# Запись en.json с полным набором ключей
write_json("en", EN)

# ru.json: полный перевод. Объединяем русские строки с описаниями ачивок (на русском).
RU = dict(EN)
RU.update(RU_BASE)
RU_ACH = {
    "ach_first_lesson_title": "Первый урок", "ach_first_lesson_desc": "Завершите свой первый урок.",
    "ach_first_quiz_title": "Первый тест", "ach_first_quiz_desc": "Пройдите свой первый тест.",
    "ach_first_practice_title": "Первая практика", "ach_first_practice_desc": "Решите первое практическое задание.",
    "ach_first_chapter_title": "Глава завершена", "ach_first_chapter_desc": "Полностью пройдите главу.",
    "ach_first_language_title": "Первооткрыватель языка", "ach_first_language_desc": "Выберите свой первый язык программирования.",
    "ach_level_2_reached_title": "Ученик", "ach_level_2_reached_desc": "Достигните 2 уровня.",
    "ach_level_3_reached_title": "Кодер", "ach_level_3_reached_desc": "Достигните 3 уровня.",
    "ach_level_5_reached_title": "Разработчик", "ach_level_5_reached_desc": "Достигните 5 уровня.",
    "ach_level_7_reached_title": "Архитектор", "ach_level_7_reached_desc": "Достигните 7 уровня.",
    "ach_level_10_guru_title": "Гуру кода", "ach_level_10_guru_desc": "Достигните максимального уровня.",
    "ach_speed_quiz_60_title": "Скорострел", "ach_speed_quiz_60_desc": "Пройдите тест меньше чем за 60 секунд.",
    "ach_speed_practice_60_title": "Молниеносная практика", "ach_speed_practice_60_desc": "Решите задачу меньше чем за 60 секунд.",
    "ach_speed_demon_title": "Демон скорости", "ach_speed_demon_desc": "Решите 5 тестов на скорости.",
    "ach_flash_solver_title": "Молниеносный", "ach_flash_solver_desc": "Решите задачу с первой попытки.",
    "ach_rocket_launch_title": "Старт ракеты", "ach_rocket_launch_desc": "10 идеальных скоростных забегов подряд.",
    "ach_perfectionist_title": "Перфекционист", "ach_perfectionist_desc": "Получите 100% в тесте.",
    "ach_perfect_chapter_title": "Идеальная глава", "ach_perfect_chapter_desc": "Получите 100% во всех тестах главы.",
    "ach_hundred_percent_title": "100%", "ach_hundred_percent_desc": "Завершите язык на 100%.",
    "ach_flawless_run_title": "Безупречно", "ach_flawless_run_desc": "Пройдите главу без потери жизней.",
    "ach_sniper_title": "Снайпер", "ach_sniper_desc": "20 правильных ответов подряд.",
    "ach_streak_3_title": "Серия 3 дня", "ach_streak_3_desc": "Играйте 3 дня подряд.",
    "ach_streak_7_title": "Серия 1 неделя", "ach_streak_7_desc": "Играйте 7 дней подряд.",
    "ach_streak_14_title": "Серия 2 недели", "ach_streak_14_desc": "Играйте 14 дней подряд.",
    "ach_streak_30_title": "Серия 1 месяц", "ach_streak_30_desc": "Играйте 30 дней подряд.",
    "ach_streak_100_title": "Серия 100 дней", "ach_streak_100_desc": "Легендарная серия 100 дней!",
    "ach_cpp_master_title": "Мастер C++", "ach_cpp_master_desc": "Завершите курс C++.",
    "ach_python_master_title": "Мастер Python", "ach_python_master_desc": "Завершите курс Python.",
    "ach_java_master_title": "Мастер Java", "ach_java_master_desc": "Завершите курс Java.",
    "ach_javascript_master_title": "Мастер JavaScript", "ach_javascript_master_desc": "Завершите курс JavaScript.",
    "ach_typescript_master_title": "Мастер TypeScript", "ach_typescript_master_desc": "Завершите курс TypeScript.",
    "ach_swift_master_title": "Мастер Swift", "ach_swift_master_desc": "Завершите курс Swift.",
    "ach_kotlin_master_title": "Мастер Kotlin", "ach_kotlin_master_desc": "Завершите курс Kotlin.",
    "ach_flutter_master_title": "Мастер Flutter", "ach_flutter_master_desc": "Завершите курс Flutter.",
    "ach_go_master_title": "Мастер Go", "ach_go_master_desc": "Завершите курс Go.",
    "ach_php_master_title": "Мастер PHP", "ach_php_master_desc": "Завершите курс PHP.",
    "ach_polyglot_title": "Полиглот", "ach_polyglot_desc": "Завершите курсы по 5+ языкам.",
    "ach_share_progress_title": "Поделись успехом", "ach_share_progress_desc": "Поделитесь прогрессом.",
    "ach_invite_friend_title": "Пригласи друга", "ach_invite_friend_desc": "Приведите друга учиться вместе.",
    "ach_top_100_title": "Топ-100", "ach_top_100_desc": "Войдите в топ-100 рейтинга.",
    "ach_top_10_title": "Топ-10", "ach_top_10_desc": "Войдите в топ-10 рейтинга.",
    "ach_top_1_title": "Чемпион", "ach_top_1_desc": "Возглавьте глобальный рейтинг.",
    "ach_night_owl_title": "Сова", "ach_night_owl_desc": "Играйте между 00:00 и 04:00.",
    "ach_early_bird_title": "Ранняя пташка", "ach_early_bird_desc": "Играйте между 05:00 и 07:00.",
    "ach_weekend_warrior_title": "Воин выходных", "ach_weekend_warrior_desc": "Играйте в субботу и воскресенье.",
    "ach_midnight_coder_title": "Полуночник", "ach_midnight_coder_desc": "Решите задачу ровно в полночь.",
    "ach_treasure_hunter_title": "Охотник за сокровищами", "ach_treasure_hunter_desc": "Найдите скрытое достижение.",
    "ach_lucky_one_title": "Везунчик", "ach_lucky_one_desc": "Получите критический XP-бонус.",
    "ach_library_visitor_title": "Завсегдатай библиотеки", "ach_library_visitor_desc": "Прочитайте 50 уроков.",
    "ach_debugger_pro_title": "Pro отладчик", "ach_debugger_pro_desc": "Исправьте 10 неверных решений.",
    "ach_clean_coder_title": "Чистый кодер", "ach_clean_coder_desc": "Завершите 10 практик без подсказок.",
    "ach_no_hints_used_title": "Без подсказок", "ach_no_hints_used_desc": "Решите 25 практик без подсказок.",
    "ach_comeback_king_title": "Возвращение короля", "ach_comeback_king_desc": "Вернитесь после 30 дней перерыва.",
}
RU.update(RU_ACH)
write_json("ru", RU)

# Записываем частичные переводы
for code, partial in PARTIAL.items():
    write_json(code, partial)

# Создаём stub'ы для всех остальных локалей. Они служат, чтобы файл существовал
# и UI отчётливо видел "локаль есть". Все ключи будут взяты из en.json fallback'а.
have = {"en", "ru"} | set(PARTIAL.keys())
for code in ALL_LOCALES:
    if code in have:
        continue
    # Минимальный stub: только название языка интерфейса.
    write_json(code, {
        "settings_about_body":
            f"Hi Script! v1.0.0 by Hamroqulov Samirbek. UI translations for {code} are coming soon — using English fallback for now."
    })

print(f"Generated {len(ALL_LOCALES)} locale JSON files (incl. {len(have)} translated).")
