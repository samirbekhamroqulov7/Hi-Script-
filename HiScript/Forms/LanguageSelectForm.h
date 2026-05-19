#pragma once
// =============================================================
// Hi Script! — выбор языка программирования (10 карточек).
// Совместима с WinForms-дизайнером Visual Studio 2022.
// Разработчики: Hamroqulov Samirbek, Avezjanov Bobur, Sultonov Husan
// =============================================================

#include "../Data/PlayerProgress.h"
#include "../Data/ContentLoader.h"
#include "../Models/Language.h"
#include "../Controls/NeonButton.h"
#include "../Theme.h"
#include "../AppIcon.h"
#include "../Localization/LocalizationManager.h"
#include "ChapterMapForm.h"

namespace HiScript {

    using namespace System;
    using namespace System::ComponentModel;
    using namespace System::Collections;
    using namespace System::Collections::Generic;
    using namespace System::Drawing;
    using namespace System::Drawing::Drawing2D;
    using namespace System::Drawing::Text;
    using namespace System::Windows::Forms;

    /// <summary>
    /// Сводка для LanguageSelectForm
    /// </summary>
    public ref class LanguageSelectForm : public System::Windows::Forms::Form
    {
    public:
        // Конструктор для WinForms-дизайнера Visual Studio (в runtime не используется).
        LanguageSelectForm(void)
        {
            InitializeComponent();
            AppIcon::ApplyToForm(this);
        }

        LanguageSelectForm(PlayerProgress^ pp)
        {
            _pp = pp;
            InitializeComponent();
            BackColor = Theme::Background;
            ForeColor = Theme::TextPrimary;
            DoubleBuffered = true;
            SetStyle(ControlStyles::AllPaintingInWmPaint |
                     ControlStyles::UserPaint |
                     ControlStyles::OptimizedDoubleBuffer, true);
            Text = Theme::AppName + " — " + LocalizationManager::T("language_select_title");
            _title->Text = LocalizationManager::T("language_select_title");
            _hint->Text = LocalizationManager::T("language_select_hint");
            _btnBack->Text = LocalizationManager::T("button_back");
            _languages = ContentLoader::LoadAllLanguages();
            for each (Language^ lang in _languages) {
                _grid->Controls->Add(MakeCard(lang));
            }
            LocalizationManager::ApplyTo(this);
        }

    protected:
        ~LanguageSelectForm()
        {
            if (components)
            {
                delete components;
            }
        }

    private:
        PlayerProgress^                  _pp;
        List<Language^>^                 _languages;

        System::ComponentModel::IContainer^ components;

        // Контролы, видимые в дизайнере:
        System::Windows::Forms::Label^         _title;
        System::Windows::Forms::Label^         _hint;
        System::Windows::Forms::FlowLayoutPanel^ _grid;
        HiScript::NeonButton^                  _btnBack;

#pragma region Windows Form Designer generated code
        void InitializeComponent(void)
        {
            this->components = (gcnew System::ComponentModel::Container());
            this->_title = (gcnew System::Windows::Forms::Label());
            this->_hint = (gcnew System::Windows::Forms::Label());
            this->_grid = (gcnew System::Windows::Forms::FlowLayoutPanel());
            this->_btnBack = (gcnew HiScript::NeonButton());
            this->SuspendLayout();
            //
            // _title
            //
            this->_title->AutoSize = true;
            this->_title->Font = (gcnew System::Drawing::Font(L"Segoe UI", 22, System::Drawing::FontStyle::Bold));
            this->_title->ForeColor = System::Drawing::Color::FromArgb(0, 255, 178);
            this->_title->Location = System::Drawing::Point(40, 24);
            this->_title->Name = L"_title";
            this->_title->Size = System::Drawing::Size(280, 40);
            this->_title->TabIndex = 0;
            this->_title->Text = L"Выберите язык";
            //
            // _hint
            //
            this->_hint->AutoSize = true;
            this->_hint->Font = (gcnew System::Drawing::Font(L"Segoe UI", 11));
            this->_hint->ForeColor = System::Drawing::Color::FromArgb(90, 122, 154);
            this->_hint->Location = System::Drawing::Point(40, 70);
            this->_hint->Name = L"_hint";
            this->_hint->Size = System::Drawing::Size(280, 19);
            this->_hint->TabIndex = 1;
            this->_hint->Text = L"Все 10 языков доступны";
            //
            // _grid
            //
            this->_grid->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top
                | System::Windows::Forms::AnchorStyles::Bottom)
                | System::Windows::Forms::AnchorStyles::Left)
                | System::Windows::Forms::AnchorStyles::Right);
            this->_grid->AutoScroll = true;
            this->_grid->BackColor = System::Drawing::Color::FromArgb(10, 14, 26);
            this->_grid->Location = System::Drawing::Point(40, 110);
            this->_grid->Name = L"_grid";
            this->_grid->Size = System::Drawing::Size(1000, 510);
            this->_grid->TabIndex = 2;
            //
            // _btnBack
            //
            this->_btnBack->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom
                | System::Windows::Forms::AnchorStyles::Left));
            this->_btnBack->GlowColor = System::Drawing::Color::FromArgb(255, 45, 120);
            this->_btnBack->Glyph = L"←";
            this->_btnBack->Location = System::Drawing::Point(40, 640);
            this->_btnBack->Name = L"_btnBack";
            this->_btnBack->Size = System::Drawing::Size(200, 48);
            this->_btnBack->TabIndex = 3;
            this->_btnBack->Tag = L"__back__";
            this->_btnBack->Text = L"Назад";
            this->_btnBack->Click += gcnew System::EventHandler(this, &LanguageSelectForm::OnPickLanguage);
            //
            // LanguageSelectForm
            //
            this->AutoScaleDimensions = System::Drawing::SizeF(7, 15);
            this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
            this->BackColor = System::Drawing::Color::FromArgb(10, 14, 26);
            this->ClientSize = System::Drawing::Size(1080, 720);
            this->Controls->Add(this->_btnBack);
            this->Controls->Add(this->_grid);
            this->Controls->Add(this->_hint);
            this->Controls->Add(this->_title);
            this->ForeColor = System::Drawing::Color::FromArgb(232, 244, 253);
            this->Name = L"LanguageSelectForm";
            this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
            this->WindowState = System::Windows::Forms::FormWindowState::Maximized;
            this->Text = L"Hi Script! — Выбор языка";
            this->ResumeLayout(false);
            this->PerformLayout();
        }
