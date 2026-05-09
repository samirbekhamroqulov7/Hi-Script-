#pragma once
// =============================================================
// HRM Clone — глобальная цветовая тема
// Разработчик: Hamroqulov Samirbek
// =============================================================

using namespace System;
using namespace System::Drawing;

namespace HiScript {

    public ref class Theme abstract sealed {
    public:
        // Фон
        static initonly Color Background     = Color::FromArgb(10, 14, 26);
        static initonly Color BackgroundAlt  = Color::FromArgb(15, 22, 38);
        static initonly Color Panel          = Color::FromArgb(20, 28, 46);
        static initonly Color PanelLight     = Color::FromArgb(28, 38, 58);

        // Акценты
        static initonly Color Accent         = Color::FromArgb(0, 255, 178);
        static initonly Color AccentDanger   = Color::FromArgb(255, 45, 120);
        static initonly Color AccentGold     = Color::FromArgb(255, 215, 0);
        static initonly Color AccentBlue     = Color::FromArgb(86, 156, 214);
        static initonly Color AccentOrange   = Color::FromArgb(255, 140, 0);

        // Текст
        static initonly Color TextPrimary    = Color::FromArgb(232, 244, 253);
        static initonly Color TextSecondary  = Color::FromArgb(120, 150, 180);
        static initonly Color TextMuted      = Color::FromArgb(60, 80, 100);

        // Inbox / Outbox
        static initonly Color InboxColor     = Color::FromArgb(0, 200, 100);
        static initonly Color OutboxColor    = Color::FromArgb(255, 100, 60);

        // Floor
        static initonly Color FloorCell      = Color::FromArgb(25, 40, 60);
        static initonly Color FloorBorder    = Color::FromArgb(0, 180, 130);
        static initonly Color FloorActive    = Color::FromArgb(255, 215, 0);

        // Worker
        static initonly Color WorkerFull     = Color::FromArgb(255, 140, 0);
        static initonly Color WorkerEmpty    = Color::FromArgb(80, 100, 120);

        // Кнопки команд
        static initonly Color BtnInbox       = Color::FromArgb(0, 160, 80);
        static initonly Color BtnOutbox      = Color::FromArgb(200, 70, 40);
        static initonly Color BtnCopy        = Color::FromArgb(60, 120, 200);
        static initonly Color BtnMath        = Color::FromArgb(160, 80, 200);
        static initonly Color BtnJump        = Color::FromArgb(200, 160, 0);

        // Активная строка кода
        static initonly Color CodeActive     = Color::FromArgb(60, 255, 215, 0);
        static initonly Color CodeNormal     = Color::FromArgb(18, 24, 40);

        // Приложение
        static initonly String^ AppName    = L"Human Resource Machine";
        static initonly String^ Developer  = L"Hamroqulov Samirbek";
        static initonly String^ AppVersion = L"2.0.0";
    };
}
