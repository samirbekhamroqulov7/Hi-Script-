#pragma once
// =============================================================
// Hi Script! — глобальная настраиваемая цветовая тема.
// Теперь тема не статична: пользователь может выбрать стиль в настройках.
// =============================================================

using namespace System;
using namespace System::Drawing;
using namespace System::Windows::Forms;

namespace HiScript {

    public ref class Theme abstract sealed {
    public:
        // Текущая тема. Храним только id, цвета вычисляются через свойства ниже.
        static property String^ CurrentThemeId { String^ get() { return _themeId; } }

        static array<String^>^ ThemeIds() {
            return gcnew array<String^> { "duolingo", "neon", "ocean", "sakura", "sunset", "matrix" };
        }

        static String^ DisplayName(String^ id) {
            id = NormalizeThemeId(id);
            if (id == "duolingo") return "Duolingo Light";
            if (id == "ocean")  return "Ocean Breeze";
            if (id == "sakura") return "Sakura Glass";
            if (id == "sunset") return "Solar Sunset";
            if (id == "matrix") return "Green Matrix";
            return "Neon Terminal";
        }

        static void SetTheme(String^ id) {
            _themeId = NormalizeThemeId(id);
        }

        // Базовые цвета фонов
        static property Color Background      { Color get() { return Pick(0); } }
        static property Color BackgroundAlt   { Color get() { return Pick(1); } }
        static property Color Panel           { Color get() { return Pick(2); } }

        // Неоновые акценты
        static property Color AccentPrimary   { Color get() { return Pick(3); } }
        static property Color AccentDanger    { Color get() { return Pick(4); } }
        static property Color AccentGold      { Color get() { return Pick(5); } }
        static property Color AccentBlue      { Color get() { return Pick(6); } }
        static property Color AccentPurple    { Color get() { return Pick(7); } }

        // Текст
        static property Color TextPrimary     { Color get() { return Pick(8); } }
        static property Color TextSecondary   { Color get() { return Pick(9); } }
        static property Color TextMuted       { Color get() { return Pick(10); } }

        // Состояния глав/уровней
        static property Color StateLocked     { Color get() { return Pick(11); } }
        static property Color StateCurrent    { Color get() { return AccentPrimary; } }
        static property Color StateCompleted  { Color get() { return AccentGold; } }

        // Цвета кнопок для HRM игры
        static property Color BtnInbox        { Color get() { return Color::FromArgb(46, 125, 50); } }
        static property Color BtnOutbox       { Color get() { return Color::FromArgb(211, 47, 47); } }
        static property Color BtnCopy         { Color get() { return Color::FromArgb(25, 118, 210); } }
        static property Color BtnMath         { Color get() { return Color::FromArgb(123, 31, 162); } }
        static property Color BtnJump         { Color get() { return Color::FromArgb(245, 124, 0); } }

        // Дополнительные цвета для HRM игры
        static property Color PanelLight      { Color get() { return Color::FromArgb(30, 40, 60); } }
        static property Color CodeNormal      { Color get() { return Color::FromArgb(200, 200, 200); } }
        static property Color FloorCell       { Color get() { return Color::FromArgb(40, 50, 70); } }
        static property Color FloorBorder     { Color get() { return Color::FromArgb(100, 120, 140); } }
        static property Color FloorActive     { Color get() { return AccentPrimary; } }
        static property Color InboxColor      { Color get() { return Color::FromArgb(76, 175, 80); } }
        static property Color OutboxColor     { Color get() { return Color::FromArgb(244, 67, 54); } }
        static property Color WorkerEmpty     { Color get() { return Color::FromArgb(158, 158, 158); } }
        static property Color WorkerFull      { Color get() { return AccentGold; } }

        // Дополнительные цвета для мини-игр
        static property Color Accent          { Color get() { return AccentPrimary; } }
        static property Color Border          { Color get() { return Color::FromArgb(60, 70, 90); } }
        static property Color Text            { Color get() { return TextPrimary; } }
        static property Color Success         { Color get() { return AccentGold; } }
        static property Color Error           { Color get() { return AccentDanger; } }
        static property Color CellAlive       { Color get() { return AccentPrimary; } }
        static property Color GoalColor       { Color get() { return AccentDanger; } }
        static property Color DotColor        { Color get() { return AccentPrimary; } }
        static property Color RobotColor      { Color get() { return AccentBlue; } }
        static property Color PlayerColor     { Color get() { return AccentGold; } }
        static property Color EnemyColor      { Color get() { return AccentDanger; } }
        static property Color GridLine        { Color get() { return Color::FromArgb(80, 90, 100); } }

        // Шрифты (Duolingo-style: крупные, чистые)
        static property Font^ Heading         { Font^ get() { return gcnew Font("Segoe UI", 20, FontStyle::Bold); } }
        static property Font^ Normal          { Font^ get() { return gcnew Font("Segoe UI", 12); } }
        static property Font^ Big             { Font^ get() { return gcnew Font("Segoe UI", 36, FontStyle::Bold); } }
        static property Font^ Code            { Font^ get() { return gcnew Font("Cascadia Code", 13); } }
        static property Font^ Terminal        { Font^ get() { return gcnew Font("Cascadia Code", 12); } }

        // Методы стилизации
        static void StyleForm(Form^ form) {
            form->BackColor = Background;
            form->ForeColor = TextPrimary;
        }

        static void StyleButton(Button^ btn) {
            btn->FlatStyle = FlatStyle::Flat;
            btn->BackColor = AccentPrimary;
            btn->ForeColor = Color::White;
            btn->Font = gcnew Font("Segoe UI", 11, FontStyle::Bold);
            btn->FlatAppearance->BorderSize = 0;
            btn->FlatAppearance->BorderColor = AccentPrimary;
            btn->Cursor = Cursors::Hand;
            btn->Height = 52;
        }

        // Цвета языков программирования
        static Color GetLanguageColor(String^ langId) {
            if (langId == "cpp")        return Color::FromArgb(0, 85, 255);
            if (langId == "python")     return Color::FromArgb(255, 212, 59);
            if (langId == "java")       return Color::FromArgb(244, 134, 56);
            if (langId == "javascript") return Color::FromArgb(247, 223, 30);
            if (langId == "typescript") return Color::FromArgb(49, 120, 198);
            if (langId == "swift")      return Color::FromArgb(252, 109, 56);
            if (langId == "kotlin")     return Color::FromArgb(127, 82, 255);
            if (langId == "flutter")    return Color::FromArgb(2, 86, 158);
            if (langId == "go")         return Color::FromArgb(0, 173, 216);
            if (langId == "php")        return Color::FromArgb(119, 123, 180);
            return AccentPrimary;
        }

        // Названия приложения (использовать вместо хардкода)
        static initonly String^ AppName     = "Hi Script!";
        static initonly String^ Developer   = "Hamroqulov Samirbek, Avezjanov Bobur, Sultonov Husan";
        static initonly String^ AppVersion  = "1.0.0";

    private:
        static String^ _themeId = "duolingo";

        static String^ NormalizeThemeId(String^ id) {
            if (String::IsNullOrEmpty(id)) return "neon";
            String^ s = id->Trim()->ToLowerInvariant();
            for each (String^ known in ThemeIds()) {
                if (s == known) return s;
            }
            return "neon";
        }

        // slot: 0 background, 1 alt, 2 panel, 3 primary, 4 danger,
        //       5 gold, 6 blue, 7 purple, 8 text, 9 text2, 10 muted, 11 locked.
        static Color Pick(int slot) {
            String^ t = NormalizeThemeId(_themeId);

            if (t == "duolingo") {
                // Duolingo-style: white bg, green accent, clean & modern
                switch (slot) {
                    case 0:  return Color::FromArgb(255, 255, 255);   // Background: white
                    case 1:  return Color::FromArgb(245, 245, 245);   // Alt bg: light gray
                    case 2:  return Color::FromArgb(240, 240, 240);   // Panel: very light gray
                    case 3:  return Color::FromArgb(88, 204, 2);      // Primary: Duolingo green #58CC02
                    case 4:  return Color::FromArgb(255, 75, 75);     // Danger: red
                    case 5:  return Color::FromArgb(255, 200, 0);     // Gold: yellow
                    case 6:  return Color::FromArgb(28, 176, 246);    // Blue: sky blue
                    case 7:  return Color::FromArgb(206, 130, 255);   // Purple
                    case 8:  return Color::FromArgb(55, 55, 55);      // Text: dark gray
                    case 9:  return Color::FromArgb(120, 120, 120);   // Text secondary
                    case 10: return Color::FromArgb(175, 175, 175);   // Muted
                    default: return Color::FromArgb(220, 220, 220);   // Locked: light gray
                }
            }

            if (t == "ocean") {
                switch (slot) {
                    case 0:  return Color::FromArgb(7, 22, 34);
                    case 1:  return Color::FromArgb(10, 34, 52);
                    case 2:  return Color::FromArgb(16, 48, 70);
                    case 3:  return Color::FromArgb(64, 224, 208);
                    case 4:  return Color::FromArgb(255, 101, 132);
                    case 5:  return Color::FromArgb(255, 213, 79);
                    case 6:  return Color::FromArgb(76, 172, 255);
                    case 7:  return Color::FromArgb(139, 125, 255);
                    case 8:  return Color::FromArgb(235, 250, 255);
                    case 9:  return Color::FromArgb(126, 178, 205);
                    case 10: return Color::FromArgb(70, 105, 126);
                    default: return Color::FromArgb(56, 86, 106);
                }
            }

            if (t == "sakura") {
                switch (slot) {
                    case 0:  return Color::FromArgb(24, 15, 31);
                    case 1:  return Color::FromArgb(39, 24, 48);
                    case 2:  return Color::FromArgb(55, 33, 68);
                    case 3:  return Color::FromArgb(255, 128, 171);
                    case 4:  return Color::FromArgb(255, 82, 82);
                    case 5:  return Color::FromArgb(255, 214, 102);
                    case 6:  return Color::FromArgb(126, 214, 255);
                    case 7:  return Color::FromArgb(203, 153, 255);
                    case 8:  return Color::FromArgb(255, 242, 248);
                    case 9:  return Color::FromArgb(207, 150, 180);
                    case 10: return Color::FromArgb(132, 89, 112);
                    default: return Color::FromArgb(86, 59, 77);
                }
            }

            if (t == "sunset") {
                switch (slot) {
                    case 0:  return Color::FromArgb(23, 18, 28);
                    case 1:  return Color::FromArgb(45, 28, 40);
                    case 2:  return Color::FromArgb(67, 39, 50);
                    case 3:  return Color::FromArgb(255, 169, 77);
                    case 4:  return Color::FromArgb(255, 75, 110);
                    case 5:  return Color::FromArgb(255, 224, 130);
                    case 6:  return Color::FromArgb(93, 213, 255);
                    case 7:  return Color::FromArgb(255, 112, 214);
                    case 8:  return Color::FromArgb(255, 247, 233);
                    case 9:  return Color::FromArgb(211, 166, 132);
                    case 10: return Color::FromArgb(133, 99, 87);
                    default: return Color::FromArgb(92, 70, 76);
                }
            }

            if (t == "matrix") {
                switch (slot) {
                    case 0:  return Color::FromArgb(2, 8, 6);
                    case 1:  return Color::FromArgb(5, 18, 13);
                    case 2:  return Color::FromArgb(8, 32, 22);
                    case 3:  return Color::FromArgb(0, 255, 102);
                    case 4:  return Color::FromArgb(255, 67, 67);
                    case 5:  return Color::FromArgb(190, 255, 96);
                    case 6:  return Color::FromArgb(70, 255, 190);
                    case 7:  return Color::FromArgb(125, 255, 140);
                    case 8:  return Color::FromArgb(220, 255, 230);
                    case 9:  return Color::FromArgb(95, 174, 120);
                    case 10: return Color::FromArgb(54, 100, 72);
                    default: return Color::FromArgb(38, 75, 52);
                }
            }

            // Neon Terminal — исходный стиль.
            switch (slot) {
                case 0:  return Color::FromArgb(10, 14, 26);
                case 1:  return Color::FromArgb(15, 22, 38);
                case 2:  return Color::FromArgb(20, 28, 46);
                case 3:  return Color::FromArgb(0, 255, 178);
                case 4:  return Color::FromArgb(255, 45, 120);
                case 5:  return Color::FromArgb(255, 215, 0);
                case 6:  return Color::FromArgb(86, 156, 214);
                case 7:  return Color::FromArgb(197, 134, 192);
                case 8:  return Color::FromArgb(232, 244, 253);
                case 9:  return Color::FromArgb(90, 122, 154);
                case 10: return Color::FromArgb(60, 80, 100);
                default: return Color::FromArgb(60, 70, 90);
            }
        }
    };
}
