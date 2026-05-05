#pragma once
// =============================================================
// Hi Script! — менеджер локализации (170+ языков)
// Загружает плоские JSON-файлы Localization/<code>.json
// Поддерживает fallback: запрошенная локаль -> английская -> ключ
// Подбирает шрифт под скрипт (CJK/Arabic/Hebrew/Indic/Thai...).
// Все JSON-файлы — UTF-8 with BOM.
// Разработчик: Hamroqulov Samirbek
// =============================================================

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;

namespace HiScript {

    public ref class LocaleInfo {
    public:
        String^ Code;         // BCP-47 код, например "ru-RU", "uz-Latn-UZ", "zh-CN"
        String^ EnglishName;  // Английское имя локали
        String^ NativeName;   // Имя локали на её языке
        String^ Script;       // Latin, Cyrillic, Arabic, Han, Hangul, Kana, Hebrew, Devanagari, Thai, ...
        String^ FontFamily;   // Подходящий шрифт UI
        bool    Rtl;          // Направление справа налево
    };

    public ref class LocalizationManager abstract sealed {
    public:
        // Инициализация — вызвать один раз при старте приложения.
        static void Initialize(String^ resourcesRoot);

        // Установить активную локаль (BCP-47 код).
        // Возвращает true, если локаль найдена, иначе используется английский fallback.
        static bool SetLocale(String^ code);

        // Получить переведённую строку по ключу.
        // Если ключа нет — возвращает английский вариант, если и его нет — сам ключ.
        static String^ T(String^ key);

        // Перегрузка с подстановкой аргументов через String::Format.
        static String^ T(String^ key, ... array<Object^>^ args);

        // Текущий код активной локали.
        static property String^ CurrentCode { String^ get(); }

        // Информация по текущей локали (шрифт, скрипт, RTL).
        static property LocaleInfo^ Current { LocaleInfo^ get(); }

        // Полный список зарегистрированных локалей (170+).
        static List<LocaleInfo^>^ ListLocales();

        // Получить шрифт, подходящий для текущей локали.
        static Font^ GetUiFont(float size);
        static Font^ GetUiFont(float size, FontStyle style);

        // Применить выбранные шрифт/направление ко всему дереву Form.
        static void ApplyTo(System::Windows::Forms::Form^ form);

    private:
        static String^                                  _root;
        static String^                                  _currentCode;
        static Dictionary<String^, String^>^            _strings;        // ключ -> перевод (текущая локаль)
        static Dictionary<String^, String^>^            _fallback;       // ключ -> перевод (английский)
        static Dictionary<String^, LocaleInfo^>^        _locales;        // code -> info

        static void RegisterBuiltInLocales();
        static void LoadLocaleFile(String^ code, Dictionary<String^, String^>^ target);
        static String^ ResolveFontForScript(String^ script);
    };
}
