#pragma once
// =============================================================
// Hi Script! — экран теории урока.
// Совместима с WinForms-дизайнером Visual Studio 2022.
// Разработчик: Hamroqulov Samirbek
// =============================================================

#include "../Data/PlayerProgress.h"
#include "../Models/Language.h"
#include "../Models/Chapter.h"
#include "../Models/Lesson.h"
#include "../Controls/NeonButton.h"
#include "../Theme.h"
#include "../Localization/LocalizationManager.h"
#include "VideoForm.h"
#include "QuizForm.h"
#include "PracticeForm.h"

namespace HiScript {

    using namespace System;
    using namespace System::ComponentModel;
    using namespace System::Collections;
    using namespace System::Drawing;
    using namespace System::Windows::Forms;

    /// <summary>
    /// Сводка для LessonForm
    /// </summary>
    public ref class LessonForm : public System::Windows::Forms::Form
    {
    public:
        // Конструктор для WinForms-дизайнера Visual Studio (в runtime не используется).
        LessonForm(void)
        {
            InitializeComponent();
        }

        LessonForm(PlayerProgress^ pp, Language^ lang, Chapter^ chapter, Lesson^ lesson)
        {
            _pp = pp;
            _lang = lang;
            _chapter = chapter;
            _lesson = lesson;
            InitializeComponent();
            BackColor = Theme::Background;
            ForeColor = Theme::TextPrimary;
            Text = Theme::AppName + " — " + lesson->Title;

            _title->Text = lesson->Title;
            _title->ForeColor = lang->AccentColor();
            _crumb->Text = _lang->Name + " / " + _chapter->Title;
            _theory->Text = String::IsNullOrEmpty(_lesson->TheoryHtml)
                ? LocalizationManager::T("lesson_no_theory")
                : _lesson->TheoryHtml;

            _btnBack->Text = LocalizationManager::T("button_back");
            _btnVideo->Text = LocalizationManager::T("button_video");
            _btnQuiz->Text = LocalizationManager::T("button_quiz");
            _btnPractice->Text = LocalizationManager::T("button_practice");
            _btnDone->Text = LocalizationManager::T("button_complete");

            _btnVideo->Visible = !String::IsNullOrEmpty(_lesson->YouTubeVideoId);
            _btnQuiz->Visible = (_lesson->Quiz != nullptr && _lesson->Quiz->Questions->Count > 0);
            _btnPractice->Visible = (_lesson->Practice != nullptr);

            LocalizationManager::ApplyTo(this);
        }

    protected:
        ~LessonForm()
        {
            if (components)
            {
                delete components;
            }
        }

    private:
        PlayerProgress^ _pp;
        Language^       _lang;
        Chapter^        _chapter;
        Lesson^         _lesson;

        System::ComponentModel::IContainer^ components;
        System::Windows::Forms::Label^      _title;
        System::Windows::Forms::Label^      _crumb;
        System::Windows::Forms::RichTextBox^ _theory;
        HiScript::NeonButton^                _btnBack;
        HiScript::NeonButton^                _btnVideo;
        HiScript::NeonButton^                _btnQuiz;
        HiScript::NeonButton^                _btnPractice;
        HiScript::NeonButton^                _btnDone;

#pragma region Windows Form Designer generated code
        void InitializeComponent(void)
        {
            this->components = (gcnew System::ComponentModel::Container());
            this->_title = (gcnew System::Windows::Forms::Label());
            this->_crumb = (gcnew System::Windows::Forms::Label());
            this->_theory = (gcnew System::Windows::Forms::RichTextBox());
            this->_btnBack = (gcnew HiScript::NeonButton());
            this->_btnVideo = (gcnew HiScript::NeonButton());
            this->_btnQuiz = (gcnew HiScript::NeonButton());
            this->_btnPractice = (gcnew HiScript::NeonButton());
            this->_btnDone = (gcnew HiScript::NeonButton());
            this->SuspendLayout();
            //
            // _title
            //
            this->_title->AutoSize = true;
            this->_title->Font = (gcnew System::Drawing::Font(L"Segoe UI", 18, System::Drawing::FontStyle::Bold));
            this->_title->ForeColor = System::Drawing::Color::FromArgb(0, 255, 178);
            this->_title->Location = System::Drawing::Point(32, 20);
            this->_title->Name = L"_title";
            this->_title->Size = System::Drawing::Size(180, 32);
            this->_title->TabIndex = 0;
            this->_title->Text = L"Урок";
            //
            // _crumb
            //
            this->_crumb->AutoSize = true;
            this->_crumb->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10));
            this->_crumb->ForeColor = System::Drawing::Color::FromArgb(90, 122, 154);
            this->_crumb->Location = System::Drawing::Point(32, 56);
            this->_crumb->Name = L"_crumb";
            this->_crumb->Size = System::Drawing::Size(180, 17);
            this->_crumb->TabIndex = 1;
            this->_crumb->Text = L"Язык / Глава";
            //
            // _theory
            //
            this->_theory->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top
                | System::Windows::Forms::AnchorStyles::Bottom)
                | System::Windows::Forms::AnchorStyles::Left)
                | System::Windows::Forms::AnchorStyles::Right);
            this->_theory->BackColor = System::Drawing::Color::FromArgb(15, 22, 38);
            this->_theory->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
            this->_theory->DetectUrls = false;
            this->_theory->Font = (gcnew System::Drawing::Font(L"Segoe UI", 11));
            this->_theory->ForeColor = System::Drawing::Color::FromArgb(232, 244, 253);
            this->_theory->Location = System::Drawing::Point(32, 90);
            this->_theory->Name = L"_theory";
            this->_theory->ReadOnly = true;
            this->_theory->ScrollBars = System::Windows::Forms::RichTextBoxScrollBars::Vertical;
            this->_theory->Size = System::Drawing::Size(1016, 530);
            this->_theory->TabIndex = 2;
            this->_theory->Text = L"";
            //
            // _btnBack
            //
            this->_btnBack->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom
                | System::Windows::Forms::AnchorStyles::Left));
            this->_btnBack->GlowColor = System::Drawing::Color::FromArgb(255, 45, 120);
            this->_btnBack->Glyph = L"←";
            this->_btnBack->Location = System::Drawing::Point(32, 640);
            this->_btnBack->Name = L"_btnBack";
            this->_btnBack->Size = System::Drawing::Size(160, 48);
            this->_btnBack->TabIndex = 3;
            this->_btnBack->Text = L"Назад";
            this->_btnBack->Click += gcnew System::EventHandler(this, &LessonForm::OnBack);
            //
            // _btnVideo
            //
            this->_btnVideo->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom
                | System::Windows::Forms::AnchorStyles::Left));
            this->_btnVideo->GlowColor = System::Drawing::Color::FromArgb(255, 45, 120);
            this->_btnVideo->Glyph = L"▶";
            this->_btnVideo->Location = System::Drawing::Point(220, 640);
            this->_btnVideo->Name = L"_btnVideo";
            this->_btnVideo->Size = System::Drawing::Size(160, 48);
            this->_btnVideo->TabIndex = 4;
            this->_btnVideo->Text = L"Видео";
            this->_btnVideo->Click += gcnew System::EventHandler(this, &LessonForm::OnVideo);
            //
            // _btnQuiz
            //
            this->_btnQuiz->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom
                | System::Windows::Forms::AnchorStyles::Left));
            this->_btnQuiz->GlowColor = System::Drawing::Color::FromArgb(86, 156, 214);
            this->_btnQuiz->Glyph = L"❓";
            this->_btnQuiz->Location = System::Drawing::Point(400, 640);
            this->_btnQuiz->Name = L"_btnQuiz";
            this->_btnQuiz->Size = System::Drawing::Size(160, 48);
            this->_btnQuiz->TabIndex = 5;
            this->_btnQuiz->Text = L"Викторина";
            this->_btnQuiz->Click += gcnew System::EventHandler(this, &LessonForm::OnQuiz);
            //
            // _btnPractice
            //
            this->_btnPractice->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom
                | System::Windows::Forms::AnchorStyles::Left));
            this->_btnPractice->GlowColor = System::Drawing::Color::FromArgb(0, 255, 178);
            this->_btnPractice->Glyph = L"⌨";
            this->_btnPractice->Location = System::Drawing::Point(580, 640);
            this->_btnPractice->Name = L"_btnPractice";
            this->_btnPractice->Size = System::Drawing::Size(160, 48);
            this->_btnPractice->TabIndex = 6;
            this->_btnPractice->Text = L"Практика";
            this->_btnPractice->Click += gcnew System::EventHandler(this, &LessonForm::OnPractice);
            //
            // _btnDone
            //
            this->_btnDone->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom
                | System::Windows::Forms::AnchorStyles::Right));
            this->_btnDone->GlowColor = System::Drawing::Color::FromArgb(255, 215, 0);
            this->_btnDone->Glyph = L"✓";
            this->_btnDone->Location = System::Drawing::Point(848, 640);
            this->_btnDone->Name = L"_btnDone";
            this->_btnDone->Size = System::Drawing::Size(200, 48);
            this->_btnDone->TabIndex = 7;
            this->_btnDone->Text = L"Завершить";
            this->_btnDone->Click += gcnew System::EventHandler(this, &LessonForm::OnBack);
            //
            // LessonForm
            //
            this->AutoScaleDimensions = System::Drawing::SizeF(7, 15);
            this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
            this->BackColor = System::Drawing::Color::FromArgb(10, 14, 26);
            this->ClientSize = System::Drawing::Size(1080, 720);
            this->Controls->Add(this->_btnDone);
            this->Controls->Add(this->_btnPractice);
            this->Controls->Add(this->_btnQuiz);
            this->Controls->Add(this->_btnVideo);
            this->Controls->Add(this->_btnBack);
            this->Controls->Add(this->_theory);
            this->Controls->Add(this->_crumb);
            this->Controls->Add(this->_title);
            this->ForeColor = System::Drawing::Color::FromArgb(232, 244, 253);
            this->Name = L"LessonForm";
            this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
            this->Text = L"Hi Script!";
            this->ResumeLayout(false);
            this->PerformLayout();
        }
#pragma endregion

        System::Void OnVideo(System::Object^ /*s*/, System::EventArgs^ /*e*/)
        {
            VideoForm^ f = gcnew VideoForm(_lesson->YouTubeVideoId, _lesson->YouTubeTitle);
            f->ShowDialog(this);
        }
        System::Void OnQuiz(System::Object^ /*s*/, System::EventArgs^ /*e*/)
        {
            QuizForm^ f = gcnew QuizForm(_pp, _lesson);
            f->ShowDialog(this);
        }
        System::Void OnPractice(System::Object^ /*s*/, System::EventArgs^ /*e*/)
        {
            PracticeForm^ f = gcnew PracticeForm(_pp, _lang, _lesson);
            f->ShowDialog(this);
        }
        System::Void OnBack(System::Object^ /*s*/, System::EventArgs^ /*e*/)
        {
            if (_pp->MarkLessonComplete(_lesson->Id)) {
                _pp->Hero->AddXp(10);
                _pp->Save();
            }
            Close();
        }
    };
}
