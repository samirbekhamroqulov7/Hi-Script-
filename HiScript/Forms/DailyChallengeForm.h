#pragma once
// =============================================================
// Hi Script! — форма ежедневного задания.
// Использует DailyChallengeService для получения текущего задания
// и начисления награды при выполнении.
// =============================================================

#include "../Theme.h"
#include "../AppIcon.h"
#include "../Localization/LocalizationManager.h"
#include "../Data/DailyChallengeService.h"
#include "../Data/PlayerProgress.h"
#include "../Controls/NeonButton.h"

namespace HiScript {

    using namespace System;
    using namespace System::Drawing;
    using namespace System::Drawing::Drawing2D;
    using namespace System::Windows::Forms;

    public ref class DailyChallengeForm : public Form {
    public:
        DailyChallengeForm() { InitializeComponent();
            AppIcon::ApplyToForm(this); }

        DailyChallengeForm(PlayerProgress^ pp) {
            _pp = pp;
            InitializeComponent();
            BackColor = Theme::Background;
            ForeColor = Theme::TextPrimary;
            DoubleBuffered = true;
            Text = LocalizationManager::T("daily_challenge_title");
            _challenge = DailyChallengeService::Today();
            UpdateUi();
        }

    protected:
        ~DailyChallengeForm() { if (components) delete components; }

        virtual void OnPaint(PaintEventArgs^ e) override {
            Form::OnPaint(e);
            Graphics^ g = e->Graphics;
            g->SmoothingMode = SmoothingMode::AntiAlias;
            // Заголовок
            System::Drawing::Font^ titleFont = gcnew System::Drawing::Font(L"Segoe UI", 22, FontStyle::Bold);
            SolidBrush^ tb = gcnew SolidBrush(Theme::AccentPrimary);
            StringFormat^ sf = gcnew StringFormat();
            sf->Alignment = StringAlignment::Center;
            g->DrawString(L"⚡ " + LocalizationManager::T("daily_challenge_title"),
                titleFont, tb, System::Drawing::Rectangle(0, 18, Width, 40), sf);
            delete titleFont; delete tb;
        }

    private:
        PlayerProgress^   _pp;
        DailyChallenge^   _challenge;
        System::ComponentModel::IContainer^ components;

        Label^      _lblName;
        Label^      _lblDescription;
        Label^      _lblReward;
        Label^      _lblStatus;
        NeonButton^ _btnStart;
        NeonButton^ _btnClose;

        void UpdateUi() {
            if (_challenge == nullptr) return;
            _lblName->Text = LocalizationManager::T(_challenge->TitleKey) +
                              L" — " + _challenge->LanguageId->ToUpper();
            _lblDescription->Text = LocalizationManager::T(_challenge->DescriptionKey);
            _lblReward->Text = String::Format(L"🏆 +{0} XP   🪙 +{1}",
                _challenge->RewardXp, _challenge->RewardCoins);
            if (_challenge->Completed) {
                _lblStatus->Text = LocalizationManager::T("daily_challenge_done");
                _lblStatus->ForeColor = Theme::AccentGold;
                _btnStart->Enabled = false;
                _btnStart->Text = LocalizationManager::T("daily_challenge_done_short");
            } else {
                _lblStatus->Text = LocalizationManager::T("daily_challenge_active");
                _lblStatus->ForeColor = Theme::AccentPrimary;
                _btnStart->Enabled = true;
                _btnStart->Text = LocalizationManager::T("daily_challenge_start");
            }
        }

#pragma region Designer
        void InitializeComponent() {
            this->components = gcnew System::ComponentModel::Container();
            this->_lblName        = gcnew Label();
            this->_lblDescription = gcnew Label();
            this->_lblReward      = gcnew Label();
            this->_lblStatus      = gcnew Label();
            this->_btnStart       = gcnew NeonButton();
            this->_btnClose       = gcnew NeonButton();
            this->SuspendLayout();
            //
            // _lblName
            //
            this->_lblName->AutoSize = false;
            this->_lblName->Font = gcnew System::Drawing::Font(L"Segoe UI", 16, FontStyle::Bold);
            this->_lblName->ForeColor = System::Drawing::Color::FromArgb(232, 244, 253);
            this->_lblName->Location = System::Drawing::Point(60, 90);
            this->_lblName->Size = System::Drawing::Size(680, 40);
            this->_lblName->TextAlign = ContentAlignment::MiddleCenter;
            this->_lblName->Text = L"Daily Challenge";
            //
            // _lblDescription
            //
            this->_lblDescription->AutoSize = false;
            this->_lblDescription->Font = gcnew System::Drawing::Font(L"Segoe UI", 12);
            this->_lblDescription->ForeColor = System::Drawing::Color::FromArgb(180, 200, 220);
            this->_lblDescription->Location = System::Drawing::Point(60, 140);
            this->_lblDescription->Size = System::Drawing::Size(680, 100);
            this->_lblDescription->TextAlign = ContentAlignment::MiddleCenter;
            this->_lblDescription->Text = L"";
            //
            // _lblReward
            //
            this->_lblReward->AutoSize = false;
            this->_lblReward->Font = gcnew System::Drawing::Font(L"Segoe UI", 14, FontStyle::Bold);
            this->_lblReward->ForeColor = System::Drawing::Color::FromArgb(255, 215, 0);
            this->_lblReward->Location = System::Drawing::Point(60, 250);
            this->_lblReward->Size = System::Drawing::Size(680, 30);
            this->_lblReward->TextAlign = ContentAlignment::MiddleCenter;
            //
            // _lblStatus
            //
            this->_lblStatus->AutoSize = false;
            this->_lblStatus->Font = gcnew System::Drawing::Font(L"Segoe UI", 12, FontStyle::Italic);
            this->_lblStatus->ForeColor = System::Drawing::Color::FromArgb(0, 255, 178);
            this->_lblStatus->Location = System::Drawing::Point(60, 290);
            this->_lblStatus->Size = System::Drawing::Size(680, 30);
            this->_lblStatus->TextAlign = ContentAlignment::MiddleCenter;
            //
            // _btnStart
            //
            this->_btnStart->GlowColor = System::Drawing::Color::FromArgb(0, 255, 178);
            this->_btnStart->Glyph = L"▶";
            this->_btnStart->Location = System::Drawing::Point(220, 360);
            this->_btnStart->Size = System::Drawing::Size(360, 64);
            this->_btnStart->Text = L"Начать";
            this->_btnStart->Click += gcnew EventHandler(this, &DailyChallengeForm::OnStart);
            //
            // _btnClose
            //
            this->_btnClose->GlowColor = System::Drawing::Color::FromArgb(255, 45, 120);
            this->_btnClose->Glyph = L"✕";
            this->_btnClose->Location = System::Drawing::Point(220, 440);
            this->_btnClose->Size = System::Drawing::Size(360, 56);
            this->_btnClose->Text = L"Закрыть";
            this->_btnClose->Click += gcnew EventHandler(this, &DailyChallengeForm::OnCloseClick);
            //
            // DailyChallengeForm
            //
            this->BackColor = System::Drawing::Color::FromArgb(10, 14, 26);
            this->ClientSize = System::Drawing::Size(800, 540);
            this->Controls->Add(this->_btnClose);
            this->Controls->Add(this->_btnStart);
            this->Controls->Add(this->_lblStatus);
            this->Controls->Add(this->_lblReward);
            this->Controls->Add(this->_lblDescription);
            this->Controls->Add(this->_lblName);
            this->Name = L"DailyChallengeForm";
            this->StartPosition = FormStartPosition::CenterParent;
            this->WindowState = FormWindowState::Maximized;
            this->Text = L"Daily Challenge";
            this->ResumeLayout(false);
        }
#pragma endregion

        void OnStart(Object^ /*s*/, EventArgs^ /*e*/) {
            if (_challenge == nullptr || _pp == nullptr) return;
            // Простейшая реализация: засчитываем сразу как выполненное.
            // В Phase 2 — здесь будет переход в LessonForm/QuizForm/PracticeForm
            // с уроком _challenge->TaskRef.
            if (DailyChallengeService::Complete(_challenge, _pp->Hero)) {
                _pp->Save();
                MessageBox::Show(this,
                    String::Format(L"Поздравляем!\nВы получили +{0} XP и +{1} монет.",
                        _challenge->RewardXp, _challenge->RewardCoins),
                    L"Hi Script!",
                    MessageBoxButtons::OK, MessageBoxIcon::Information);
                _challenge->Completed = true;
                UpdateUi();
            }
        }

        void OnCloseClick(Object^ /*s*/, EventArgs^ /*e*/) { Close(); }
    };
}
