#pragma once
// =============================================================
// Hi Script! — карта глав выбранного языка.
// Совместима с WinForms-дизайнером Visual Studio 2022.
// Разработчики: Hamroqulov Samirbek, Avezjanov Bobur, Sultonov Husan
// =============================================================

#include "../Data/PlayerProgress.h"
#include "../Models/Language.h"
#include "../Controls/NeonButton.h"
#include "../Controls/NeonProgressBar.h"
#include "../Theme.h"
#include "../AppIcon.h"
#include "../Localization/LocalizationManager.h"
#include "LessonPathForm.h"

namespace HiScript {

    using namespace System;
    using namespace System::ComponentModel;
    using namespace System::Collections;
    using namespace System::Drawing;
    using namespace System::Windows::Forms;

    /// <summary>
    /// Сводка для ChapterMapForm
    /// </summary>
    public ref class ChapterMapForm : public System::Windows::Forms::Form
    {
    public:
        // Конструктор для WinForms-дизайнера Visual Studio (в runtime не используется).
        ChapterMapForm(void)
        {
            InitializeComponent();
            AppIcon::ApplyToForm(this);
        }

        ChapterMapForm(PlayerProgress^ pp, Language^ lang)
        {
            _pp = pp;
            _lang = lang;
            InitializeComponent();
            BackColor = Theme::Background;
            ForeColor = Theme::TextPrimary;
            Text = Theme::AppName + " — " + lang->Name;
            _title->Text = lang->Name + ": " + LocalizationManager::T("chapters_title");
            _title->ForeColor = lang->AccentColor();
            _btnBack->Text = LocalizationManager::T("button_back");

            int idx = 0;
            for each (Chapter^ ch in _lang->Chapters) {
                _grid->Controls->Add(MakeChapterCard(ch, idx++));
            }
            LocalizationManager::ApplyTo(this);
        }

    protected:
        ~ChapterMapForm()
        {
            if (components)
            {
                delete components;
            }
        }

    private:
        PlayerProgress^ _pp;
        Language^       _lang;

        System::ComponentModel::IContainer^      components;
        System::Windows::Forms::Label^           _title;
        System::Windows::Forms::FlowLayoutPanel^ _grid;
        HiScript::NeonButton^                    _btnBack;

#pragma region Windows Form Designer generated code
        void InitializeComponent(void)
        {
            this->components = (gcnew System::ComponentModel::Container());
            this->_title = (gcnew System::Windows::Forms::Label());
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
            this->_title->Text = L"Главы";
            //
            // _grid
            //
            this->_grid->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top
                | System::Windows::Forms::AnchorStyles::Bottom)
                | System::Windows::Forms::AnchorStyles::Left)
                | System::Windows::Forms::AnchorStyles::Right);
            this->_grid->AutoScroll = true;
            this->_grid->BackColor = System::Drawing::Color::FromArgb(10, 14, 26);
            this->_grid->Location = System::Drawing::Point(40, 80);
            this->_grid->Name = L"_grid";
            this->_grid->Size = System::Drawing::Size(1000, 540);
            this->_grid->TabIndex = 1;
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
            this->_btnBack->TabIndex = 2;
            this->_btnBack->Tag = L"__back__";
            this->_btnBack->Text = L"Назад";
            this->_btnBack->Click += gcnew System::EventHandler(this, &ChapterMapForm::OnPickChapter);
            //
            // ChapterMapForm
            //
            this->AutoScaleDimensions = System::Drawing::SizeF(7, 15);
            this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
            this->BackColor = System::Drawing::Color::FromArgb(10, 14, 26);
            this->ClientSize = System::Drawing::Size(1080, 720);
            this->Controls->Add(this->_btnBack);
            this->Controls->Add(this->_grid);
            this->Controls->Add(this->_title);
            this->ForeColor = System::Drawing::Color::FromArgb(232, 244, 253);
            this->Name = L"ChapterMapForm";
            this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
            this->WindowState = System::Windows::Forms::FormWindowState::Maximized;
            this->Text = L"Hi Script!";
            this->ResumeLayout(false);
            this->PerformLayout();
        }
