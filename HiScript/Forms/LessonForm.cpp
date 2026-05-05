#include "LessonForm.h"
#include "VideoForm.h"
#include "QuizForm.h"
#include "PracticeForm.h"
#include "../Theme.h"
#include "../Localization/LocalizationManager.h"
#include "../Controls/NeonButton.h"

using namespace System;
using namespace System::Drawing;
using namespace System::Windows::Forms;

namespace HiScript {

    LessonForm::LessonForm(PlayerProgress^ pp, Language^ lang, Chapter^ chapter, Lesson^ lesson) {
        _pp = pp; _lang = lang; _chapter = chapter; _lesson = lesson;
        Text = Theme::AppName + " — " + lesson->Title;
        Width = 1080; Height = 720;
        StartPosition = FormStartPosition::CenterScreen;
        BackColor = Theme::Background;
        ForeColor = Theme::TextPrimary;
        Build();
        LocalizationManager::ApplyTo(this);
    }

    void LessonForm::Build() {
        Label^ title = gcnew Label();
        title->Text = _lesson->Title;
        title->Font = gcnew System::Drawing::Font("Segoe UI", 18, FontStyle::Bold);
        title->ForeColor = _lang->AccentColor();
        title->AutoSize = true;
        title->Location = Point(32, 20);
        Controls->Add(title);

        Label^ breadcrumb = gcnew Label();
        breadcrumb->Text = _lang->Name + " / " + _chapter->Title;
        breadcrumb->Font = gcnew System::Drawing::Font("Segoe UI", 10);
        breadcrumb->ForeColor = Theme::TextSecondary;
        breadcrumb->AutoSize = true;
        breadcrumb->Location = Point(32, 56);
        Controls->Add(breadcrumb);

        _theory = gcnew RichTextBox();
        _theory->Location = Point(32, 90);
        _theory->Size = System::Drawing::Size(ClientSize.Width - 64, ClientSize.Height - 200);
        _theory->Anchor = (AnchorStyles)(AnchorStyles::Top | AnchorStyles::Left | AnchorStyles::Right | AnchorStyles::Bottom);
        _theory->BorderStyle = ::BorderStyle::FixedSingle;
        _theory->BackColor = Theme::BackgroundAlt;
        _theory->ForeColor = Theme::TextPrimary;
        _theory->Font = gcnew System::Drawing::Font("Segoe UI", 11);
        _theory->ReadOnly = true;
        _theory->Multiline = true;
        _theory->ScrollBars = ::RichTextBoxScrollBars::Vertical;
        _theory->DetectUrls = false;
        _theory->Text = String::IsNullOrEmpty(_lesson->TheoryHtml)
            ? LocalizationManager::T("lesson_no_theory")
            : _lesson->TheoryHtml;
        Controls->Add(_theory);

        // Кнопки действия
        int yBtn = ClientSize.Height - 80;

        NeonButton^ back = gcnew NeonButton();
        back->Text = LocalizationManager::T("button_back");
        back->Glyph = L"←";
        back->GlowColor = Theme::AccentDanger;
        back->Width = 160; back->Height = 48;
        back->Location = Point(32, yBtn);
        back->Anchor = (AnchorStyles)(AnchorStyles::Bottom | AnchorStyles::Left);
        back->Click += gcnew EventHandler(this, &LessonForm::OnBack);
        Controls->Add(back);

        if (!String::IsNullOrEmpty(_lesson->YouTubeVideoId)) {
            NeonButton^ video = gcnew NeonButton();
            video->Text = LocalizationManager::T("button_video");
            video->Glyph = L"▶";
            video->GlowColor = Theme::AccentDanger;
            video->Width = 160; video->Height = 48;
            video->Location = Point(220, yBtn);
            video->Anchor = (AnchorStyles)(AnchorStyles::Bottom | AnchorStyles::Left);
            video->Click += gcnew EventHandler(this, &LessonForm::OnVideo);
            Controls->Add(video);
        }

        if (_lesson->Quiz != nullptr && _lesson->Quiz->Questions->Count > 0) {
            NeonButton^ quiz = gcnew NeonButton();
            quiz->Text = LocalizationManager::T("button_quiz");
            quiz->Glyph = L"❓";
            quiz->GlowColor = Theme::AccentBlue;
            quiz->Width = 160; quiz->Height = 48;
            quiz->Location = Point(400, yBtn);
            quiz->Anchor = (AnchorStyles)(AnchorStyles::Bottom | AnchorStyles::Left);
            quiz->Click += gcnew EventHandler(this, &LessonForm::OnQuiz);
            Controls->Add(quiz);
        }

        if (_lesson->Practice != nullptr) {
            NeonButton^ pr = gcnew NeonButton();
            pr->Text = LocalizationManager::T("button_practice");
            pr->Glyph = L"⌨";
            pr->GlowColor = Theme::AccentPrimary;
            pr->Width = 160; pr->Height = 48;
            pr->Location = Point(580, yBtn);
            pr->Anchor = (AnchorStyles)(AnchorStyles::Bottom | AnchorStyles::Left);
            pr->Click += gcnew EventHandler(this, &LessonForm::OnPractice);
            Controls->Add(pr);
        }

        NeonButton^ done = gcnew NeonButton();
        done->Text = LocalizationManager::T("button_complete");
        done->Glyph = L"✓";
        done->GlowColor = Theme::AccentGold;
        done->Width = 200; done->Height = 48;
        done->Location = Point(ClientSize.Width - 232, yBtn);
        done->Anchor = (AnchorStyles)(AnchorStyles::Bottom | AnchorStyles::Right);
        done->Click += gcnew EventHandler(this, &LessonForm::OnBack);
        Controls->Add(done);
    }

    void LessonForm::OnVideo(Object^ /*s*/, EventArgs^ /*e*/) {
        VideoForm^ f = gcnew VideoForm(_lesson->YouTubeVideoId, _lesson->YouTubeTitle);
        f->ShowDialog(this);
    }

    void LessonForm::OnQuiz(Object^ /*s*/, EventArgs^ /*e*/) {
        QuizForm^ f = gcnew QuizForm(_pp, _lesson);
        f->ShowDialog(this);
    }

    void LessonForm::OnPractice(Object^ /*s*/, EventArgs^ /*e*/) {
        PracticeForm^ f = gcnew PracticeForm(_pp, _lang, _lesson);
        f->ShowDialog(this);
    }

    void LessonForm::OnBack(Object^ /*s*/, EventArgs^ /*e*/) {
        if (_pp->MarkLessonComplete(_lesson->Id)) {
            int gained = _pp->Player->AddXp(10);
            _pp->Save();
        }
        Close();
    }
}
