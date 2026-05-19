#pragma once
// =============================================================
// Hi Script! — менеджер локализации (15 выбранных языков)
// Загружает плоские JSON-файлы Localization/<code>.json
// Поддерживает fallback: запрошенная локаль -> английская -> ключ
// Подбирает шрифт под скрипт (CJK/Arabic/Cyrillic/Indic...).
// Все JSON-файлы — UTF-8 with BOM.
// Разработчики: Hamroqulov Samirbek, Avezjanov Bobur, Sultonov Husan
// =============================================================

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;

namespace HiScript {

    // Делегат для события смены локали
    public delegate void LocaleChangedHandler(System::String^ newCode);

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

        // Полный список поддерживаемых локалей.
        static List<LocaleInfo^>^ ListLocales();

        // Получить шрифт, подходящий для текущей локали.
        static Font^ GetUiFont(float size);
        static Font^ GetUiFont(float size, FontStyle style);

        // Применить выбранные шрифт/направление ко всему дереву Form.
        static void ApplyTo(System::Windows::Forms::Form^ form);

        // Зарегистрировать форму для автоматического обновления при смене языка.
        // Если требуется собственная функция перерисовки текстов (например,
        // у формы есть метод UpdateTexts с эмодзи и динамической вёрсткой),
        // используйте перегрузку с Action^ — он будет вызван вместе с
        // обновлением шрифта/RTL.
        static void RegisterForm(System::Windows::Forms::Form^ form);
        static void RegisterForm(System::Windows::Forms::Form^ form,
                                 System::Action^ retranslate);

        // Отменить регистрацию формы
        static void UnregisterForm(System::Windows::Forms::Form^ form);

        // Обновить все зарегистрированные формы (вызывается автоматически при SetLocale)
        static void UpdateAllForms();

        // Подписка на событие смены локали (делегат LocaleChangedHandler объявлен выше)
        static void AddLocaleChangedHandler(LocaleChangedHandler^ handler);
        static void RemoveLocaleChangedHandler(LocaleChangedHandler^ handler);

    private:
        static LocaleChangedHandler^ _localeChangedEvent;
        static void UpdateFormTexts(System::Windows::Forms::Form^ form);
        static void UpdateControlTexts(System::Windows::Forms::Control::ControlCollection^ controls, System::Windows::Forms::Form^ parentForm);
        static void RaiseLocaleChanged(System::String^ newCode);

        static String^                                  _root = "";
        static String^                                  _currentCode = "en";
        static Dictionary<String^, String^>^            _strings = nullptr;
        static Dictionary<String^, String^>^            _fallback = nullptr;
        static Dictionary<String^, LocaleInfo^>^        _locales = nullptr;
        static List<System::Windows::Forms::Form^>^     _registeredForms = nullptr;
        static Dictionary<System::Windows::Forms::Form^, System::Action^>^ _retranslators = nullptr;

        static void RegisterBuiltInLocales();
        static void LoadLocaleFile(String^ code, Dictionary<String^, String^>^ target);
        static String^ ResolveFontForScript(String^ script);
    };
}
