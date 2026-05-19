#pragma once
// =============================================================
// Hi Script! — Карта уроков (Lesson Path) в стиле Duolingo.
// Уроки отображаются как узлы пути. Заблокированные — серые.
// =============================================================

#include "../Data/PlayerProgress.h"
#include "../Models/Language.h"
#include "../Models/Chapter.h"
#include "../Models/Lesson.h"
#include "../Controls/NeonButton.h"
#include "../Theme.h"
#include "../AppIcon.h"
#include "../Localization/LocalizationManager.h"
#include "LessonForm.h"

namespace HiScript {

    using namespace System;
    using namespace System::Drawing;
    using namespace System::Windows::Forms;

    public ref class LessonPathForm : public Form
    {
    public:
        LessonPathForm(void) { InitializeComponent(); AppIcon::ApplyToForm(this); }

        LessonPathForm(PlayerProgress^ pp, Language^ lang, Chapter^ chapter)
        {
            _pp = pp;
            _lang = lang;
            _chapter = chapter;
            InitializeComponent();
            BackColor = Theme::Background;
            ForeColor = Theme::TextPrimary;
            Text = Theme::AppName + L" — " + chapter->Title;
            _lblTitle->Text = chapter->Title;
            _lblTitle->ForeColor = lang->AccentColor();
            _btnBack->Text = LocalizationManager::T("button_back");
            BuildLessonNodes();
            LocalizationManager::ApplyTo(this);
        }

    protected:
        ~LessonPathForm() { if (components) delete components; }

    private:
        PlayerProgress^ _pp;
        Language^ _lang;
        Chapter^ _chapter;

        System::ComponentModel::IContainer^ components;
        Label^ _lblTitle;
        FlowLayoutPanel^ _flow;
        NeonButton^ _btnBack;

        void BuildLessonNodes()
        {
            _flow->Controls->Clear();
            auto lessons = _chapter->Lessons;

            for (int i = 0; i < lessons->Count; i++) {
                Lesson^ lesson = lessons[i];
                bool unlocked = _pp->IsLessonUnlocked(lesson->Id, lessons);
                bool completed = _pp->CompletedLessons->Contains(lesson->Id);
                int stars = _pp->GetLessonStars(lesson->Id);

                Panel^ node = gcnew Panel();
                node->Size = System::Drawing::Size(280, 80);
                node->Margin = System::Windows::Forms::Padding(8, 4, 8, 4);
                node->BackColor = completed ? Color::FromArgb(20, 40, 30) :
                                  unlocked ? Theme::Panel :
                                  Color::FromArgb(20, 22, 30);

                // Lesson number
                Label^ num = gcnew Label();
                num->Text = String::Format("{0}", i + 1);
                num->Font = gcnew System::Drawing::Font(L"Cascadia Code", 14, FontStyle::Bold);
                num->ForeColor = completed ? Color::FromArgb(0, 255, 178) :
                                 unlocked ? Color::FromArgb(200, 220, 240) :
                                 Color::FromArgb(60, 70, 80);
                num->Size = System::Drawing::Size(40, 40);
                num->Location = Point(12, 20);
                num->TextAlign = ContentAlignment::MiddleCenter;
                node->Controls->Add(num);

                // Title
                Label^ title = gcnew Label();
                title->Text = lesson->Title;
                title->Font = gcnew System::Drawing::Font(L"Segoe UI", 10, unlocked ? FontStyle::Regular : FontStyle::Italic);
                title->ForeColor = unlocked ? Color::FromArgb(220, 230, 240) : Color::FromArgb(80, 90, 100);
                title->AutoSize = false;
                title->Size = System::Drawing::Size(160, 50);
                title->Location = Point(56, 15);
                node->Controls->Add(title);

                // Stars or lock icon
                Label^ status = gcnew Label();
                if (!unlocked) {
                    status->Text = L"🔒";
                    status->ForeColor = Color::FromArgb(80, 90, 100);
                } else if (completed) {
                    String^ starText = L"";
                    for (int s = 0; s < 3; s++)
                        starText += (s < stars) ? L"★" : L"☆";
                    status->Text = starText;
                    status->ForeColor = Color::FromArgb(255, 215, 0);
                } else {
                    status->Text = L"▶";
                    status->ForeColor = Color::FromArgb(0, 255, 178);
                }
                status->Font = gcnew System::Drawing::Font(L"Segoe UI", 14);
                status->Size = System::Drawing::Size(60, 30);
                status->Location = Point(220, 25);
                status->TextAlign = ContentAlignment::MiddleCenter;
                node->Controls->Add(status);

                // Click handler
                if (unlocked) {
                    node->Cursor = Cursors::Hand;
                    node->Tag = lesson;
                    node->Click += gcnew EventHandler(this, &LessonPathForm::OnLessonClick);
                    // Also handle clicks on child labels
                    for each (Control^ c in node->Controls) {
                        c->Tag = lesson;
                        c->Click += gcnew EventHandler(this, &LessonPathForm::OnLessonClick);
                    }
                } else {
                    node->Cursor = Cursors::No;
                }

                _flow->Controls->Add(node);
            }
        }

        void OnLessonClick(Object^ sender, EventArgs^ e)
        {
            Control^ ctrl = (Control^)sender;
            if (ctrl->Parent != nullptr && ctrl->Parent->Tag != nullptr)
                ctrl = ctrl->Parent;
            Lesson^ lesson = (Lesson^)ctrl->Tag;
            if (lesson == nullptr) return;

            // Check lives (temporarily infinite)
            // if (_pp->Hero->Lives <= 0) { ... }

            LessonForm^ lf = gcnew LessonForm(_pp, _lang, _chapter, lesson);
            lf->ShowDialog(this);
            // Refresh nodes after lesson
            BuildLessonNodes();
        }

#pragma region Windows Form Designer generated code
        void InitializeComponent(void)
        {
            this->components = (gcnew System::ComponentModel::Container());
            this->_lblTitle = (gcnew Label());
            this->_flow = (gcnew FlowLayoutPanel());
            this->_btnBack = (gcnew NeonButton());
            this->SuspendLayout();

            // _lblTitle
            this->_lblTitle->AutoSize = true;
            this->_lblTitle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 20, FontStyle::Bold));
            this->_lblTitle->ForeColor = Color::FromArgb(0, 255, 178);
            this->_lblTitle->Location = Point(40, 20);
            this->_lblTitle->Text = L"Уроки";

