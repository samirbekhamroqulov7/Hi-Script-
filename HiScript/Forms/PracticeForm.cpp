#include "PracticeForm.h"
#include "ResultsForm.h"
#include "../Theme.h"
#include "../Localization/LocalizationManager.h"
#include "../Services/CodeValidator.h"
#include "../Services/SoundService.h"
#include "../Data/DatabaseManager.h"
#include "../Controls/NeonButton.h"

using namespace System;
using namespace System::Drawing;
using namespace System::Windows::Forms;

namespace HiScript {

    PracticeForm::PracticeForm(PlayerProgress^ pp, Language^ lang, Lesson^ lesson) {
        _pp = pp; _lang = lang; _lesson = lesson;
        _hintIndex = 0;
        _seconds = lesson->Practice == nullptr ? 600 : lesson->Practice->TimeLimitSeconds;

        Text = Theme::AppName + " — " + LocalizationManager::T("practice_title");
        Width = 1080; Height = 760;
        StartPosition = FormStartPosition::CenterScreen;
        BackColor = Theme::Background;
        ForeColor = Theme::TextPrimary;
        Build();

        if (_seconds > 0) {
            _timer = gcnew Timer();
            _timer->Interval = 1000;
            _timer->Tick += gcnew EventHandler(this, &PracticeForm::OnTimer);
            _timer->Start();
        }
        LocalizationManager::ApplyTo(this);
    }

    void PracticeForm::Build() {
        Label^ title = gcnew Label();
        title->Text = _lesson->Practice == nullptr ? "" : _lesson->Practice->Title;
        title->Font = gcnew System::Drawing::Font("Segoe UI", 16, FontStyle::Bold);
        title->ForeColor = _lang->AccentColor();
        title->AutoSize = true;
        title->Location = Point(32, 16);
        Controls->Add(title);

        Label^ desc = gcnew Label();
        desc->Text = _lesson->Practice == nullptr ? "" : _lesson->Practice->Description;
        desc->Font = gcnew System::Drawing::Font("Segoe UI", 11);
        desc->ForeColor = Theme::TextPrimary;
        desc->AutoSize = false;
        desc->Width = ClientSize.Width - 250;
        desc->Height = 60;
        desc->Location = Point(32, 50);
        desc->Anchor = (AnchorStyles)(AnchorStyles::Top | AnchorStyles::Left | AnchorStyles::Right);
        Controls->Add(desc);

        _timerLabel = gcnew Label();
        _timerLabel->Font = gcnew System::Drawing::Font("Cascadia Code", 14, FontStyle::Bold);
        _timerLabel->ForeColor = Theme::AccentDanger;
        _timerLabel->Width = 180;
        _timerLabel->Location = Point(ClientSize.Width - 200, 24);
        _timerLabel->TextAlign = ContentAlignment::MiddleRight;
        _timerLabel->Anchor = (AnchorStyles)(AnchorStyles::Top | AnchorStyles::Right);
        Controls->Add(_timerLabel);

        _editor = gcnew CodeEditor();
        _editor->LanguageId = _lang->Id;
        _editor->Location = Point(32, 120);
        _editor->Size = System::Drawing::Size(ClientSize.Width - 64, 380);
        _editor->Anchor = (AnchorStyles)(AnchorStyles::Top | AnchorStyles::Left | AnchorStyles::Right | AnchorStyles::Bottom);
        _editor->Text = (_lesson->Practice != nullptr && _lesson->Practice->StarterCode != nullptr)
            ? _lesson->Practice->StarterCode : "";
        Controls->Add(_editor);

        Label^ outLbl = gcnew Label();
        outLbl->Text = LocalizationManager::T("practice_output");
        outLbl->Font = gcnew System::Drawing::Font("Segoe UI", 10, FontStyle::Bold);
        outLbl->ForeColor = Theme::AccentGold;
        outLbl->AutoSize = true;
        outLbl->Location = Point(32, 510);
        outLbl->Anchor = (AnchorStyles)(AnchorStyles::Bottom | AnchorStyles::Left);
        Controls->Add(outLbl);

        _output = gcnew TextBox();
        _output->Multiline = true;
        _output->ReadOnly = true;
        _output->ScrollBars = ::ScrollBars::Vertical;
        _output->BackColor = Theme::BackgroundAlt;
        _output->ForeColor = Theme::TextPrimary;
        _output->Font = gcnew System::Drawing::Font("Cascadia Code", 11);
        _output->Location = Point(32, 532);
        _output->Size = System::Drawing::Size(ClientSize.Width - 64, 130);
        _output->Anchor = (AnchorStyles)(AnchorStyles::Bottom | AnchorStyles::Left | AnchorStyles::Right);
        Controls->Add(_output);

        // Кнопки
        int yBtn = ClientSize.Height - 80;
        NeonButton^ back = gcnew NeonButton();
        back->Text = LocalizationManager::T("button_back"); back->Glyph = L"←";
        back->GlowColor = Theme::AccentDanger; back->Width = 140; back->Height = 48;
        back->Location = Point(32, yBtn);
        back->Anchor = (AnchorStyles)(AnchorStyles::Bottom | AnchorStyles::Left);
        back->Click += gcnew EventHandler(this, &PracticeForm::OnBack);
        Controls->Add(back);

        NeonButton^ hint = gcnew NeonButton();
        hint->Text = LocalizationManager::T("button_hint"); hint->Glyph = L"💡";
        hint->GlowColor = Theme::AccentGold; hint->Width = 160; hint->Height = 48;
        hint->Location = Point(192, yBtn);
        hint->Anchor = (AnchorStyles)(AnchorStyles::Bottom | AnchorStyles::Left);
        hint->Click += gcnew EventHandler(this, &PracticeForm::OnHint);
        Controls->Add(hint);

        NeonButton^ reset = gcnew NeonButton();
        reset->Text = LocalizationManager::T("button_reset"); reset->Glyph = L"↺";
        reset->GlowColor = Theme::AccentBlue; reset->Width = 160; reset->Height = 48;
        reset->Location = Point(372, yBtn);
        reset->Anchor = (AnchorStyles)(AnchorStyles::Bottom | AnchorStyles::Left);
        reset->Click += gcnew EventHandler(this, &PracticeForm::OnReset);
        Controls->Add(reset);

        NeonButton^ run = gcnew NeonButton();
        run->Text = LocalizationManager::T("button_run"); run->Glyph = L"▶";
        run->GlowColor = Theme::AccentPrimary; run->Width = 220; run->Height = 48;
        run->Location = Point(ClientSize.Width - 252, yBtn);
        run->Anchor = (AnchorStyles)(AnchorStyles::Bottom | AnchorStyles::Right);
        run->Click += gcnew EventHandler(this, &PracticeForm::OnRun);
        Controls->Add(run);
    }

