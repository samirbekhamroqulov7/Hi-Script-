#include "ResultsForm.h"
#include "../Theme.h"
#include "../Localization/LocalizationManager.h"

using namespace System;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace System::Drawing::Text;
using namespace System::Windows::Forms;

namespace HiScript {

    ResultsForm::ResultsForm(PlayerProgress^ pp, String^ title, int score, int total, int xp) {
        _pp = pp; _title = title; _score = score; _total = total; _xp = xp;
        Text = Theme::AppName + " — " + LocalizationManager::T("results_title");
        Width = 720; Height = 520;
        StartPosition = FormStartPosition::CenterScreen;
        BackColor = Theme::Background;
        ForeColor = Theme::TextPrimary;
        FormBorderStyle = ::FormBorderStyle::FixedSingle;
        MaximizeBox = false;
        DoubleBuffered = true;
        SetStyle(ControlStyles::AllPaintingInWmPaint |
                 ControlStyles::UserPaint |
                 ControlStyles::OptimizedDoubleBuffer, true);
        Build();
        LocalizationManager::ApplyTo(this);
    }

    void ResultsForm::Build() {
        NeonButton^ btn = gcnew NeonButton();
        btn->Text = LocalizationManager::T("button_continue");
        btn->Glyph = L"→";
        btn->GlowColor = Theme::AccentPrimary;
        btn->Width = 240; btn->Height = 56;
        btn->Location = Point((Width - btn->Width) / 2, Height - 96);
        btn->Click += gcnew EventHandler(this, &ResultsForm::OnContinue);
        Controls->Add(btn);
    }

    void ResultsForm::OnPaint(PaintEventArgs^ e) {
        Form::OnPaint(e);
        Graphics^ g = e->Graphics;
        g->SmoothingMode = SmoothingMode::AntiAlias;
        g->TextRenderingHint = TextRenderingHint::ClearTypeGridFit;

        StringFormat^ sf = gcnew StringFormat();
        sf->Alignment = StringAlignment::Center;
        sf->LineAlignment = StringAlignment::Center;

        // Заголовок
        SolidBrush^ tb = gcnew SolidBrush(Theme::AccentPrimary);
        System::Drawing::Font^ tf = gcnew System::Drawing::Font("Segoe UI", 32, FontStyle::Bold);
        g->DrawString(_title, tf, tb, Rectangle(0, 32, Width, 60), sf);
        delete tf;

        // Score
        System::Drawing::Font^ scoreFont = gcnew System::Drawing::Font("Segoe UI", 56, FontStyle::Bold);
        SolidBrush^ scoreBrush = gcnew SolidBrush(Theme::AccentGold);
        String^ score = (_total > 0) ? String::Format("{0} / {1}", _score, _total) : LocalizationManager::T("done");
        g->DrawString(score, scoreFont, scoreBrush, Rectangle(0, 110, Width, 100), sf);
        delete scoreFont;

        // XP
        System::Drawing::Font^ xpFont = gcnew System::Drawing::Font("Cascadia Code", 22, FontStyle::Bold);
        SolidBrush^ xpBrush = gcnew SolidBrush(Theme::AccentPrimary);
        g->DrawString("+ " + _xp + " XP", xpFont, xpBrush, Rectangle(0, 230, Width, 40), sf);
        delete xpFont;

        // Текущий уровень
        System::Drawing::Font^ lvlFont = gcnew System::Drawing::Font("Segoe UI", 14);
        SolidBrush^ lvlBrush = gcnew SolidBrush(Theme::TextPrimary);
        g->DrawString(LocalizationManager::T("results_level", _pp->Player->Level, _pp->Player->Xp),
            lvlFont, lvlBrush, Rectangle(0, 290, Width, 30), sf);
        delete lvlFont;

        delete tb; delete scoreBrush; delete xpBrush; delete lvlBrush;
    }

    void ResultsForm::OnContinue(Object^ /*s*/, EventArgs^ /*e*/) { Close(); }
}
