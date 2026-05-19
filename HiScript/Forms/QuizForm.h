#pragma once
// =============================================================
// Hi Script! — экран теста с таймером и подсчётом баллов.
// Совместима с WinForms-дизайнером Visual Studio 2022.
// Разработчики: Hamroqulov Samirbek, Avezjanov Bobur, Sultonov Husan
// =============================================================

#include "../Data/PlayerProgress.h"
#include "../Data/DatabaseManager.h"
#include "../Models/Lesson.h"
#include "../Controls/NeonButton.h"
#include "../Controls/NeonProgressBar.h"
#include "../Services/SoundService.h"
#include "../Theme.h"
#include "../AppIcon.h"
#include "../Localization/LocalizationManager.h"
#include "ResultsForm.h"

namespace HiScript {

    using namespace System;
    using namespace System::ComponentModel;
    using namespace System::Collections;
    using namespace System::Drawing;
    using namespace System::Windows::Forms;

    /// <summary>
    /// Сводка для QuizForm
    /// </summary>
    public ref class QuizForm : public System::Windows::Forms::Form
    {
    public:
        // Конструктор для WinForms-дизайнера Visual Studio (в runtime не используется).
        QuizForm(void)
        {
            InitializeComponent();
            AppIcon::ApplyToForm(this);
        }

        QuizForm(PlayerProgress^ pp, Lesson^ lesson)
        {
            _pp = pp;
            _lesson = lesson;
            _idx = 0;
            _correct = 0;
            _selected = -1;
            _seconds = (lesson->Quiz != nullptr ? lesson->Quiz->TimeLimitSeconds : 0);

            InitializeComponent();
            BackColor = Theme::Background;
            ForeColor = Theme::TextPrimary;
            Text = Theme::AppName + " — " + LocalizationManager::T("quiz_title");

            _options = gcnew array<HiScript::NeonButton^>(4) {
                _opt0, _opt1, _opt2, _opt3
            };
            _btnNext->Text = LocalizationManager::T("button_next");
            ShowQuestion();

            if (_seconds > 0) {
                _timer->Interval = 1000;
                _timer->Start();
            } else {
                _timerLabel->Visible = false;
            }
            LocalizationManager::ApplyTo(this);
        }

    protected:
        ~QuizForm()
        {
            if (components)
            {
                delete components;
            }
        }

    private:
        PlayerProgress^                _pp;
        Lesson^                        _lesson;
        int                            _idx;
        int                            _correct;
        int                            _selected;
        int                            _seconds;
        array<HiScript::NeonButton^>^  _options;

        System::ComponentModel::IContainer^   components;
        System::Windows::Forms::Label^        _qNum;
        System::Windows::Forms::Label^        _timerLabel;
        HiScript::NeonProgressBar^            _progress;
        System::Windows::Forms::Label^        _qText;
        HiScript::NeonButton^                 _opt0;
        HiScript::NeonButton^                 _opt1;
        HiScript::NeonButton^                 _opt2;
        HiScript::NeonButton^                 _opt3;
        HiScript::NeonButton^                 _btnNext;
        System::Windows::Forms::Timer^        _timer;

#pragma region Windows Form Designer generated code
        void InitializeComponent(void)
        {
            this->components = (gcnew System::ComponentModel::Container());
            this->_qNum = (gcnew System::Windows::Forms::Label());
            this->_timerLabel = (gcnew System::Windows::Forms::Label());
            this->_progress = (gcnew HiScript::NeonProgressBar());
            this->_qText = (gcnew System::Windows::Forms::Label());
            this->_opt0 = (gcnew HiScript::NeonButton());
            this->_opt1 = (gcnew HiScript::NeonButton());
            this->_opt2 = (gcnew HiScript::NeonButton());
            this->_opt3 = (gcnew HiScript::NeonButton());
            this->_btnNext = (gcnew HiScript::NeonButton());
            this->_timer = (gcnew System::Windows::Forms::Timer(this->components));
            this->SuspendLayout();
            //
            // _qNum
            //
            this->_qNum->AutoSize = true;
            this->_qNum->Font = (gcnew System::Drawing::Font(L"Cascadia Code", 11, System::Drawing::FontStyle::Bold));
            this->_qNum->ForeColor = System::Drawing::Color::FromArgb(255, 215, 0);
            this->_qNum->Location = System::Drawing::Point(32, 24);
            this->_qNum->Name = L"_qNum";
            this->_qNum->Size = System::Drawing::Size(80, 17);
            this->_qNum->TabIndex = 0;
            this->_qNum->Text = L"1 / 5";
            //
            // _timerLabel
            //
            this->_timerLabel->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Top
                | System::Windows::Forms::AnchorStyles::Right));
            this->_timerLabel->AutoSize = true;
            this->_timerLabel->Font = (gcnew System::Drawing::Font(L"Cascadia Code", 14, System::Drawing::FontStyle::Bold));
            this->_timerLabel->ForeColor = System::Drawing::Color::FromArgb(255, 45, 120);
            this->_timerLabel->Location = System::Drawing::Point(780, 24);
            this->_timerLabel->Name = L"_timerLabel";
            this->_timerLabel->Size = System::Drawing::Size(80, 25);
            this->_timerLabel->TabIndex = 1;
            this->_timerLabel->Text = L"00:00";
            //
            // _progress
            //
            this->_progress->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top
                | System::Windows::Forms::AnchorStyles::Left)
                | System::Windows::Forms::AnchorStyles::Right));
            this->_progress->GlowColor = System::Drawing::Color::FromArgb(0, 255, 178);
            this->_progress->Location = System::Drawing::Point(32, 56);
            this->_progress->Maximum = 5;
            this->_progress->Name = L"_progress";
            this->_progress->Size = System::Drawing::Size(816, 14);
            this->_progress->TabIndex = 2;
            this->_progress->Value = 0;
            //
            // _qText
            //
            this->_qText->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top
                | System::Windows::Forms::AnchorStyles::Left)
                | System::Windows::Forms::AnchorStyles::Right));
            this->_qText->Font = (gcnew System::Drawing::Font(L"Segoe UI", 16, System::Drawing::FontStyle::Bold));
            this->_qText->ForeColor = System::Drawing::Color::FromArgb(232, 244, 253);
            this->_qText->Location = System::Drawing::Point(32, 90);
            this->_qText->Name = L"_qText";
            this->_qText->Size = System::Drawing::Size(816, 100);
            this->_qText->TabIndex = 3;
            this->_qText->Text = L"Вопрос";
            //
            // _opt0..3
            //
            for (int i = 0; i < 4; i++) {
                HiScript::NeonButton^ b;
                switch (i) {
                    case 0: b = this->_opt0; break;
                    case 1: b = this->_opt1; break;
                    case 2: b = this->_opt2; break;
                    default: b = this->_opt3; break;
                }
                b->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top
                    | System::Windows::Forms::AnchorStyles::Left)
                    | System::Windows::Forms::AnchorStyles::Right));
                b->GlowColor = System::Drawing::Color::FromArgb(86, 156, 214);
                b->Location = System::Drawing::Point(32, 200 + i * 64);
                b->Size = System::Drawing::Size(816, 56);
                b->TabIndex = 4 + i;
                b->Tag = i;
                b->Text = L"Вариант";
                b->Click += gcnew System::EventHandler(this, &QuizForm::OnAnswer);
            }
            //
            // _btnNext
            //
            this->_btnNext->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom
                | System::Windows::Forms::AnchorStyles::Right));
            this->_btnNext->Enabled = false;
            this->_btnNext->GlowColor = System::Drawing::Color::FromArgb(0, 255, 178);
            this->_btnNext->Glyph = L"→";
            this->_btnNext->Location = System::Drawing::Point(648, 528);
            this->_btnNext->Name = L"_btnNext";
            this->_btnNext->Size = System::Drawing::Size(200, 48);
            this->_btnNext->TabIndex = 8;
            this->_btnNext->Text = L"Далее";
            this->_btnNext->Click += gcnew System::EventHandler(this, &QuizForm::OnNext);
            //
            // _timer
            //
            this->_timer->Interval = 1000;
            this->_timer->Tick += gcnew System::EventHandler(this, &QuizForm::OnTimer);
            //
            // QuizForm
            //
            this->AutoScaleDimensions = System::Drawing::SizeF(7, 15);
            this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
            this->BackColor = System::Drawing::Color::FromArgb(10, 14, 26);
            this->ClientSize = System::Drawing::Size(880, 600);
            this->Controls->Add(this->_btnNext);
            this->Controls->Add(this->_opt3);
            this->Controls->Add(this->_opt2);
            this->Controls->Add(this->_opt1);
            this->Controls->Add(this->_opt0);
            this->Controls->Add(this->_qText);
            this->Controls->Add(this->_progress);
            this->Controls->Add(this->_timerLabel);
            this->Controls->Add(this->_qNum);
            this->ForeColor = System::Drawing::Color::FromArgb(232, 244, 253);
            this->Name = L"QuizForm";
            this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
            this->WindowState = System::Windows::Forms::FormWindowState::Maximized;
            this->Text = L"Hi Script!";
            this->ResumeLayout(false);
            this->PerformLayout();
        }