#pragma endregion

        Control^ MakeChapterCard(Chapter^ ch, int idx)
        {
            // Chapter is locked if previous chapter has < 50% completion
            bool locked = false;
            if (idx > 0) {
                Chapter^ prev = _lang->Chapters[idx - 1];
                locked = (prev->Progress(_pp->CompletedLessons) < 0.5);
            }

            Panel^ card = gcnew Panel();
            card->Width = 300; card->Height = 220;
            card->BackColor = locked ? Color::FromArgb(18, 20, 28) : Theme::Panel;
            card->Margin = System::Windows::Forms::Padding(10);

            Label^ num = gcnew Label();
            num->Text = locked ? L"🔒 " + LocalizationManager::T("chapter_n", (Object^)(idx + 1))
                               : LocalizationManager::T("chapter_n", (Object^)(idx + 1));
            num->Font = gcnew System::Drawing::Font(L"Cascadia Code", 11, FontStyle::Bold);
            num->ForeColor = locked ? Color::FromArgb(60, 65, 75) : Theme::AccentGold;
            num->AutoSize = true;
            num->Location = System::Drawing::Point(16, 12);
            card->Controls->Add(num);

            Label^ title = gcnew Label();
            title->Text = ch->Title;
            title->Font = gcnew System::Drawing::Font(L"Segoe UI", 14, locked ? FontStyle::Italic : FontStyle::Bold);
            title->ForeColor = locked ? Color::FromArgb(70, 80, 90) : Theme::TextPrimary;
            title->AutoSize = false;
            title->Width = card->Width - 32;
            title->Height = 60;
            title->Location = System::Drawing::Point(16, 36);
            card->Controls->Add(title);

            Label^ stats = gcnew Label();
            int compLessons = ch->CompletedLessonCount(_pp->CompletedLessons);
            stats->Text = locked ? LocalizationManager::T("chapter_locked")
                                 : String::Format("{0}/{1} {2}", compLessons, ch->Lessons->Count, LocalizationManager::T("lessons"));
            stats->Font = gcnew System::Drawing::Font(L"Segoe UI", 10);
            stats->ForeColor = locked ? Color::FromArgb(60, 65, 75) : Theme::TextSecondary;
            stats->AutoSize = true;
            stats->Location = System::Drawing::Point(16, 100);
            card->Controls->Add(stats);

            HiScript::NeonProgressBar^ bar = gcnew HiScript::NeonProgressBar();
            bar->Value = locked ? 0 : (int)(ch->Progress(_pp->CompletedLessons) * 100);
            bar->Width = card->Width - 32;
            bar->Height = 20;
            bar->Location = System::Drawing::Point(16, 130);
            bar->GlowColor = locked ? Color::FromArgb(40, 45, 55) :
                             ch->IsCompleted(_pp->CompletedLessons) ? Theme::AccentGold : Theme::AccentPrimary;
            card->Controls->Add(bar);

            HiScript::NeonButton^ btn = gcnew HiScript::NeonButton();
            if (locked) {
                btn->Text = L"🔒 " + LocalizationManager::T("button_locked");
                btn->GlowColor = Color::FromArgb(50, 55, 65);
                btn->Enabled = false;
            } else {
                btn->Text = LocalizationManager::T("button_open");
                btn->GlowColor = Theme::AccentPrimary;
                btn->Tag = ch->Id;
                btn->Click += gcnew System::EventHandler(this, &ChapterMapForm::OnPickChapter);
            }
            btn->Width = card->Width - 32;
            btn->Height = 36;
            btn->Location = System::Drawing::Point(16, 168);
            card->Controls->Add(btn);

            return card;
        }

        System::Void OnPickChapter(System::Object^ sender, System::EventArgs^ /*e*/)
        {
            Control^ ctrl = (Control^)sender;
            String^ id = (String^)ctrl->Tag;
            if (id == "__back__") { Close(); return; }
            for each (Chapter^ ch in _lang->Chapters) {
                if (ch->Id == id) {
                    if (ch->Lessons->Count == 0) return;
                    LessonPathForm^ lpf = gcnew LessonPathForm(_pp, _lang, ch);
                    Hide();
                    lpf->ShowDialog();
                    Show();
                    // Refresh chapter cards to show updated progress
                    _grid->Controls->Clear();
                    int idx = 0;
                    for each (Chapter^ c in _lang->Chapters) {
                        _grid->Controls->Add(MakeChapterCard(c, idx++));
                    }
                    return;
                }
            }
        }
    };
}