#pragma endregion

        String^ LanguageIcon(String^ id)
        {
            if (id == "cpp") return L"⚙️";
            if (id == "python") return L"🐍";
            if (id == "java") return L"☕";
            if (id == "javascript") return L"JS";
            if (id == "typescript") return L"TS";
            if (id == "swift") return L"🦅";
            if (id == "kotlin") return L"🟣";
            if (id == "flutter") return L"💙";
            if (id == "go") return L"🐹";
            if (id == "php") return L"🐘";
            return L"💻";
        }

        Control^ MakeCard(Language^ lang)
        {
            Panel^ card = gcnew Panel();
            card->Width = 220; card->Height = 200;
            card->BackColor = Theme::Panel;
            card->Margin = System::Windows::Forms::Padding(8);
            card->Cursor = Cursors::Hand;
            card->Tag = lang->Id;

            Label^ icon = gcnew Label();
            icon->Text = LanguageIcon(lang->Id);
            icon->Font = gcnew System::Drawing::Font(L"Segoe UI Emoji", 42, FontStyle::Bold);
            icon->ForeColor = lang->AccentColor();
            icon->AutoSize = false;
            icon->Width = card->Width;
            icon->Height = 86;
            icon->TextAlign = ContentAlignment::MiddleCenter;
            icon->Location = System::Drawing::Point(0, 20);
            card->Controls->Add(icon);

            Label^ name = gcnew Label();
            name->Text = lang->Name;
            name->Font = gcnew System::Drawing::Font(L"Segoe UI", 10, FontStyle::Bold);
            name->ForeColor = Theme::TextSecondary;
            name->AutoSize = false;
            name->Width = card->Width;
            name->Height = 24;
            name->TextAlign = ContentAlignment::MiddleCenter;
            name->Location = System::Drawing::Point(0, 108);
            card->Controls->Add(name);

            Label^ chapters = gcnew Label();
            chapters->Text = lang->Chapters->Count + " " + LocalizationManager::T("chapters");
            chapters->Font = gcnew System::Drawing::Font(L"Segoe UI", 10);
            chapters->ForeColor = Theme::TextSecondary;
            chapters->AutoSize = false;
            chapters->Width = card->Width;
            chapters->TextAlign = ContentAlignment::MiddleCenter;
            chapters->Location = System::Drawing::Point(0, 140);
            card->Controls->Add(chapters);

            HiScript::NeonButton^ btn = gcnew HiScript::NeonButton();
            btn->Text = L"▶";
            btn->Glyph = LanguageIcon(lang->Id);
            btn->GlowColor = lang->AccentColor();
            btn->Width = 180;
            btn->Height = 36;
            btn->Location = System::Drawing::Point(20, 156);
            btn->Tag = lang->Id;
            btn->Click += gcnew System::EventHandler(this, &LanguageSelectForm::OnPickLanguage);
            card->Controls->Add(btn);

            return card;
        }

        System::Void OnPickLanguage(System::Object^ sender, System::EventArgs^ /*e*/)
        {
            Control^ ctrl = (Control^)sender;
            String^ id = (String^)ctrl->Tag;
            if (id == "__back__") { Close(); return; }
            for each (Language^ l in _languages) {
                if (l->Id == id) {
                    _pp->Hero->FavoriteLanguage = id;
                    _pp->Save();
                    ChapterMapForm^ f = gcnew ChapterMapForm(_pp, l);
                    Hide();
                    f->ShowDialog();
                    Show();
                    return;
                }
            }
        }
    };
}
