#pragma once
// =============================================================
// HRM Clone — SplashForm (экран-заставка)
// Разработчик: Hamroqulov Samirbek
// =============================================================

using namespace System;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace System::Windows::Forms;

#include "../Theme.h"

namespace HiScript {

    ref class LevelSelectForm;   // forward

    public ref class SplashForm : public Form {
    public:
        SplashForm() { InitializeComponent(); }

    protected:
        ~SplashForm() { if (components) delete components; }

    private:
        System::ComponentModel::IContainer^ components;
        Timer^   glowTimer;
        float    glowPhase;
        Button^  btnPlay;
        Label^   lblTitle;
        Label^   lblSubtitle;
        Label^   lblAuthor;

        void InitializeComponent() {
            components = gcnew System::ComponentModel::Container();
            this->SuspendLayout();

            this->Text            = Theme::AppName;
            this->Size            = System::Drawing::Size(700, 500);
            this->StartPosition   = FormStartPosition::CenterScreen;
            this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;
            this->MaximizeBox     = false;
            this->BackColor       = Theme::Background;
            this->DoubleBuffered  = true;

            // Title
            lblTitle = gcnew Label();
            lblTitle->Text      = L"HUMAN RESOURCE\nMACHINE";
            lblTitle->Font      = gcnew Drawing::Font("Consolas", 32, FontStyle::Bold);
            lblTitle->ForeColor = Theme::Accent;
            lblTitle->BackColor = Color::Transparent;
            lblTitle->AutoSize  = false;
            lblTitle->TextAlign = ContentAlignment::MiddleCenter;
            lblTitle->Size      = System::Drawing::Size(660, 160);
            lblTitle->Location  = Point(20, 50);

            // Subtitle
            lblSubtitle = gcnew Label();
            lblSubtitle->Text      = L"Программируй. Оптимизируй. Побеждай.";
            lblSubtitle->Font      = gcnew Drawing::Font("Segoe UI", 14, FontStyle::Italic);
            lblSubtitle->ForeColor = Theme::TextSecondary;
            lblSubtitle->BackColor = Color::Transparent;
            lblSubtitle->AutoSize  = false;
            lblSubtitle->TextAlign = ContentAlignment::MiddleCenter;
            lblSubtitle->Size      = System::Drawing::Size(660, 30);
            lblSubtitle->Location  = Point(20, 220);

            // Play button
            btnPlay = gcnew Button();
            btnPlay->Text      = L"▶  ИГРАТЬ";
            btnPlay->Font      = gcnew Drawing::Font("Consolas", 18, FontStyle::Bold);
            btnPlay->ForeColor = Theme::Background;
            btnPlay->BackColor = Theme::Accent;
            btnPlay->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            btnPlay->FlatAppearance->BorderSize = 0;
            btnPlay->Size      = System::Drawing::Size(260, 60);
            btnPlay->Location  = Point(220, 290);
            btnPlay->Cursor    = Cursors::Hand;
            btnPlay->Click    += gcnew EventHandler(this, &SplashForm::OnPlayClick);

            // Author
            lblAuthor = gcnew Label();
            lblAuthor->Text      = String::Format(L"by {0}  •  v{1}", Theme::Developer, Theme::AppVersion);
            lblAuthor->Font      = gcnew Drawing::Font("Segoe UI", 10);
            lblAuthor->ForeColor = Theme::TextMuted;
            lblAuthor->BackColor = Color::Transparent;
            lblAuthor->AutoSize  = false;
            lblAuthor->TextAlign = ContentAlignment::MiddleCenter;
            lblAuthor->Size      = System::Drawing::Size(660, 25);
            lblAuthor->Location  = Point(20, 420);

            this->Controls->Add(lblTitle);
            this->Controls->Add(lblSubtitle);
            this->Controls->Add(btnPlay);
            this->Controls->Add(lblAuthor);

            // Glow animation
            glowPhase = 0;
            glowTimer = gcnew Timer(components);
            glowTimer->Interval = 50;
            glowTimer->Tick += gcnew EventHandler(this, &SplashForm::OnGlowTick);
            glowTimer->Start();

            this->ResumeLayout(false);
        }

        void OnGlowTick(Object^, EventArgs^) {
            glowPhase += 0.05f;
            if (glowPhase > 6.2832f) glowPhase -= 6.2832f;
            int alpha = (int)(180 + 75 * Math::Sin(glowPhase));
            if (alpha > 255) alpha = 255;
            if (alpha < 100) alpha = 100;
            lblTitle->ForeColor = Color::FromArgb(alpha, Theme::Accent.R, Theme::Accent.G, Theme::Accent.B);
        }

        void OnPlayClick(Object^, EventArgs^);
    };
}
