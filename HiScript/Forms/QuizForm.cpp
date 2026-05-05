#include "QuizForm.h"
#include "ResultsForm.h"
#include "../Theme.h"
#include "../Localization/LocalizationManager.h"
#include "../Services/SoundService.h"
#include "../Data/DatabaseManager.h"

using namespace System;
using namespace System::Drawing;
using namespace System::Windows::Forms;

namespace HiScript {

    QuizForm::QuizForm(PlayerProgress^ pp, Lesson^ lesson) {
        _pp = pp; _lesson = lesson;
        _idx = 0; _correct = 0; _selected = -1;
        _seconds = (lesson->Quiz != nullptr ? lesson->Quiz->TimeLimitSeconds : 0);

        Text = Theme::AppName + " — " + LocalizationManager::T("quiz_title");
        Width = 880; Height = 620;
        StartPosition = FormStartPosition::CenterScreen;
        BackColor = Theme::Background;
        ForeColor = Theme::TextPrimary;
        Build();
        ShowQuestion();
        if (_seconds > 0) {
            _timer = gcnew Timer();
            _timer->Interval = 1000;
            _timer->Tick += gcnew EventHandler(this, &QuizForm::OnTimer);
            _timer->Start();
        }
        LocalizationManager::ApplyTo(this);
    }

    void QuizForm::Build() {
        _qNum = gcnew Label();
        _qNum->Font = gcnew System::Drawing::Font("Cascadia Code", 11, FontStyle::Bold);
        _qNum->ForeColor = Theme::AccentGold;
        _qNum->AutoSize = true;
        _qNum->Location = Point(32, 24);
        Controls->Add(_qNum);

        _timerLabel = gcnew Label();
        _timerLabel->Font = gcnew System::Drawing::Font("Cascadia Code", 14, FontStyle::Bold);
        _timerLabel->ForeColor = Theme::AccentDanger;
        _timerLabel->AutoSize = true;
        _timerLabel->Location = Point(ClientSize.Width - 100, 24);
        _timerLabel->Anchor = (AnchorStyles)(AnchorStyles::Top | AnchorStyles::Right);
        Controls->Add(_timerLabel);

        _progress = gcnew NeonProgressBar();
        _progress->Location = Point(32, 56);
        _progress->Width = ClientSize.Width - 64;
        _progress->Height = 14;
        _progress->Anchor = (AnchorStyles)(AnchorStyles::Top | AnchorStyles::Left | AnchorStyles::Right);
        Controls->Add(_progress);

        _qText = gcnew Label();
        _qText->Font = gcnew System::Drawing::Font("Segoe UI", 16, FontStyle::Bold);
        _qText->ForeColor = Theme::TextPrimary;
        _qText->AutoSize = false;
        _qText->Width = ClientSize.Width - 64;
        _qText->Height = 100;
        _qText->Location = Point(32, 90);
        _qText->Anchor = (AnchorStyles)(AnchorStyles::Top | AnchorStyles::Left | AnchorStyles::Right);
        Controls->Add(_qText);

        _options = gcnew array<NeonButton^>(4);
        for (int i = 0; i < 4; i++) {
            NeonButton^ b = gcnew NeonButton();
            b->Width = ClientSize.Width - 64;
            b->Height = 56;
            b->Location = Point(32, 200 + i * 64);
            b->GlowColor = Theme::AccentBlue;
            b->Tag = i;
            b->Click += gcnew EventHandler(this, &QuizForm::OnAnswer);
            b->Anchor = (AnchorStyles)(AnchorStyles::Top | AnchorStyles::Left | AnchorStyles::Right);
            Controls->Add(b);
            _options[i] = b;
        }

        _next = gcnew NeonButton();
        _next->Text = LocalizationManager::T("button_next");
        _next->Glyph = L"→";
        _next->GlowColor = Theme::AccentPrimary;
        _next->Width = 200; _next->Height = 48;
        _next->Location = Point(ClientSize.Width - 232, ClientSize.Height - 72);
        _next->Anchor = (AnchorStyles)(AnchorStyles::Bottom | AnchorStyles::Right);
        _next->Enabled = false;
        _next->Click += gcnew EventHandler(this, &QuizForm::OnNext);
        Controls->Add(_next);
    }

    void QuizForm::ShowQuestion() {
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
        _next->Enabled = false;
    }

    void QuizForm::OnAnswer(Object^ s, EventArgs^ /*e*/) {
        NeonButton^ b = (NeonButton^)s;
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
        _next->Enabled = true;
    }

    void QuizForm::OnNext(Object^ /*s*/, EventArgs^ /*e*/) {
        _idx++;
        if (_idx >= _lesson->Quiz->Questions->Count) Finish();
        else ShowQuestion();
    }

    void QuizForm::OnTimer(Object^ /*s*/, EventArgs^ /*e*/) {
        _seconds--;
        _timerLabel->Text = String::Format("{0:00}:{1:00}", _seconds / 60, _seconds % 60);
        if (_seconds <= 0) {
            _timer->Stop();
            Finish();
        }
    }

    void QuizForm::Finish() {
        if (_timer != nullptr) _timer->Stop();
        int total = _lesson->Quiz->Questions->Count;
        int score = _correct;
        int pct = total == 0 ? 0 : (int)((score * 100.0) / total);
        int xp = 20;
        if (pct >= 100) {
            xp = 50;
            _pp->Player->PerfectScores++;
            _pp->UnlockAchievement("perfectionist");
        } else if (pct >= 80) xp = 35;
        else if (pct >= 60) xp = 20;
        else xp = 5;
        int gained = _pp->Player->AddXp(xp);
        _pp->Player->QuizzesCompleted++;
        _pp->Save();
        DatabaseManager::Instance->SaveQuizResult(_pp->Player->Id, _lesson->Id, score, total,
            (_lesson->Quiz->TimeLimitSeconds == 0) ? 0 : Math::Max(0, _lesson->Quiz->TimeLimitSeconds - _seconds));

        ResultsForm^ rf = gcnew ResultsForm(_pp,
            LocalizationManager::T("quiz_results_title"),
            score, total, gained);
        Hide();
        rf->ShowDialog();
        Close();
    }
}