    void PracticeForm::OnTimer(Object^ /*s*/, EventArgs^ /*e*/) {
        _seconds--;
        _timerLabel->Text = String::Format("{0:00}:{1:00}", _seconds / 60, _seconds % 60);
        if (_seconds <= 0) {
            _timer->Stop();
            OnRun(nullptr, EventArgs::Empty);
        }
    }

    void PracticeForm::OnRun(Object^ /*s*/, EventArgs^ /*e*/) {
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
            int gained = _pp->Player->AddXp(xp);
            _pp->Player->PracticesCompleted++;
            _pp->Save();
            DatabaseManager::Instance->SavePracticeResult(_pp->Player->Id, _lesson->Id, true,
                _lesson->Practice->TimeLimitSeconds - _seconds, _hintIndex);

            ResultsForm^ rf = gcnew ResultsForm(_pp,
                LocalizationManager::T("practice_results_title"), 1, 1, gained);
            Hide(); rf->ShowDialog(); Close();
        } else {
            SoundService::Error();
            _pp->Player->Lives = Math::Max(0, _pp->Player->Lives - 1);
            _pp->Save();
        }
    }

    void PracticeForm::OnHint(Object^ /*s*/, EventArgs^ /*e*/) {
        if (_lesson->Practice == nullptr) return;
        if (_hintIndex >= _lesson->Practice->Hints->Count) {
            _output->Text = LocalizationManager::T("practice_no_more_hints");
            return;
        }
        _output->Text = "💡 " + _lesson->Practice->Hints[_hintIndex];
        _hintIndex++;
    }

    void PracticeForm::OnReset(Object^ /*s*/, EventArgs^ /*e*/) {
        _editor->Text = (_lesson->Practice == nullptr || _lesson->Practice->StarterCode == nullptr)
            ? "" : _lesson->Practice->StarterCode;
        _hintIndex = 0;
        _output->Clear();
    }

    void PracticeForm::OnBack(Object^ /*s*/, EventArgs^ /*e*/) {
        if (_timer != nullptr) _timer->Stop();
        Close();
    }
}
