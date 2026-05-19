#pragma once
// =============================================================
// Hi Script! — экран результатов (после квиза/практики).
// Совместима с WinForms-дизайнером Visual Studio 2022.
// Разработчики: Hamroqulov Samirbek, Avezjanov Bobur, Sultonov Husan
// =============================================================

#include "../Data/PlayerProgress.h"
#include "../Controls/NeonButton.h"
#include "../Theme.h"
#include "../AppIcon.h"
#include "../Localization/LocalizationManager.h"

namespace HiScript {

    using namespace System;
    using namespace System::ComponentModel;
    using namespace System::Collections;
    using namespace System::Drawing;
    using namespace System::Drawing::Drawing2D;
    using namespace System::Drawing::Text;
    using namespace System::Windows::Forms;

    /// <summary>
    /// Сводка для ResultsForm
    /// </summary>
    public ref class ResultsForm : public System::Windows::Forms::Form
    {
    public:
        // Конструктор для WinForms-дизайнера Visual Studio (в runtime не используется).
        ResultsForm(void)
        {
            InitializeComponent();
            AppIcon::ApplyToForm(this);
        }

        ResultsForm(PlayerProgress^ pp, String^ title, int score, int total, int xp)
        {
            _pp = pp;
            _title = title;
            _score = score;
            _total = total;
            _xp = xp;
            InitializeComponent();
            DoubleBuffered = true;
            SetStyle(ControlStyles::AllPaintingInWmPaint |
                     ControlStyles::UserPaint |
                     ControlStyles::OptimizedDoubleBuffer, true);
            BackColor = Theme::Background;
            ForeColor = Theme::TextPrimary;
            Text = Theme::AppName + " — " + LocalizationManager::T("results_title");
            _btnContinue->Text = LocalizationManager::T("button_continue");
            LocalizationManager::ApplyTo(this);
        }

    protected:
        ~ResultsForm()
        {
            if (components)
            {
                delete components;
            }
        }

        virtual void OnPaint(PaintEventArgs^ e) override
        {
            Form::OnPaint(e);
            Graphics^ g = e->Graphics;
            g->SmoothingMode = SmoothingMode::AntiAlias;
            g->TextRenderingHint = TextRenderingHint::ClearTypeGridFit;

            StringFormat^ sf = gcnew StringFormat();
            sf->Alignment = StringAlignment::Center;
            sf->LineAlignment = StringAlignment::Center;

            SolidBrush^ tb = gcnew SolidBrush(Theme::AccentPrimary);
            System::Drawing::Font^ tf = gcnew System::Drawing::Font(L"Segoe UI", 32, FontStyle::Bold);
            g->DrawString(_title, tf, tb, System::Drawing::Rectangle(0, 32, Width, 60), sf);
            delete tf;

            System::Drawing::Font^ scoreFont = gcnew System::Drawing::Font(L"Segoe UI", 56, FontStyle::Bold);
            SolidBrush^ scoreBrush = gcnew SolidBrush(Theme::AccentGold);
            String^ score = (_total > 0) ? String::Format("{0} / {1}", _score, _total) : LocalizationManager::T("done");
            g->DrawString(score, scoreFont, scoreBrush, System::Drawing::Rectangle(0, 110, Width, 100), sf);
            delete scoreFont;

            System::Drawing::Font^ xpFont = gcnew System::Drawing::Font(L"Cascadia Code", 22, FontStyle::Bold);
            SolidBrush^ xpBrush = gcnew SolidBrush(Theme::AccentPrimary);
            g->DrawString("+ " + _xp + " XP", xpFont, xpBrush, System::Drawing::Rectangle(0, 230, Width, 40), sf);
            delete xpFont;

            System::Drawing::Font^ lvlFont = gcnew System::Drawing::Font(L"Segoe UI", 14);
            SolidBrush^ lvlBrush = gcnew SolidBrush(Theme::TextPrimary);
            // v145: int -> Object^ требует явного boxing через cast.
            g->DrawString(LocalizationManager::T("results_level",
                    (Object^)_pp->Hero->Level, (Object^)_pp->Hero->Xp),
                lvlFont, lvlBrush, System::Drawing::Rectangle(0, 290, Width, 30), sf);
            delete lvlFont;

            delete tb; delete scoreBrush; delete xpBrush; delete lvlBrush;
        }

    private:
        PlayerProgress^ _pp;
        String^         _title;
        int             _score;
        int             _total;
        int             _xp;

        System::ComponentModel::IContainer^ components;
        HiScript::NeonButton^               _btnContinue;

#pragma region Windows Form Designer generated code
        void InitializeComponent(void)
        {
            this->components = (gcnew System::ComponentModel::Container());
            this->_btnContinue = (gcnew HiScript::NeonButton());
            this->SuspendLayout();
            //
            // _btnContinue
            //
            this->_btnContinue->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom));
            this->_btnContinue->GlowColor = System::Drawing::Color::FromArgb(0, 255, 178);
            this->_btnContinue->Glyph = L"→";
            this->_btnContinue->Location = System::Drawing::Point(240, 408);
            this->_btnContinue->Name = L"_btnContinue";
            this->_btnContinue->Size = System::Drawing::Size(240, 56);
            this->_btnContinue->TabIndex = 0;
            this->_btnContinue->Text = L"Продолжить";
            this->_btnContinue->Click += gcnew System::EventHandler(this, &ResultsForm::OnContinue);
            //
            // ResultsForm
            //
            this->AutoScaleDimensions = System::Drawing::SizeF(7, 15);
            this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
            this->BackColor = System::Drawing::Color::FromArgb(10, 14, 26);
            this->ClientSize = System::Drawing::Size(720, 500);
            this->Controls->Add(this->_btnContinue);
            this->ForeColor = System::Drawing::Color::FromArgb(232, 244, 253);
            this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::Sizable;
            this->MaximizeBox = true;
            this->Name = L"ResultsForm";
            this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
            this->WindowState = System::Windows::Forms::FormWindowState::Maximized;
            this->Text = L"Hi Script!";
            this->ResumeLayout(false);
        }
#pragma endregion

        System::Void OnContinue(System::Object^ /*s*/, System::EventArgs^ /*e*/) { Close(); }
    };
}
