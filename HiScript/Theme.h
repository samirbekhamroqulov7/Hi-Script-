#pragma once
// =============================================================
// Hi Script! — глобальная цветовая тема (Neon Terminal RPG)
// Разработчик: Hamroqulov Samirbek
// =============================================================

using namespace System;
using namespace System::Drawing;

namespace HiScript {

    public ref class Theme abstract sealed {
    public:
        // Базовые цвета фонов
        static initonly Color Background      = Color::FromArgb(10, 14, 26);     // #0A0E1A
        static initonly Color BackgroundAlt   = Color::FromArgb(15, 22, 38);     // #0F1626
        static initonly Color Panel           = Color::FromArgb(20, 28, 46);     // #141C2E

        // Неоновые акценты
        static initonly Color AccentPrimary   = Color::FromArgb(0, 255, 178);    // #00FFB2 — главный неон
        static initonly Color AccentDanger    = Color::FromArgb(255, 45, 120);   // #FF2D78 — ошибки/опасность
        static initonly Color AccentGold      = Color::FromArgb(255, 215, 0);    // #FFD700 — награды
        static initonly Color AccentBlue      = Color::FromArgb(86, 156, 214);   // #569CD6 — info
        static initonly Color AccentPurple    = Color::FromArgb(197, 134, 192);  // #C586C0 — вспомогательный

        // Текст
        static initonly Color TextPrimary     = Color::FromArgb(232, 244, 253);  // #E8F4FD
        static initonly Color TextSecondary   = Color::FromArgb(90, 122, 154);   // #5A7A9A
        static initonly Color TextMuted       = Color::FromArgb(60, 80, 100);

        // Состояния глав/уровней
        static initonly Color StateLocked     = Color::FromArgb(60, 70, 90);
        static initonly Color StateCurrent    = Color::FromArgb(0, 255, 178);
        static initonly Color StateCompleted  = Color::FromArgb(255, 215, 0);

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
        static initonly String^ Developer   = "Hamroqulov Samirbek";
        static initonly String^ AppVersion  = "1.0.0";
    };
}
