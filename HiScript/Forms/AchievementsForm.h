#pragma once
// =============================================================
// Hi Script! — галерея достижений (50+).
// Совместима с WinForms-дизайнером Visual Studio 2022.
// Разработчики: Hamroqulov Samirbek, Avezjanov Bobur, Sultonov Husan
// =============================================================

#include "../Data/PlayerProgress.h"
#include "../Data/ContentLoader.h"
#include "../Models/Achievement.h"
#include "../Controls/NeonButton.h"
#include "../Theme.h"
#include "../AppIcon.h"
#include "../Localization/LocalizationManager.h"

namespace HiScript {

    using namespace System;
    using namespace System::ComponentModel;
    using namespace System::Collections;
    using namespace System::Collections::Generic;
    using namespace System::Drawing;
    using namespace System::Windows::Forms;

    /// <summary>
    /// Сводка для AchievementsForm
    /// </summary>
    public ref class AchievementsForm : public System::Windows::Forms::Form
    {
    public:
        // Конструктор для WinForms-дизайнера Visual Studio (в runtime не используется).
        AchievementsForm(void)
        {
            InitializeComponent();
            AppIcon::ApplyToForm(this);
        }

        AchievementsForm(PlayerProgress^ pp)
        {
            _pp = pp;
            _all = ContentLoader::LoadAchievements();
            InitializeComponent();
            BackColor = Theme::Background;
            ForeColor = Theme::TextPrimary;
            Text = Theme::AppName + " — " + LocalizationManager::T("achievements_title");
            _title->Text = LocalizationManager::T("achievements_title");
            int unlocked = _pp->UnlockedAchievements->Count;
            int total = _all->Count;
            _stats->Text = LocalizationManager::T("achievements_stats", (Object^)unlocked, (Object^)total);
            _btnBack->Text = LocalizationManager::T("button_back");

            for each (Achievement^ a in _all) {
                bool isUnlocked = _pp->UnlockedAchievements->Contains(a->Id);
                if (a->Secret && !isUnlocked) continue;
                _grid->Controls->Add(MakeCard(a, isUnlocked));
            }
            LocalizationManager::ApplyTo(this);
        }

    protected:
        ~AchievementsForm()
        {
            if (components)
            {
                delete components;
            }
        }

    private:
        PlayerProgress^      _pp;
        List<Achievement^>^  _all;

        System::ComponentModel::IContainer^      components;
        System::Windows::Forms::Label^           _title;
        System::Windows::Forms::Label^           _stats;
        System::Windows::Forms::FlowLayoutPanel^ _grid;
        HiScript::NeonButton^                    _btnBack;

#pragma region Windows Form Designer generated code
        void InitializeComponent(void)
        {
            this->components = (gcnew System::ComponentModel::Container());
            this->_title = (gcnew System::Windows::Forms::Label());
            this->_stats = (gcnew System::Windows::Forms::Label());
            this->_grid = (gcnew System::Windows::Forms::FlowLayoutPanel());
            this->_btnBack = (gcnew HiScript::NeonButton());
            this->SuspendLayout();
            //
            // _title
            //
            this->_title->AutoSize = true;
            this->_title->Font = (gcnew System::Drawing::Font(L"Segoe UI", 22, System::Drawing::FontStyle::Bold));
            this->_title->ForeColor = System::Drawing::Color::FromArgb(255, 215, 0);
            this->_title->Location = System::Drawing::Point(32, 24);
            this->_title->Name = L"_title";
            this->_title->Size = System::Drawing::Size(180, 40);
            this->_title->TabIndex = 0;
            this->_title->Text = L"Достижения";
            //
            // _stats
            //
            this->_stats->AutoSize = true;
            this->_stats->Font = (gcnew System::Drawing::Font(L"Segoe UI", 12));
            this->_stats->ForeColor = System::Drawing::Color::FromArgb(90, 122, 154);
            this->_stats->Location = System::Drawing::Point(32, 70);
            this->_stats->Name = L"_stats";
            this->_stats->Size = System::Drawing::Size(180, 21);
            this->_stats->TabIndex = 1;
            this->_stats->Text = L"0 / 0";
            //
            // _grid
            //
            this->_grid->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top
                | System::Windows::Forms::AnchorStyles::Bottom)
                | System::Windows::Forms::AnchorStyles::Left)
                | System::Windows::Forms::AnchorStyles::Right);
            this->_grid->AutoScroll = true;
            this->_grid->BackColor = System::Drawing::Color::FromArgb(10, 14, 26);
            this->_grid->Location = System::Drawing::Point(32, 110);
            this->_grid->Name = L"_grid";
            this->_grid->Size = System::Drawing::Size(1016, 510);
            this->_grid->TabIndex = 2;
            //
            // _btnBack
            //
            this->_btnBack->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom
                | System::Windows::Forms::AnchorStyles::Left));
            this->_btnBack->GlowColor = System::Drawing::Color::FromArgb(255, 45, 120);
            this->_btnBack->Glyph = L"←";
            this->_btnBack->Location = System::Drawing::Point(32, 640);
            this->_btnBack->Name = L"_btnBack";
            this->_btnBack->Size = System::Drawing::Size(200, 48);
            this->_btnBack->TabIndex = 3;
            this->_btnBack->Text = L"Назад";
            this->_btnBack->Click += gcnew System::EventHandler(this, &AchievementsForm::OnBack);
            //
            // AchievementsForm
            //
            this->AutoScaleDimensions = System::Drawing::SizeF(7, 15);
            this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
            this->BackColor = System::Drawing::Color::FromArgb(10, 14, 26);
            this->ClientSize = System::Drawing::Size(1080, 720);
            this->Controls->Add(this->_btnBack);
            this->Controls->Add(this->_grid);
            this->Controls->Add(this->_stats);
            this->Controls->Add(this->_title);
            this->ForeColor = System::Drawing::Color::FromArgb(232, 244, 253);
            this->Name = L"AchievementsForm";
            this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
            this->WindowState = System::Windows::Forms::FormWindowState::Maximized;
            this->Text = L"Hi Script!";
            this->ResumeLayout(false);
            this->PerformLayout();
        }
