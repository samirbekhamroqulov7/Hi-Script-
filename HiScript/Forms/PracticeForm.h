#pragma once
// =============================================================
// Hi Script! — экран практического задания.
// Совместима с WinForms-дизайнером Visual Studio 2022.
// Разработчики: Hamroqulov Samirbek, Avezjanov Bobur, Sultonov Husan
// =============================================================

#include "../Data/PlayerProgress.h"
#include "../Data/DatabaseManager.h"
#include "../Models/Language.h"
#include "../Models/Lesson.h"
#include "../Controls/CodeEditor.h"
#include "../Controls/NeonButton.h"
#include "../Services/CodeValidator.h"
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
    /// Сводка для PracticeForm
    /// </summary>
    public ref class PracticeForm : public System::Windows::Forms::Form
    {
    public:
        // Конструктор для WinForms-дизайнера Visual Studio (в runtime не используется).
        PracticeForm(void)
        {
            InitializeComponent();
            AppIcon::ApplyToForm(this);
        }

        PracticeForm(PlayerProgress^ pp, Language^ lang, Lesson^ lesson)
        {
            _pp = pp;
            _lang = lang;
            _lesson = lesson;
            _hintIndex = 0;
            _seconds = lesson->Practice == nullptr ? 600 : lesson->Practice->TimeLimitSeconds;

            InitializeComponent();
            BackColor = Theme::Background;
            ForeColor = Theme::TextPrimary;
            Text = Theme::AppName + " — " + LocalizationManager::T("practice_title");

            _title->Text = _lesson->Practice == nullptr ? "" : _lesson->Practice->Title;
            _title->ForeColor = _lang->AccentColor();
            _desc->Text = _lesson->Practice == nullptr ? "" : _lesson->Practice->Description;
            _outLabel->Text = LocalizationManager::T("practice_output");
            _editor->LanguageId = _lang->Id;
            _editor->Text = (_lesson->Practice != nullptr && _lesson->Practice->StarterCode != nullptr)
                ? _lesson->Practice->StarterCode : "";
            _btnBack->Text = LocalizationManager::T("button_back");
            _btnHint->Text = LocalizationManager::T("button_hint");
            _btnReset->Text = LocalizationManager::T("button_reset");
            _btnRun->Text = LocalizationManager::T("button_run");

            if (_seconds > 0) {
                _timer->Start();
            } else {
                _timerLabel->Visible = false;
            }
            LocalizationManager::ApplyTo(this);
        }

    protected:
        ~PracticeForm()
        {
            if (components)
            {
                delete components;
            }
        }

    private:
        PlayerProgress^ _pp;
        Language^       _lang;
        Lesson^         _lesson;
        int             _hintIndex;
        int             _seconds;

        System::ComponentModel::IContainer^ components;
        System::Windows::Forms::Label^      _title;
        System::Windows::Forms::Label^      _desc;
        System::Windows::Forms::Label^      _timerLabel;
        HiScript::CodeEditor^               _editor;
        System::Windows::Forms::Label^      _outLabel;
        System::Windows::Forms::TextBox^    _output;
        HiScript::NeonButton^               _btnBack;
        HiScript::NeonButton^               _btnHint;
        HiScript::NeonButton^               _btnReset;
        HiScript::NeonButton^               _btnRun;
        System::Windows::Forms::Timer^      _timer;

#pragma region Windows Form Designer generated code
        void InitializeComponent(void)
        {
            this->components = (gcnew System::ComponentModel::Container());
            this->_title = (gcnew System::Windows::Forms::Label());
            this->_desc = (gcnew System::Windows::Forms::Label());
            this->_timerLabel = (gcnew System::Windows::Forms::Label());
            this->_editor = (gcnew HiScript::CodeEditor());
            this->_outLabel = (gcnew System::Windows::Forms::Label());
            this->_output = (gcnew System::Windows::Forms::TextBox());
            this->_btnBack = (gcnew HiScript::NeonButton());
            this->_btnHint = (gcnew HiScript::NeonButton());
            this->_btnReset = (gcnew HiScript::NeonButton());
            this->_btnRun = (gcnew HiScript::NeonButton());
            this->_timer = (gcnew System::Windows::Forms::Timer(this->components));
            this->SuspendLayout();
            //
            // _title
            //
            this->_title->AutoSize = true;
            this->_title->Font = (gcnew System::Drawing::Font(L"Segoe UI", 16, System::Drawing::FontStyle::Bold));
            this->_title->ForeColor = System::Drawing::Color::FromArgb(0, 255, 178);
            this->_title->Location = System::Drawing::Point(32, 16);
            this->_title->Name = L"_title";
            this->_title->Size = System::Drawing::Size(180, 30);
            this->_title->TabIndex = 0;
            this->_title->Text = L"Практика";
            //
            // _desc
            //
            this->_desc->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top
                | System::Windows::Forms::AnchorStyles::Left)
                | System::Windows::Forms::AnchorStyles::Right));
            this->_desc->Font = (gcnew System::Drawing::Font(L"Segoe UI", 11));
            this->_desc->ForeColor = System::Drawing::Color::FromArgb(232, 244, 253);
            this->_desc->Location = System::Drawing::Point(32, 50);
            this->_desc->Name = L"_desc";
            this->_desc->Size = System::Drawing::Size(800, 60);
            this->_desc->TabIndex = 1;
            this->_desc->Text = L"";
            //
            // _timerLabel
            //
            this->_timerLabel->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Top
                | System::Windows::Forms::AnchorStyles::Right));
            this->_timerLabel->Font = (gcnew System::Drawing::Font(L"Cascadia Code", 14, System::Drawing::FontStyle::Bold));
            this->_timerLabel->ForeColor = System::Drawing::Color::FromArgb(255, 45, 120);
            this->_timerLabel->Location = System::Drawing::Point(880, 24);
            this->_timerLabel->Name = L"_timerLabel";
            this->_timerLabel->Size = System::Drawing::Size(168, 25);
            this->_timerLabel->TabIndex = 2;
            this->_timerLabel->Text = L"00:00";
            this->_timerLabel->TextAlign = System::Drawing::ContentAlignment::MiddleRight;
            //
            // _editor
            //
            this->_editor->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top
                | System::Windows::Forms::AnchorStyles::Bottom)
                | System::Windows::Forms::AnchorStyles::Left)
                | System::Windows::Forms::AnchorStyles::Right);
            this->_editor->LanguageId = L"";
            this->_editor->Location = System::Drawing::Point(32, 120);
            this->_editor->Name = L"_editor";
            this->_editor->Size = System::Drawing::Size(1016, 380);
            this->_editor->TabIndex = 3;
            //
            // _outLabel
            //
            this->_outLabel->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom
                | System::Windows::Forms::AnchorStyles::Left));
            this->_outLabel->AutoSize = true;
            this->_outLabel->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Bold));
            this->_outLabel->ForeColor = System::Drawing::Color::FromArgb(255, 215, 0);
            this->_outLabel->Location = System::Drawing::Point(32, 510);
            this->_outLabel->Name = L"_outLabel";
            this->_outLabel->Size = System::Drawing::Size(80, 17);
            this->_outLabel->TabIndex = 4;
            this->_outLabel->Text = L"Вывод";
            //
            // _output
            //
            this->_output->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Bottom
                | System::Windows::Forms::AnchorStyles::Left)
                | System::Windows::Forms::AnchorStyles::Right));
            this->_output->BackColor = System::Drawing::Color::FromArgb(15, 22, 38);
            this->_output->Font = (gcnew System::Drawing::Font(L"Cascadia Code", 11));
            this->_output->ForeColor = System::Drawing::Color::FromArgb(232, 244, 253);
            this->_output->Location = System::Drawing::Point(32, 532);
            this->_output->Multiline = true;
            this->_output->Name = L"_output";
            this->_output->ReadOnly = true;
            this->_output->ScrollBars = System::Windows::Forms::ScrollBars::Vertical;
            this->_output->Size = System::Drawing::Size(1016, 130);
            this->_output->TabIndex = 5;
            //
            // _btnBack
            //
            this->_btnBack->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom
                | System::Windows::Forms::AnchorStyles::Left));
            this->_btnBack->GlowColor = System::Drawing::Color::FromArgb(255, 45, 120);
            this->_btnBack->Glyph = L"←";
            this->_btnBack->Location = System::Drawing::Point(32, 680);
            this->_btnBack->Name = L"_btnBack";
            this->_btnBack->Size = System::Drawing::Size(140, 48);
            this->_btnBack->TabIndex = 6;
            this->_btnBack->Text = L"Назад";
            this->_btnBack->Click += gcnew System::EventHandler(this, &PracticeForm::OnBack);
            //
            // _btnHint
            //
            this->_btnHint->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom
                | System::Windows::Forms::AnchorStyles::Left));
            this->_btnHint->GlowColor = System::Drawing::Color::FromArgb(255, 215, 0);
            this->_btnHint->Glyph = L"💡";
            this->_btnHint->Location = System::Drawing::Point(192, 680);
            this->_btnHint->Name = L"_btnHint";
            this->_btnHint->Size = System::Drawing::Size(160, 48);
            this->_btnHint->TabIndex = 7;
            this->_btnHint->Text = L"Подсказка";
            this->_btnHint->Click += gcnew System::EventHandler(this, &PracticeForm::OnHint);
            //
            // _btnReset
            //
            this->_btnReset->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom
                | System::Windows::Forms::AnchorStyles::Left));
            this->_btnReset->GlowColor = System::Drawing::Color::FromArgb(86, 156, 214);
            this->_btnReset->Glyph = L"↺";
            this->_btnReset->Location = System::Drawing::Point(372, 680);
            this->_btnReset->Name = L"_btnReset";
            this->_btnReset->Size = System::Drawing::Size(160, 48);
            this->_btnReset->TabIndex = 8;
            this->_btnReset->Text = L"Сбросить";
            this->_btnReset->Click += gcnew System::EventHandler(this, &PracticeForm::OnReset);
            //
            // _btnRun
            //
            this->_btnRun->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom
                | System::Windows::Forms::AnchorStyles::Right));
            this->_btnRun->GlowColor = System::Drawing::Color::FromArgb(0, 255, 178);
            this->_btnRun->Glyph = L"▶";
            this->_btnRun->Location = System::Drawing::Point(828, 680);
            this->_btnRun->Name = L"_btnRun";
            this->_btnRun->Size = System::Drawing::Size(220, 48);
            this->_btnRun->TabIndex = 9;
            this->_btnRun->Text = L"Запуск";
            this->_btnRun->Click += gcnew System::EventHandler(this, &PracticeForm::OnRun);
            //
            // _timer
            //
            this->_timer->Interval = 1000;
            this->_timer->Tick += gcnew System::EventHandler(this, &PracticeForm::OnTimer);
            //
            // PracticeForm
            //
            this->AutoScaleDimensions = System::Drawing::SizeF(7, 15);
            this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
            this->BackColor = System::Drawing::Color::FromArgb(10, 14, 26);
            this->ClientSize = System::Drawing::Size(1080, 760);
            this->Controls->Add(this->_btnRun);
            this->Controls->Add(this->_btnReset);
            this->Controls->Add(this->_btnHint);
            this->Controls->Add(this->_btnBack);
            this->Controls->Add(this->_output);
            this->Controls->Add(this->_outLabel);
            this->Controls->Add(this->_editor);
            this->Controls->Add(this->_timerLabel);
            this->Controls->Add(this->_desc);
            this->Controls->Add(this->_title);
            this->ForeColor = System::Drawing::Color::FromArgb(232, 244, 253);
            this->Name = L"PracticeForm";
            this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
            this->WindowState = System::Windows::Forms::FormWindowState::Maximized;
            this->Text = L"Hi Script!";
            this->ResumeLayout(false);
            this->PerformLayout();
        }
