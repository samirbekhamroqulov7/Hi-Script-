#include "AchievementToast.h"
#include "../Theme.h"
#include "../Services/SoundService.h"

using namespace System;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace System::Drawing::Text;
using namespace System::Windows::Forms;

namespace HiScript {

    AchievementToast::AchievementToast(Achievement^ ach, String^ title, String^ desc) {
        _ach = ach;
        _title = title;
        _desc = desc;
        _phase = 0;
        _ticks = 0;

        FormBorderStyle = ::FormBorderStyle::None;
        StartPosition = FormStartPosition::Manual;
        ShowInTaskbar = false;
        TopMost = true;
        BackColor = Theme::Panel;
        Width = 360;
        Height = 90;
        Opacity = 0.0;
        SetStyle(ControlStyles::AllPaintingInWmPaint |
                 ControlStyles::UserPaint |
                 ControlStyles::OptimizedDoubleBuffer, true);

        Rectangle screen = Screen::PrimaryScreen->WorkingArea;
        _targetX = screen.Right - Width - 24;
        Left = screen.Right + 16;
        Top = screen.Bottom - Height - 24;

        _move = gcnew Timer();
        _move->Interval = 16;
        _move->Tick += gcnew EventHandler(this, &AchievementToast::OnMove);
        _move->Start();

        _life = gcnew Timer();
        _life->Interval = 100;
        _life->Tick += gcnew EventHandler(this, &AchievementToast::OnLife);
        _life->Start();

        SoundService::Achievement();
    }

    void AchievementToast::Show(Form^ /*ownerScreen*/, Achievement^ ach, String^ title, String^ desc) {
        AchievementToast^ t = gcnew AchievementToast(ach, title, desc);
        t->Show();
    }

    void AchievementToast::OnMove(Object^ /*s*/, EventArgs^ /*e*/) {
        if (_phase == 0) {
            int delta = _targetX - Left;
            if (Math::Abs(delta) <= 2) { Left = _targetX; _phase = 1; _ticks = 0; }
            else { Left += (int)(delta * 0.18); }
            Opacity = Math::Min(1.0, Opacity + 0.08);
        }
        else if (_phase == 2) {
            Left += 24;
            Opacity = Math::Max(0.0, Opacity - 0.06);
            if (Opacity <= 0.02) {
                _move->Stop();
                _life->Stop();
                Close();
            }
        }
    }

    void AchievementToast::OnLife(Object^ /*s*/, EventArgs^ /*e*/) {
        if (_phase != 1) return;
        _ticks++;
        if (_ticks > 40) { _phase = 2; }
    }

    void AchievementToast::OnPaint(PaintEventArgs^ e) {
        Graphics^ g = e->Graphics;
        g->SmoothingMode = SmoothingMode::AntiAlias;
        g->TextRenderingHint = TextRenderingHint::ClearTypeGridFit;

        Rectangle rect = ClientRectangle;
        // Фон
        g->FillRectangle(gcnew SolidBrush(Theme::Panel), rect);
        // Левая полоса акцента
        g->FillRectangle(gcnew SolidBrush(Theme::AccentGold), 0, 0, 6, Height);
        // Рамка
        Pen^ border = gcnew Pen(Theme::AccentGold, 1.0f);
        g->DrawRectangle(border, 0, 0, Width - 1, Height - 1);
        delete border;

        // Иконка
        SolidBrush^ iconBrush = gcnew SolidBrush(Theme::AccentGold);
        System::Drawing::Font^ iconFont = gcnew System::Drawing::Font("Segoe UI Emoji", 24);
        String^ icon = (_ach != nullptr && _ach->Icon != nullptr) ? _ach->Icon : L"🏆";
        g->DrawString(icon, iconFont, iconBrush, 16, 22);
        delete iconFont; delete iconBrush;

        // Заголовок
        SolidBrush^ tb = gcnew SolidBrush(Theme::AccentGold);
        System::Drawing::Font^ tf = gcnew System::Drawing::Font("Segoe UI", 11, FontStyle::Bold);
        g->DrawString(_title, tf, tb, 70, 12);
        delete tf;

        // Описание
        SolidBrush^ db = gcnew SolidBrush(Theme::TextPrimary);
        System::Drawing::Font^ df = gcnew System::Drawing::Font("Segoe UI", 9);
        Rectangle descR = Rectangle(70, 36, Width - 80, Height - 40);
        g->DrawString(_desc, df, db, descR);
        delete df; delete db; delete tb;
    }
}