#pragma endregion

        void ShowQuestion()
        {
            if (_lesson->Quiz == nullptr || _idx >= _lesson->Quiz->Questions->Count) {
                Finish(); return;
            }
            QuizQuestion^ q = _lesson->Quiz->Questions[_idx];
            _qNum->Text = String::Format("{0} / {1}", _idx + 1, _lesson->Quiz->Questions->Count);
            _qText->Text = q->Text;
            _selected = -1;

            for (int i = 0; i < _options->Length; i++) {
                if (i < q->Options->Count) {
                    _options[i]->Visible = true;
                    _options[i]->Text = q->Options[i]->Text;
                    _options[i]->GlowColor = Theme::AccentBlue;
                    _options[i]->Enabled = true;
                } else {
                    _options[i]->Visible = false;
                }
            }
            _progress->Maximum = _lesson->Quiz->Questions->Count;
            _progress->Value = _idx;
            _btnNext->Enabled = false;
        }

        System::Void OnAnswer(System::Object^ s, System::EventArgs^ /*e*/)
        {
            HiScript::NeonButton^ b = (HiScript::NeonButton^)s;
            int chosen = (int)b->Tag;
            QuizQuestion^ q = _lesson->Quiz->Questions[_idx];
            int correct = q->CorrectIndex();
            _selected = chosen;
            for (int i = 0; i < _options->Length; i++) {
                if (i >= q->Options->Count) continue;
                if (i == correct) _options[i]->GlowColor = Theme::AccentPrimary;
                else if (i == chosen) _options[i]->GlowColor = Theme::AccentDanger;
                else _options[i]->GlowColor = Theme::TextSecondary;
                _options[i]->Enabled = false;
            }
            if (chosen == correct) { _correct++; SoundService::Success(); }
            else SoundService::Error();
            _btnNext->Enabled = true;
        }

        System::Void OnNext(System::Object^ /*s*/, System::EventArgs^ /*e*/)
        {
            _idx++;
            if (_idx >= _lesson->Quiz->Questions->Count) Finish();
            else ShowQuestion();
        }

        System::Void OnTimer(System::Object^ /*s*/, System::EventArgs^ /*e*/)
        {
            _seconds--;
            _timerLabel->Text = String::Format("{0:00}:{1:00}", _seconds / 60, _seconds % 60);
            if (_seconds <= 0) {
                _timer->Stop();
                Finish();
            }
        }

        void Finish()
        {
            if (_timer != nullptr) _timer->Stop();
            int total = _lesson->Quiz->Questions->Count;
            int score = _correct;
            int pct = total == 0 ? 0 : (int)((score * 100.0) / total);
            int xp = 20;
            if (pct >= 100) {
                xp = 50;
                _pp->Hero->PerfectScores++;
                _pp->UnlockAchievement("perfectionist");
            } else if (pct >= 80) xp = 35;
            else if (pct >= 60) xp = 20;
            else xp = 5;
            int gained = _pp->Hero->AddXp(xp);
            _pp->Hero->QuizzesCompleted++;
            _pp->Save();
            DatabaseManager::Instance->SaveQuizResult(_pp->Hero->Id, _lesson->Id, score, total,
                (_lesson->Quiz->TimeLimitSeconds == 0) ? 0 : Math::Max(0, _lesson->Quiz->TimeLimitSeconds - _seconds));

            ResultsForm^ rf = gcnew ResultsForm(_pp,
                LocalizationManager::T("quiz_results_title"),
                score, total, gained);
            Hide();
            rf->ShowDialog();
            Close();
        }
    };
}