#pragma endregion

        System::Void OnTimer(System::Object^ /*s*/, System::EventArgs^ /*e*/)
        {
            _seconds--;
            _timerLabel->Text = String::Format("{0:00}:{1:00}", _seconds / 60, _seconds % 60);
            if (_seconds <= 0) {
                _timer->Stop();
                OnRun(nullptr, EventArgs::Empty);
            }
        }

        System::Void OnRun(System::Object^ /*s*/, System::EventArgs^ /*e*/)
        {
            if (_lesson->Practice == nullptr) return;
            Cursor = Cursors::WaitCursor;
            CodeValidationResult^ res = CodeValidator::Validate(
                _lang->Id, _editor->Text, _lesson->Practice->ExpectedOutput, "");
            Cursor = Cursors::Default;

            String^ msg = (res->ActualOutput == nullptr ? "" : res->ActualOutput);
            if (!String::IsNullOrEmpty(res->Diagnostic)) {
                msg += "\n\n" + res->Diagnostic;
            }
            _output->Text = msg;

            if (res->Success) {
                SoundService::Success();
                int xp = 40;
                if (_seconds > _lesson->Practice->TimeLimitSeconds / 2) xp = 60;
                if (_hintIndex == 0) xp = (int)(xp * 1.2);
                int gained = _pp->Hero->AddXp(xp);
                _pp->Hero->PracticesCompleted++;
                _pp->Save();
                DatabaseManager::Instance->SavePracticeResult(_pp->Hero->Id, _lesson->Id, true,
                    _lesson->Practice->TimeLimitSeconds - _seconds, _hintIndex);

                ResultsForm^ rf = gcnew ResultsForm(_pp,
                    LocalizationManager::T("practice_results_title"), 1, 1, gained);
                Hide(); rf->ShowDialog(); Close();
            } else {
                SoundService::Error();
                _pp->Hero->Lives = Math::Max(0, _pp->Hero->Lives - 1);
                _pp->Save();
            }
        }

        System::Void OnHint(System::Object^ /*s*/, System::EventArgs^ /*e*/)
        {
            if (_lesson->Practice == nullptr) return;
            if (_hintIndex >= _lesson->Practice->Hints->Count) {
                _output->Text = LocalizationManager::T("practice_no_more_hints");
                return;
            }
            _output->Text = "💡 " + _lesson->Practice->Hints[_hintIndex];
            _hintIndex++;
        }

        System::Void OnReset(System::Object^ /*s*/, System::EventArgs^ /*e*/)
        {
            _editor->Text = (_lesson->Practice == nullptr || _lesson->Practice->StarterCode == nullptr)
                ? "" : _lesson->Practice->StarterCode;
            _hintIndex = 0;
            _output->Clear();
        }

        System::Void OnBack(System::Object^ /*s*/, System::EventArgs^ /*e*/)
        {
            if (_timer != nullptr) _timer->Stop();
            Close();
        }
    };
}
