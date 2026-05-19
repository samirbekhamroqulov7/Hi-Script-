#pragma once
// =============================================================
// Hi Script! — Единый поток урока (Duolingo-style).
// Теория (краткая) → Квиз (вопрос за вопросом) → Результат.
// Прогресс-бар сверху. Ошибки отнимают жизни.
// =============================================================

#include "../Data/PlayerProgress.h"
#include "../Models/Language.h"
#include "../Models/Chapter.h"
#include "../Models/Lesson.h"
#include "../Models/MiniGame.h"
#include "../Controls/NeonButton.h"
#include "../Services/TheoryService.h"
#include "../Services/SoundService.h"
#include "../Services/CodeValidator.h"
#include "../Theme.h"
#include "../AppIcon.h"
#include "../Localization/LocalizationManager.h"
#include "VideoForm.h"

namespace HiScript {

    using namespace System;
    using namespace System::Drawing;
    using namespace System::Windows::Forms;
    using namespace System::Collections::Generic;

    public ref class LessonForm : public Form
    {
    public:
        LessonForm(void) { InitializeComponent(); AppIcon::ApplyToForm(this); }

        LessonForm(PlayerProgress^ pp, Language^ lang, Chapter^ chapter, Lesson^ lesson)
        {
            _pp = pp;
            _lang = lang;
            _chapter = chapter;
            _lesson = lesson;
            _currentStep = 0;
            _correctCount = 0;
            _totalQuestions = (lesson->Quiz != nullptr && lesson->Quiz->Questions->Count > 0)
                ? Math::Min(lesson->Quiz->Questions->Count, 10) : 0;
            _totalSteps = 1 + _totalQuestions + 1 + 1 + 1; // theory + questions + practice + minigame + result

            InitializeComponent();
            BackColor = Theme::Background;
            ForeColor = Theme::TextPrimary;
            Text = Theme::AppName + L" — " + lesson->Title;

            ShowTheoryStep();
            LocalizationManager::ApplyTo(this);
        }

    protected:
        ~LessonForm() { if (components) delete components; }

    private:
        PlayerProgress^ _pp;
        Language^ _lang;
        Chapter^ _chapter;
        Lesson^ _lesson;
        int _currentStep;
        int _correctCount;
        int _totalQuestions;
        int _totalSteps;

        System::ComponentModel::IContainer^ components;
        ProgressBar^ _progressBar;
        Label^ _lblLives;
        Panel^ _contentPanel;
        NeonButton^ _btnContinue;
        NeonButton^ _btnClose;
        Label^ _lblFeedback;

        // ===== THEORY STEP =====
        void ShowTheoryStep()
        {
            _currentStep = 0;
            UpdateProgress();
            _contentPanel->Controls->Clear();
            _lblFeedback->Visible = false;

            Label^ title = gcnew Label();
            title->Text = _lesson->Title;
            title->Font = gcnew System::Drawing::Font(L"Segoe UI", 18, FontStyle::Bold);
            title->ForeColor = _lang->AccentColor();
            title->AutoSize = false;
            title->Dock = DockStyle::Top;
            title->Height = 50;
            title->TextAlign = ContentAlignment::MiddleLeft;
            title->Padding = System::Windows::Forms::Padding(10, 0, 0, 0);
            _contentPanel->Controls->Add(title);

            RichTextBox^ theory = gcnew RichTextBox();
            theory->Dock = DockStyle::Fill;
            theory->BackColor = Color::FromArgb(15, 22, 38);
            theory->ForeColor = Color::FromArgb(232, 244, 253);
            theory->Font = gcnew System::Drawing::Font(L"Segoe UI", 11);
            theory->ReadOnly = true;
            theory->BorderStyle = System::Windows::Forms::BorderStyle::None;
            theory->Text = TheoryService::BuildTheory(_lang, _chapter, _lesson, false);
            theory->SelectionStart = 0;
            _contentPanel->Controls->Add(theory);

            // Video button if available
            if (!String::IsNullOrEmpty(_lesson->YouTubeVideoId)) {
                NeonButton^ btnVideo = gcnew NeonButton();
                btnVideo->Dock = DockStyle::Bottom;
                btnVideo->Height = 44;
                btnVideo->Text = L"▶ " + LocalizationManager::T("button_video");
                btnVideo->GlowColor = Color::FromArgb(255, 45, 120);
                btnVideo->Click += gcnew EventHandler(this, &LessonForm::OnVideo);
                _contentPanel->Controls->Add(btnVideo);
            }

            _btnContinue->Text = (_totalQuestions > 0) ? L"Начать тест →" : L"Завершить ✓";
            _btnContinue->Visible = true;
        }

        // ===== QUIZ STEP =====
        void ShowQuizStep(int questionIndex)
        {
            _currentStep = 1 + questionIndex;
            UpdateProgress();
            _contentPanel->Controls->Clear();
            _lblFeedback->Visible = false;
            _btnContinue->Visible = false;

            auto questions = _lesson->Quiz->Questions;
            if (questionIndex >= questions->Count) { ShowResult(); return; }

            auto q = questions[questionIndex];

            // Question text
            Label^ qText = gcnew Label();
            qText->Text = String::Format(L"Вопрос {0}/{1}\n\n{2}", questionIndex + 1, _totalQuestions, q->Text);
            qText->Font = (gcnew System::Drawing::Font(L"Segoe UI", 13));
            qText->ForeColor = Theme::TextPrimary;
            qText->AutoSize = false;
            qText->Size = System::Drawing::Size(_contentPanel->Width - 20, 100);
            qText->Location = System::Drawing::Point(10, 10);
            _contentPanel->Controls->Add(qText);

            int yPos = 120;

            // Code block if present
            if (!String::IsNullOrEmpty(q->Code)) {
                TextBox^ codeBox = gcnew TextBox();
                codeBox->Multiline = true;
                codeBox->ReadOnly = true;
                codeBox->Text = q->Code;
                codeBox->Font = (gcnew System::Drawing::Font(L"Cascadia Code", 11));
                codeBox->BackColor = Color::FromArgb(245, 245, 245);
                codeBox->ForeColor = Color::FromArgb(30, 30, 30);
                codeBox->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
                codeBox->Size = System::Drawing::Size(_contentPanel->Width - 40, 80);
                codeBox->Location = System::Drawing::Point(10, yPos);
                _contentPanel->Controls->Add(codeBox);
                yPos += 90;
            }

            // Options - always show all 4
            for (int i = 0; i < q->Options->Count && i < 4; i++) {
                auto opt = q->Options[i];
                NeonButton^ btn = gcnew NeonButton();
                btn->Text = String::Format(L"  {0}) {1}", (wchar_t)(L'A' + i), opt->Text);
                btn->Size = System::Drawing::Size(_contentPanel->Width - 40, 52);
                btn->Location = System::Drawing::Point(10, yPos + i * 60);
                btn->GlowColor = Color::FromArgb(86, 156, 214);
                btn->Tag = opt->IsCorrect ? "1" : "0";
                btn->Click += gcnew EventHandler(this, &LessonForm::OnAnswerClick);
                _contentPanel->Controls->Add(btn);
            }
        }

        void OnAnswerClick(Object^ sender, EventArgs^ e)
        {
            NeonButton^ btn = (NeonButton^)sender;
            bool correct = ((String^)btn->Tag == "1");
            int qIdx = _currentStep - 1;

            // Disable all buttons
            for each (Control^ c in btn->Parent->Controls) {
                c->Enabled = false;
            }

            if (correct) {
                _correctCount++;
                btn->GlowColor = Color::FromArgb(0, 255, 100);
                _lblFeedback->Text = L"✓ Правильно!";
                _lblFeedback->ForeColor = Color::FromArgb(0, 255, 100);
                SoundService::Play("correct");
            } else {
                btn->GlowColor = Color::FromArgb(255, 50, 50);
                _lblFeedback->Text = L"✗ Неправильно. " + GetExplanation(qIdx);
                _lblFeedback->ForeColor = Color::FromArgb(255, 80, 80);
                SoundService::Play("wrong");
                // Lives temporarily infinite
                // if (_pp->Hero->Lives > 0) _pp->Hero->Lives--;
                UpdateLives();
            }
            _lblFeedback->Visible = true;

            // Show continue button
            _btnContinue->Text = L"Далее →";
            _btnContinue->Visible = true;
        }

        String^ GetExplanation(int qIdx) {
            if (_lesson->Quiz == nullptr) return "";
            auto questions = _lesson->Quiz->Questions;
            if (qIdx < 0 || qIdx >= questions->Count) return "";
            return questions[qIdx]->Explanation != nullptr ? questions[qIdx]->Explanation : "";
        }

        // ===== RESULT STEP =====
        void ShowResult()
        {
            _currentStep = _totalSteps - 1;
            UpdateProgress();
            _contentPanel->Controls->Clear();
            _lblFeedback->Visible = false;

            // Calculate stars
            int stars = 0;
            if (_totalQuestions > 0) {
                double pct = (double)_correctCount / _totalQuestions;
                if (pct >= 0.9) stars = 3;
                else if (pct >= 0.7) stars = 2;
                else if (pct >= 0.5) stars = 1;
            } else {
                stars = 3; // No quiz = auto 3 stars
            }

            // Save progress
            _pp->MarkLessonComplete(_lesson->Id);
            _pp->SetLessonStars(_lesson->Id, stars);
            int xpEarned = 10 + (_correctCount * 5);
            _pp->Hero->AddXp(xpEarned);
            _pp->Save();
            SoundService::Play("complete");

            // Display result
            Label^ lblResult = gcnew Label();
            lblResult->Dock = DockStyle::Fill;
            lblResult->TextAlign = ContentAlignment::MiddleCenter;
            lblResult->Font = gcnew System::Drawing::Font(L"Segoe UI", 20, FontStyle::Bold);
            lblResult->ForeColor = Color::FromArgb(0, 255, 178);

            String^ starStr = L"";
            for (int i = 0; i < 3; i++) starStr += (i < stars) ? L"★ " : L"☆ ";

            lblResult->Text = String::Format(
                L"Урок завершён!\n\n{0}\n\n{1}/{2} правильных ответов\n+{3} XP",
                starStr, _correctCount, _totalQuestions, xpEarned);
            _contentPanel->Controls->Add(lblResult);

            _btnContinue->Text = L"Готово ✓";
            _btnContinue->Visible = true;
        }

        void UpdateProgress()
        {
            if (_totalSteps > 0)
                _progressBar->Value = Math::Min(100, (int)(((double)_currentStep / _totalSteps) * 100));
        }

        void UpdateLives()
        {
            _lblLives->Text = L"❤ " + _pp->Hero->Lives.ToString();
        }

        void OnVideo(Object^ s, EventArgs^ e)
        {
            VideoForm^ f = gcnew VideoForm(_lesson->YouTubeVideoId, _lesson->YouTubeTitle);
            f->ShowDialog(this);
        }

        void OnContinue(Object^ s, EventArgs^ e)
        {
            if (_currentStep == 0) {
                // After theory → start quiz
                if (_totalQuestions > 0)
                    ShowQuizStep(0);
                else
                    ShowPractice();
            }
            else if (_currentStep == _totalSteps - 3) {
                // After practice → minigame
                ShowMiniGame();
            }
            else if (_currentStep == _totalSteps - 2) {
                // After minigame → result
                ShowResult();
            }
            else if (_currentStep >= _totalSteps - 1) {
                // Result screen → close
                Close();
            }
            else {
                // Next question or practice
                int nextQ = _currentStep;
                if (nextQ < _totalQuestions)
                    ShowQuizStep(nextQ);
                else
                    ShowPractice();
            }
        }

        void ShowNoLivesScreen()
        {
            _contentPanel->Controls->Clear();
            _btnContinue->Visible = false;

            Label^ icon = gcnew Label();
            icon->Text = L"💔";
            icon->Font = (gcnew System::Drawing::Font(L"Segoe UI", 50));
            icon->TextAlign = ContentAlignment::MiddleCenter;
            icon->Size = System::Drawing::Size(_contentPanel->Width, 100);
            icon->Location = System::Drawing::Point(0, 80);
            _contentPanel->Controls->Add(icon);

            Label^ msg = gcnew Label();
            msg->Text = L"У вас закончились жизни!\n\nПодождите 24 часа для восстановления.";
            msg->Font = (gcnew System::Drawing::Font(L"Segoe UI", 14));
            msg->ForeColor = Theme::TextPrimary;
            msg->TextAlign = ContentAlignment::MiddleCenter;
            msg->Size = System::Drawing::Size(_contentPanel->Width, 100);
            msg->Location = System::Drawing::Point(0, 200);
            _contentPanel->Controls->Add(msg);

            NeonButton^ btnBack = gcnew NeonButton();
            btnBack->Text = L"Вернуться";
            btnBack->Size = System::Drawing::Size(200, 52);
            btnBack->Location = System::Drawing::Point((_contentPanel->Width - 200) / 2, 340);
            btnBack->GlowColor = Theme::AccentPrimary;
            btnBack->Click += gcnew EventHandler(this, &LessonForm::OnClose);
            _contentPanel->Controls->Add(btnBack);
        }

        void ShowPractice()
        {
            _currentStep = _totalSteps - 2;
            UpdateProgress();
            _contentPanel->Controls->Clear();
            _lblFeedback->Visible = false;
            _btnContinue->Visible = false;

            if (_lesson->Practice == nullptr) {
                ShowResult();
                return;
            }

            auto p = _lesson->Practice;

            Label^ title = gcnew Label();
            title->Text = L"📝 Практическое задание";
            title->Font = (gcnew System::Drawing::Font(L"Segoe UI", 16, FontStyle::Bold));
            title->ForeColor = Theme::AccentPrimary;
            title->Size = System::Drawing::Size(_contentPanel->Width - 20, 40);
            title->Location = System::Drawing::Point(10, 10);
            _contentPanel->Controls->Add(title);

            Label^ desc = gcnew Label();
            desc->Text = p->Description;
            desc->Font = (gcnew System::Drawing::Font(L"Segoe UI", 12));
            desc->ForeColor = Theme::TextPrimary;
            desc->AutoSize = false;
            desc->Size = System::Drawing::Size(_contentPanel->Width - 20, 60);
            desc->Location = System::Drawing::Point(10, 55);
            _contentPanel->Controls->Add(desc);

            TextBox^ codeInput = gcnew TextBox();
            codeInput->Name = L"codeInput";
            codeInput->Multiline = true;
            codeInput->Text = p->StarterCode;
            codeInput->Font = (gcnew System::Drawing::Font(L"Cascadia Code", 12));
            codeInput->BackColor = Color::FromArgb(245, 245, 245);
            codeInput->ForeColor = Color::FromArgb(30, 30, 30);
            codeInput->Size = System::Drawing::Size(_contentPanel->Width - 20, 200);
            codeInput->Location = System::Drawing::Point(10, 120);
            codeInput->ScrollBars = ScrollBars::Vertical;
            codeInput->AcceptsTab = true;
            _contentPanel->Controls->Add(codeInput);

            NeonButton^ btnRun = gcnew NeonButton();
            btnRun->Text = L"▶ Запустить";
            btnRun->Size = System::Drawing::Size(200, 50);
            btnRun->Location = System::Drawing::Point(10, 330);
            btnRun->GlowColor = Theme::AccentPrimary;
            btnRun->Click += gcnew EventHandler(this, &LessonForm::OnRunCode);
            _contentPanel->Controls->Add(btnRun);

            NeonButton^ btnSkip = gcnew NeonButton();
            btnSkip->Text = L"Пропустить →";
            btnSkip->Size = System::Drawing::Size(200, 50);
            btnSkip->Location = System::Drawing::Point(220, 330);
            btnSkip->GlowColor = Color::FromArgb(150, 150, 150);
            btnSkip->Click += gcnew EventHandler(this, &LessonForm::OnSkipPractice);
            _contentPanel->Controls->Add(btnSkip);
        }

        void OnRunCode(Object^ s, EventArgs^ e)
        {
            // Find code input
            TextBox^ codeInput = nullptr;
            for each (Control^ c in _contentPanel->Controls) {
                if (c->Name == "codeInput") { codeInput = (TextBox^)c; break; }
            }
            if (codeInput == nullptr) return;

            String^ userCode = codeInput->Text;
            String^ expected = _lesson->Practice->ExpectedOutput;

            auto result = HiScript::CodeValidator::Validate(_lang->Id, userCode, expected, "");

            _lblFeedback->Visible = true;
            if (result->Success) {
                _lblFeedback->Text = L"✅ Правильно! Вывод: " + result->ActualOutput;
                _lblFeedback->ForeColor = Color::FromArgb(0, 180, 0);
                SoundService::Play("correct");
                _btnContinue->Text = L"Далее →";
                _btnContinue->Visible = true;
            } else {
                _lblFeedback->Text = L"❌ Неправильно. " + (result->Diagnostic != nullptr ? result->Diagnostic : L"Попробуйте ещё раз.");
                _lblFeedback->ForeColor = Color::FromArgb(255, 50, 50);
                SoundService::Play("wrong");
            }
        }

        void OnSkipPractice(Object^ s, EventArgs^ e)
        {
            ShowMiniGame();
        }

        // ===== MINIGAME STEP (fill-in-the-blank) =====
        void ShowMiniGame()
        {
            _currentStep = _totalSteps - 2;
            UpdateProgress();
            _contentPanel->Controls->Clear();
            _lblFeedback->Visible = false;
            _btnContinue->Visible = false;

            if (_lesson->MiniGame == nullptr) {
                ShowResult();
                return;
            }

            auto mg = _lesson->MiniGame;

            Label^ title = gcnew Label();
            title->Text = L"🧩 Заполни пропуск";
            title->Font = (gcnew System::Drawing::Font(L"Segoe UI", 16, FontStyle::Bold));
            title->ForeColor = Color::FromArgb(255, 200, 50);
            title->Size = System::Drawing::Size(_contentPanel->Width - 20, 40);
            title->Location = System::Drawing::Point(10, 10);
            _contentPanel->Controls->Add(title);

            // Code with blank
            TextBox^ codeBox = gcnew TextBox();
            codeBox->Multiline = true;
            codeBox->ReadOnly = true;
            codeBox->Text = mg->Code;
            codeBox->Font = (gcnew System::Drawing::Font(L"Cascadia Code", 12));
            codeBox->BackColor = Color::FromArgb(30, 35, 50);
            codeBox->ForeColor = Color::FromArgb(220, 230, 240);
            codeBox->BorderStyle = System::Windows::Forms::BorderStyle::None;
            codeBox->Size = System::Drawing::Size(_contentPanel->Width - 40, 120);
            codeBox->Location = System::Drawing::Point(20, 60);
            _contentPanel->Controls->Add(codeBox);

            // Option buttons
            int yPos = 200;
            for (int i = 0; i < mg->Options->Count && i < 4; i++) {
                NeonButton^ btn = gcnew NeonButton();
                btn->Text = L"  " + mg->Options[i];
                btn->Size = System::Drawing::Size(_contentPanel->Width - 40, 52);
                btn->Location = System::Drawing::Point(20, yPos + i * 60);
                btn->GlowColor = Color::FromArgb(255, 200, 50);
                btn->Tag = (mg->Options[i] == mg->Blank) ? "1" : "0";
                btn->Click += gcnew EventHandler(this, &LessonForm::OnMiniGameAnswer);
                _contentPanel->Controls->Add(btn);
            }
        }

        void OnMiniGameAnswer(Object^ sender, EventArgs^ e)
        {
            NeonButton^ btn = (NeonButton^)sender;
            bool correct = ((String^)btn->Tag == "1");

            for each (Control^ c in btn->Parent->Controls) {
                if (c->GetType() == NeonButton::typeid) c->Enabled = false;
            }

            if (correct) {
                _correctCount++;
                btn->GlowColor = Color::FromArgb(0, 255, 100);
                _lblFeedback->Text = L"✓ Правильно!";
                _lblFeedback->ForeColor = Color::FromArgb(0, 255, 100);
                SoundService::Play("correct");
            } else {
                btn->GlowColor = Color::FromArgb(255, 50, 50);
                _lblFeedback->Text = L"✗ Правильный ответ: " + _lesson->MiniGame->Blank;
                _lblFeedback->ForeColor = Color::FromArgb(255, 80, 80);
                SoundService::Play("wrong");
            }
            _lblFeedback->Visible = true;
            _btnContinue->Text = L"Далее →";
            _btnContinue->Visible = true;
        }

        void OnClose(Object^ s, EventArgs^ e) { Close(); }

#pragma region Windows Form Designer generated code
        void InitializeComponent(void)
        {
            this->components = (gcnew System::ComponentModel::Container());
            this->_progressBar = (gcnew ProgressBar());
            this->_lblLives = (gcnew Label());
            this->_contentPanel = (gcnew Panel());
            this->_btnContinue = (gcnew NeonButton());
            this->_btnClose = (gcnew NeonButton());
            this->_lblFeedback = (gcnew Label());
            this->SuspendLayout();

            // _progressBar
            this->_progressBar->Dock = DockStyle::Top;
            this->_progressBar->Height = 8;
            this->_progressBar->Style = ProgressBarStyle::Continuous;
            this->_progressBar->ForeColor = Color::FromArgb(0, 255, 178);
            this->_progressBar->BackColor = Color::FromArgb(30, 35, 50);

            // _lblLives
            this->_lblLives->AutoSize = true;
            this->_lblLives->Font = gcnew System::Drawing::Font(L"Segoe UI", 14, FontStyle::Bold);
            this->_lblLives->ForeColor = Color::FromArgb(255, 80, 80);
            this->_lblLives->Location = Point(920, 16);
            this->_lblLives->Anchor = static_cast<AnchorStyles>(AnchorStyles::Top | AnchorStyles::Right);
            this->_lblLives->Text = L"❤ 5";
            if (_pp != nullptr) this->_lblLives->Text = L"❤ " + _pp->Hero->Lives.ToString();

            // _contentPanel
            this->_contentPanel->Anchor = static_cast<AnchorStyles>(AnchorStyles::Top | AnchorStyles::Bottom | AnchorStyles::Left | AnchorStyles::Right);
            this->_contentPanel->Location = Point(40, 50);
            this->_contentPanel->Size = System::Drawing::Size(1000, 530);
            this->_contentPanel->BackColor = Color::FromArgb(10, 14, 26);

            // _lblFeedback
            this->_lblFeedback->Anchor = static_cast<AnchorStyles>(AnchorStyles::Bottom | AnchorStyles::Left | AnchorStyles::Right);
            this->_lblFeedback->AutoSize = false;
            this->_lblFeedback->Location = Point(40, 590);
            this->_lblFeedback->Size = System::Drawing::Size(1000, 40);
            this->_lblFeedback->Font = gcnew System::Drawing::Font(L"Segoe UI", 12, FontStyle::Bold);
            this->_lblFeedback->ForeColor = Color::FromArgb(0, 255, 100);
            this->_lblFeedback->Visible = false;

            // _btnContinue
            this->_btnContinue->Anchor = static_cast<AnchorStyles>(AnchorStyles::Bottom | AnchorStyles::Right);
            this->_btnContinue->GlowColor = Color::FromArgb(0, 255, 178);
            this->_btnContinue->Glyph = L"→";
            this->_btnContinue->Location = Point(780, 640);
            this->_btnContinue->Size = System::Drawing::Size(260, 52);
            this->_btnContinue->Text = L"Продолжить";
            this->_btnContinue->Click += gcnew EventHandler(this, &LessonForm::OnContinue);

            // _btnClose
            this->_btnClose->Anchor = static_cast<AnchorStyles>(AnchorStyles::Bottom | AnchorStyles::Left);
            this->_btnClose->GlowColor = Color::FromArgb(255, 45, 120);
            this->_btnClose->Glyph = L"✕";
            this->_btnClose->Location = Point(40, 640);
            this->_btnClose->Size = System::Drawing::Size(160, 52);
            this->_btnClose->Text = L"Выйти";
            this->_btnClose->Click += gcnew EventHandler(this, &LessonForm::OnClose);

            // Form
            this->BackColor = Color::FromArgb(10, 14, 26);
            this->ForeColor = Color::FromArgb(232, 244, 253);
            this->ClientSize = System::Drawing::Size(1080, 720);
            this->StartPosition = FormStartPosition::CenterScreen;
            this->WindowState = FormWindowState::Maximized;
            this->Text = L"Hi Script!";
            this->Controls->Add(this->_contentPanel);
            this->Controls->Add(this->_lblFeedback);
            this->Controls->Add(this->_btnContinue);
            this->Controls->Add(this->_btnClose);
            this->Controls->Add(this->_lblLives);
            this->Controls->Add(this->_progressBar);
            this->ResumeLayout(false);
            this->PerformLayout();
        }
#pragma endregion
    };
}
