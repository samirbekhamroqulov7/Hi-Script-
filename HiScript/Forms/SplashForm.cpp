#include "SplashForm.h"
#include "ProfileForm.h"
#include "../Theme.h"
#include "../Localization/LocalizationManager.h"

using namespace System;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace System::Drawing::Text;
using namespace System::Windows::Forms;

namespace HiScript {

    SplashForm::SplashForm() {
        Text = Theme::AppName;
        FormBorderStyle = ::FormBorderStyle::None;
        StartPosition = FormStartPosition::CenterScreen;
        BackColor = Theme::Background;
        Width = 720;
        Height = 460;
        DoubleBuffered = true;
        SetStyle(ControlStyles::AllPaintingInWmPaint |
                 ControlStyles::UserPaint |
                 ControlStyles::OptimizedDoubleBuffer, true);
        _progress = 0;

        _bg = gcnew MatrixBackground();
        _bg->Dock = DockStyle::Fill;
        Controls->Add(_bg);

        _bar = gcnew NeonProgressBar();
        _bar->Width = 540; _bar->Height = 28;
        _bar->Maximum = 100;
        _bar->GlowColor = Theme::AccentPrimary;
        _bar->Location = Point((Width - _bar->Width) / 2, Height - 80);
        _bar->Anchor = AnchorStyles::Bottom;
        Controls->Add(_bar);
        _bar->BringToFront();

        _loadTimer = gcnew Timer();
        _loadTimer->Interval = 32;
        _loadTimer->Tick += gcnew EventHandler(this, &SplashForm::OnLoadTick);
        _loadTimer->Start();
        LocalizationManager::ApplyTo(this);
    }

    void SplashForm::OnLoadTick(Object^ /*s*/, EventArgs^ /*e*/) {
        _progress += 2;
        if (_progress > 100) _progress = 100;
        _bar->Value = _progress;
        Invalidate(false);
        if (_progress >= 100) {
            _loadTimer->Stop();
            ProfileForm^ pf = gcnew ProfileForm();
            this->Hide();
            if (pf->ShowDialog() == ::DialogResult::Cancel) {
                Application::Exit();
            }
            this->Close();
        }
    }

    void SplashForm::OnPaint(PaintEventArgs^ e) {
        Form::OnPaint(e);
        Graphics^ g = e->Graphics;
        g->TextRenderingHint = TextRenderingHint::AntiAliasGridFit;

        // Логотип
        System::Drawing::Font^ logoFont = gcnew System::Drawing::Font("Segoe UI", 56, FontStyle::Bold);
        SolidBrush^ logoBrush = gcnew SolidBrush(Theme::AccentPrimary);
        StringFormat^ sf = gcnew StringFormat();
        sf->Alignment = StringAlignment::Center;
        sf->LineAlignment = StringAlignment::Center;
        Rectangle title(0, 80, Width, 90);
        // Свечение
        for (int i = 6; i >= 1; i--) {
            int alpha = 30 - i * 3;
            if (alpha < 0) alpha = 0;
            SolidBrush^ glow = gcnew SolidBrush(Color::FromArgb(alpha, 0, 255, 178));
            for (int dx = -i; dx <= i; dx += i) {
                for (int dy = -i; dy <= i; dy += i) {
                    Rectangle r(title.X + dx, title.Y + dy, title.Width, title.Height);
                    g->DrawString(Theme::AppName, logoFont, glow, r, sf);
                }
            }
            delete glow;
        }
        g->DrawString(Theme::AppName, logoFont, logoBrush, title, sf);
        delete logoFont; delete logoBrush;

        // Подзаголовок
        System::Drawing::Font^ subFont = gcnew System::Drawing::Font("Segoe UI", 12);
        SolidBrush^ subBrush = gcnew SolidBrush(Theme::TextPrimary);
        Rectangle sub(0, 180, Width, 24);
        g->DrawString(LocalizationManager::T("splash_subtitle"), subFont, subBrush, sub, sf);

        // Автор
        System::Drawing::Font^ devFont = gcnew System::Drawing::Font("Cascadia Code", 9);
        SolidBrush^ devBrush = gcnew SolidBrush(Theme::TextSecondary);
        Rectangle dev(0, 210, Width, 18);
        g->DrawString("by " + Theme::Developer + " — v" + Theme::AppVersion, devFont, devBrush, dev, sf);

        // Подсказка
        Rectangle hint(0, Height - 40, Width, 24);
        g->DrawString(LocalizationManager::T("splash_loading"), subFont, devBrush, hint, sf);

        delete subFont; delete subBrush;
        delete devFont; delete devBrush;
    }
}
