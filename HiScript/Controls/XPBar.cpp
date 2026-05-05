#include "XPBar.h"
#include "../Theme.h"
#include "../Localization/LocalizationManager.h"

using namespace System;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace System::Drawing::Text;
using namespace System::Windows::Forms;

namespace HiScript {

    XPBar::XPBar() {
        _player = nullptr;
        SetStyle(
            ControlStyles::AllPaintingInWmPaint |
            ControlStyles::UserPaint |
            ControlStyles::OptimizedDoubleBuffer |
            ControlStyles::ResizeRedraw |
            ControlStyles::SupportsTransparentBackColor, true);
        BackColor = Color::Transparent;
        Width = 260; Height = 72;
        Font = gcnew System::Drawing::Font("Segoe UI", 9);
    }

    void XPBar::OnPaint(PaintEventArgs^ e) {
        Graphics^ g = e->Graphics;
        g->SmoothingMode = SmoothingMode::AntiAlias;
        g->TextRenderingHint = TextRenderingHint::ClearTypeGridFit;

        if (_player == nullptr) return;

        // Уровень
        String^ lvlText = "Lv " + _player->Level;
        SolidBrush^ b1 = gcnew SolidBrush(Theme::AccentGold);
        System::Drawing::Font^ lvlFont = gcnew System::Drawing::Font("Segoe UI", 14, FontStyle::Bold);
        g->DrawString(lvlText, lvlFont, b1, 4, 0);

        // Название уровня
        array<String^>^ keys = Player::LevelTitleKeys();
        int idx = Math::Max(0, Math::Min(keys->Length - 1, _player->Level - 1));
        String^ title = LocalizationManager::T(keys[idx]);
        SolidBrush^ b2 = gcnew SolidBrush(Theme::TextPrimary);
        g->DrawString(title, Font, b2, 64, 8);

        // XP-бар
        array<int>^ th = Player::XpThresholds();
        int curIdx = Math::Max(0, Math::Min(th->Length - 1, _player->Level - 1));
        int nextIdx = Math::Min(th->Length - 1, curIdx + 1);
        int curStart = th[curIdx];
        int curEnd = th[nextIdx];
        int range = Math::Max(1, curEnd - curStart);
        int filled = Math::Max(0, _player->Xp - curStart);
        double pct = Math::Min(1.0, (double)filled / range);

        Rectangle barRect(4, 36, Width - 8, 20);
        g->FillRectangle(gcnew SolidBrush(Theme::BackgroundAlt), barRect);
        int fillW = (int)(barRect.Width * pct);
        LinearGradientBrush^ grad = gcnew LinearGradientBrush(
            Point(barRect.X, barRect.Y), Point(barRect.X + barRect.Width, barRect.Y),
            Color::FromArgb(180, 0, 255, 178), Color::FromArgb(255, 255, 215, 0));
        g->FillRectangle(grad, barRect.X, barRect.Y, fillW, barRect.Height);
        delete grad;
        Pen^ p = gcnew Pen(Theme::AccentPrimary, 1.0f);
        g->DrawRectangle(p, barRect);
        delete p;

        // Подпись прогресса
        String^ progress = String::Format("{0} / {1} XP", filled, range);
        StringFormat^ sf = gcnew StringFormat();
        sf->Alignment = StringAlignment::Center;
        sf->LineAlignment = StringAlignment::Center;
        SolidBrush^ b3 = gcnew SolidBrush(Theme::TextPrimary);
        g->DrawString(progress, Font, b3, barRect, sf);

        delete b1; delete b2; delete b3; delete lvlFont;
    }
}