#pragma endregion

        Control^ MakeCard(Achievement^ a, bool unlocked)
        {
            Panel^ card = gcnew Panel();
            card->Width = 280; card->Height = 92;
            card->BackColor = unlocked ? Theme::Panel : Theme::BackgroundAlt;
            card->Margin = System::Windows::Forms::Padding(8);
            card->Cursor = Cursors::Hand;
            card->Tag = false;
            card->Click += gcnew System::EventHandler(this, &AchievementsForm::OnAchievementClick);

            Label^ icon = gcnew Label();
            icon->Text = String::IsNullOrEmpty(a->Icon) ? L"⭐" : a->Icon;
            icon->Font = gcnew System::Drawing::Font(L"Segoe UI Emoji", 28, FontStyle::Bold);
            icon->ForeColor = unlocked ? Theme::AccentGold : Theme::TextMuted;
            icon->Width = 60; icon->Height = 60;
            icon->TextAlign = ContentAlignment::MiddleCenter;
            icon->Location = System::Drawing::Point(8, 12);
            card->Controls->Add(icon);

            Label^ tname = gcnew Label();
            tname->Text = LocalizationManager::T(a->TitleKey);
            tname->Font = gcnew System::Drawing::Font(L"Segoe UI", 11, FontStyle::Bold);
            tname->ForeColor = unlocked ? Theme::AccentPrimary : Theme::TextSecondary;
            tname->AutoSize = false;
            tname->Width = 198; tname->Height = 28;
            tname->Location = System::Drawing::Point(72, 14);
            tname->TextAlign = ContentAlignment::MiddleLeft;
            tname->Click += gcnew System::EventHandler(this, &AchievementsForm::OnAchievementClick);
            card->Controls->Add(tname);

            Label^ desc = gcnew Label();
            desc->Name = L"detail";
            desc->Text = LocalizationManager::T(a->DescKey);
            desc->Font = gcnew System::Drawing::Font(L"Segoe UI", 9);
            desc->ForeColor = Theme::TextPrimary;
            desc->AutoSize = false;
            desc->Width = 198; desc->Height = 74;
            desc->Location = System::Drawing::Point(72, 42);
            desc->Visible = false;
            desc->Click += gcnew System::EventHandler(this, &AchievementsForm::OnAchievementClick);
            card->Controls->Add(desc);

            Label^ reward = gcnew Label();
            reward->Name = L"detail";
            reward->Text = String::Format("+{0} XP   +{1} 🪙", a->XpReward, a->CoinReward);
            reward->Font = gcnew System::Drawing::Font(L"Cascadia Code", 9);
            reward->ForeColor = Theme::AccentGold;
            reward->AutoSize = false;
            reward->Width = card->Width - 16;
            reward->Height = 22;
            reward->Location = System::Drawing::Point(8, 122);
            reward->TextAlign = ContentAlignment::MiddleCenter;
            reward->Visible = false;
            reward->Click += gcnew System::EventHandler(this, &AchievementsForm::OnAchievementClick);
            card->Controls->Add(reward);

            Label^ tap = gcnew Label();
            tap->Name = L"tap";
            tap->Text = LocalizationManager::T("achievement_tap_details");
            tap->Font = gcnew System::Drawing::Font(L"Segoe UI", 8, FontStyle::Italic);
            tap->ForeColor = Theme::TextSecondary;
            tap->AutoSize = false;
            tap->Width = 198; tap->Height = 20;
            tap->Location = System::Drawing::Point(72, 52);
            tap->Click += gcnew System::EventHandler(this, &AchievementsForm::OnAchievementClick);
            card->Controls->Add(tap);

            return card;
        }

        System::Void OnAchievementClick(System::Object^ sender, System::EventArgs^ /*e*/)
        {
            Control^ ctrl = (Control^)sender;
            Panel^ card = dynamic_cast<Panel^>(ctrl);
            if (card == nullptr) card = dynamic_cast<Panel^>(ctrl->Parent);
            if (card == nullptr) return;

            bool expanded = false;
            if (card->Tag != nullptr) expanded = safe_cast<bool>(card->Tag);
            expanded = !expanded;
            card->Tag = expanded;
            card->Height = expanded ? 154 : 92;

            for each (Control^ child in card->Controls) {
                if (child->Name == L"tap") child->Visible = !expanded;
                else if (child->Name == L"detail") child->Visible = expanded;
            }
        }

        System::Void OnBack(System::Object^ /*s*/, System::EventArgs^ /*e*/) { Close(); }
    };
}