            // _flow
            this->_flow->Anchor = static_cast<AnchorStyles>(AnchorStyles::Top | AnchorStyles::Bottom | AnchorStyles::Left | AnchorStyles::Right);
            this->_flow->AutoScroll = true;
            this->_flow->FlowDirection = FlowDirection::TopDown;
            this->_flow->WrapContents = false;
            this->_flow->BackColor = Color::FromArgb(10, 14, 26);
            this->_flow->Location = Point(40, 70);
            this->_flow->Size = System::Drawing::Size(1000, 560);

            // _btnBack
            this->_btnBack->Anchor = static_cast<AnchorStyles>(AnchorStyles::Bottom | AnchorStyles::Left);
            this->_btnBack->GlowColor = Color::FromArgb(255, 45, 120);
            this->_btnBack->Glyph = L"←";
            this->_btnBack->Location = Point(40, 645);
            this->_btnBack->Size = System::Drawing::Size(200, 48);
            this->_btnBack->Text = L"Назад";
            this->_btnBack->Click += gcnew EventHandler(this, &LessonPathForm::OnBack);

            // Form
            this->BackColor = Color::FromArgb(10, 14, 26);
            this->ForeColor = Color::FromArgb(232, 244, 253);
            this->ClientSize = System::Drawing::Size(1080, 720);
            this->StartPosition = FormStartPosition::CenterScreen;
            this->WindowState = FormWindowState::Maximized;
            this->Controls->Add(this->_flow);
            this->Controls->Add(this->_btnBack);
            this->Controls->Add(this->_lblTitle);
            this->ResumeLayout(false);
            this->PerformLayout();
        }
#pragma endregion

        void OnBack(Object^ s, EventArgs^ e) { Close(); }
        void OnCloseLivesDialog(Object^ s, EventArgs^ e) { ((Control^)s)->FindForm()->Close(); }
    };
}
