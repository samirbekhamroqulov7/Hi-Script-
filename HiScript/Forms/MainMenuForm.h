#pragma once
// =============================================================
// Hi Script! — главное меню.
// Совместима с WinForms-дизайнером Visual Studio 2022.
// Разработчик: Hamroqulov Samirbek
// =============================================================

#include "../Controls/NeonButton.h"
#include "../Controls/XPBar.h"
#include "../Data/PlayerProgress.h"
#include "../Theme.h"
#include "../Localization/LocalizationManager.h"
#include "LanguageSelectForm.h"
#include "LeaderboardForm.h"
#include "AchievementsForm.h"
#include "SettingsForm.h"

namespace HiScript {

    using namespace System;
    using namespace System::ComponentModel;
    using namespace System::Collections;
    using namespace System::Drawing;
    using namespace System::Drawing::Drawing2D;
    using namespace System::Drawing::Text;
    using namespace System::Windows::Forms;

    /// <summary>
    /// Сводка для MainMenuForm
    /// </summary>
    public ref class MainMenuForm : public System::Windows::Forms::Form
    {
    public:
        // Конструктор для WinForms-дизайнера Visual Studio (в runtime не используется).
        MainMenuForm(void)
        {
            InitializeComponent();
        }

        MainMenuForm(PlayerProgress^ pp)
        {
            _pp = pp;
            InitializeComponent();
            BackColor = Theme::Background;
            ForeColor = Theme::TextPrimary;
            DoubleBuffered = true;
            SetStyle(ControlStyles::AllPaintingInWmPaint |
                     ControlStyles::UserPaint |
                     ControlStyles::OptimizedDoubleBuffer, true);
            Text = Theme::AppName + " — " + LocalizationManager::T("menu_title");
            _xpBar->PlayerInfo = _pp->Hero;
            _coins->Text = L"🪙 " + _pp->Hero->Coins;
            _lives->Text = L"❤ " + _pp->Hero->Lives + "/" + _pp->Hero->MaxLives;
            _streak->Text = L"🔥 " + _pp->Hero->StreakDays + " " + LocalizationManager::T("days");
            _btnPlay->Text = LocalizationManager::T("menu_play");
            _btnLeaderboards->Text = LocalizationManager::T("menu_leaderboards");
            _btnAchievements->Text = LocalizationManager::T("menu_achievements");
            _btnSettings->Text = LocalizationManager::T("menu_settings");
            _btnExit->Text = LocalizationManager::T("menu_exit");
            LocalizationManager::ApplyTo(this);
        }

    protected:
        ~MainMenuForm()
        {
            if (components)
            {
                delete components;
            }
        }

        virtual void OnPaint(PaintEventArgs^ e) override
        {
            Form::OnPaint(e);
            Graphics^ g = e->Graphics;
            g->SmoothingMode = SmoothingMode::AntiAlias;
            g->TextRenderingHint = TextRenderingHint::ClearTypeGridFit;

            System::Drawing::Font^ logoFont = gcnew System::Drawing::Font(L"Segoe UI", 48, FontStyle::Bold);
            SolidBrush^ logoBrush = gcnew SolidBrush(Theme::AccentPrimary);
            StringFormat^ sf = gcnew StringFormat();
            sf->Alignment = StringAlignment::Center;
            sf->LineAlignment = StringAlignment::Center;
            System::Drawing::Rectangle title(0, 100, Width, 80);
            g->DrawString(Theme::AppName, logoFont, logoBrush, title, sf);
            delete logoFont;
            delete logoBrush;

            System::Drawing::Font^ subFont = gcnew System::Drawing::Font(L"Segoe UI", 12);
            SolidBrush^ subBrush = gcnew SolidBrush(Theme::TextSecondary);
            System::Drawing::Rectangle sub(0, 188, Width, 22);
            g->DrawString(LocalizationManager::T("menu_subtitle"), subFont, subBrush, sub, sf);

            System::Drawing::Rectangle foot(0, Height - 36, Width, 24);
            g->DrawString("© " + Theme::Developer + " — Hi Script! v" + Theme::AppVersion,
                subFont, subBrush, foot, sf);
            delete subFont;
            delete subBrush;
        }

    private:
        PlayerProgress^ _pp;

        System::ComponentModel::IContainer^ components;

        HiScript::XPBar^                _xpBar;
        System::Windows::Forms::Label^  _coins;
        System::Windows::Forms::Label^  _lives;
        System::Windows::Forms::Label^  _streak;
        HiScript::NeonButton^           _btnPlay;
        HiScript::NeonButton^           _btnLeaderboards;
        HiScript::NeonButton^           _btnAchievements;
        HiScript::NeonButton^           _btnSettings;
        HiScript::NeonButton^           _btnExit;

#pragma region Windows Form Designer generated code
        void InitializeComponent(void)
        {
            this->components = (gcnew System::ComponentModel::Container());
            this->_xpBar = (gcnew HiScript::XPBar());
            this->_coins = (gcnew System::Windows::Forms::Label());
            this->_lives = (gcnew System::Windows::Forms::Label());
            this->_streak = (gcnew System::Windows::Forms::Label());
            this->_btnPlay = (gcnew HiScript::NeonButton());
            this->_btnLeaderboards = (gcnew HiScript::NeonButton());
            this->_btnAchievements = (gcnew HiScript::NeonButton());
            this->_btnSettings = (gcnew HiScript::NeonButton());
            this->_btnExit = (gcnew HiScript::NeonButton());
            this->SuspendLayout();
            //
            // _xpBar
            //
            this->_xpBar->Location = System::Drawing::Point(32, 24);
            this->_xpBar->Name = L"_xpBar";
            this->_xpBar->Size = System::Drawing::Size(320, 50);
            this->_xpBar->TabIndex = 0;
            //
            // _coins
            //
            this->_coins->AutoSize = true;
            this->_coins->Font = (gcnew System::Drawing::Font(L"Segoe UI", 13, System::Drawing::FontStyle::Bold));
            this->_coins->ForeColor = System::Drawing::Color::FromArgb(255, 215, 0);
            this->_coins->Location = System::Drawing::Point(380, 36);
            this->_coins->Name = L"_coins";
            this->_coins->Size = System::Drawing::Size(60, 23);
            this->_coins->TabIndex = 1;
            this->_coins->Text = L"0";
            //
            // _lives
            //
            this->_lives->AutoSize = true;
            this->_lives->Font = (gcnew System::Drawing::Font(L"Segoe UI", 13, System::Drawing::FontStyle::Bold));
            this->_lives->ForeColor = System::Drawing::Color::FromArgb(255, 45, 120);
            this->_lives->Location = System::Drawing::Point(500, 36);
            this->_lives->Name = L"_lives";
            this->_lives->Size = System::Drawing::Size(60, 23);
            this->_lives->TabIndex = 2;
            this->_lives->Text = L"5/5";
            //
            // _streak
            //
            this->_streak->AutoSize = true;
            this->_streak->Font = (gcnew System::Drawing::Font(L"Segoe UI", 13, System::Drawing::FontStyle::Bold));
            this->_streak->ForeColor = System::Drawing::Color::FromArgb(0, 255, 178);
            this->_streak->Location = System::Drawing::Point(620, 36);
            this->_streak->Name = L"_streak";
            this->_streak->Size = System::Drawing::Size(60, 23);
            this->_streak->TabIndex = 3;
            this->_streak->Text = L"0";
            //
            // _btnPlay
            //
            this->_btnPlay->GlowColor = System::Drawing::Color::FromArgb(0, 255, 178);
            this->_btnPlay->Glyph = L"▶";
            this->_btnPlay->Location = System::Drawing::Point(332, 280);
            this->_btnPlay->Name = L"_btnPlay";
            this->_btnPlay->Size = System::Drawing::Size(360, 64);
            this->_btnPlay->TabIndex = 4;
            this->_btnPlay->Text = L"Играть";
            this->_btnPlay->Click += gcnew System::EventHandler(this, &MainMenuForm::OnPlay);
            //
            // _btnLeaderboards
            //
            this->_btnLeaderboards->GlowColor = System::Drawing::Color::FromArgb(255, 215, 0);
            this->_btnLeaderboards->Glyph = L"🏆";
            this->_btnLeaderboards->Location = System::Drawing::Point(332, 360);
            this->_btnLeaderboards->Name = L"_btnLeaderboards";
            this->_btnLeaderboards->Size = System::Drawing::Size(360, 64);
            this->_btnLeaderboards->TabIndex = 5;
            this->_btnLeaderboards->Text = L"Рейтинг";
            this->_btnLeaderboards->Click += gcnew System::EventHandler(this, &MainMenuForm::OnLeaderboards);
            //
            // _btnAchievements
            //
            this->_btnAchievements->GlowColor = System::Drawing::Color::FromArgb(86, 156, 214);
            this->_btnAchievements->Glyph = L"⭐";
            this->_btnAchievements->Location = System::Drawing::Point(332, 440);
            this->_btnAchievements->Name = L"_btnAchievements";
            this->_btnAchievements->Size = System::Drawing::Size(360, 64);
            this->_btnAchievements->TabIndex = 6;
            this->_btnAchievements->Text = L"Достижения";
            this->_btnAchievements->Click += gcnew System::EventHandler(this, &MainMenuForm::OnAchievements);
            //
            // _btnSettings
            //
            this->_btnSettings->GlowColor = System::Drawing::Color::FromArgb(197, 134, 192);
            this->_btnSettings->Glyph = L"⚙";
            this->_btnSettings->Location = System::Drawing::Point(332, 520);
            this->_btnSettings->Name = L"_btnSettings";
            this->_btnSettings->Size = System::Drawing::Size(360, 64);
            this->_btnSettings->TabIndex = 7;
            this->_btnSettings->Text = L"Настройки";
            this->_btnSettings->Click += gcnew System::EventHandler(this, &MainMenuForm::OnSettings);
            //
            // _btnExit
            //
            this->_btnExit->GlowColor = System::Drawing::Color::FromArgb(255, 45, 120);
            this->_btnExit->Glyph = L"⏻";
            this->_btnExit->Location = System::Drawing::Point(332, 600);
            this->_btnExit->Name = L"_btnExit";
            this->_btnExit->Size = System::Drawing::Size(360, 64);
            this->_btnExit->TabIndex = 8;
            this->_btnExit->Text = L"Выход";
            this->_btnExit->Click += gcnew System::EventHandler(this, &MainMenuForm::OnExit);
            //
            // MainMenuForm
            //
            this->AutoScaleDimensions = System::Drawing::SizeF(7, 15);
            this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
            this->BackColor = System::Drawing::Color::FromArgb(10, 14, 26);
            this->ClientSize = System::Drawing::Size(1024, 720);
            this->Controls->Add(this->_btnExit);
            this->Controls->Add(this->_btnSettings);
            this->Controls->Add(this->_btnAchievements);
            this->Controls->Add(this->_btnLeaderboards);
            this->Controls->Add(this->_btnPlay);
            this->Controls->Add(this->_streak);
            this->Controls->Add(this->_lives);
            this->Controls->Add(this->_coins);
            this->Controls->Add(this->_xpBar);
            this->ForeColor = System::Drawing::Color::FromArgb(232, 244, 253);
            this->MinimumSize = System::Drawing::Size(900, 640);
            this->Name = L"MainMenuForm";
            this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
            this->Text = L"Hi Script!";
            this->ResumeLayout(false);
            this->PerformLayout();
        }
#pragma endregion

        System::Void OnPlay(System::Object^ /*s*/, System::EventArgs^ /*e*/)
        {
            LanguageSelectForm^ f = gcnew LanguageSelectForm(_pp);
            Hide();
            f->ShowDialog();
            _xpBar->PlayerInfo = _pp->Hero;
            Show();
            Refresh();
        }
        System::Void OnLeaderboards(System::Object^ /*s*/, System::EventArgs^ /*e*/)
        {
            LeaderboardForm^ f = gcnew LeaderboardForm(_pp);
            Hide();
            f->ShowDialog();
            Show();
        }
        System::Void OnAchievements(System::Object^ /*s*/, System::EventArgs^ /*e*/)
        {
            AchievementsForm^ f = gcnew AchievementsForm(_pp);
            Hide();
            f->ShowDialog();
            Show();
        }
        System::Void OnSettings(System::Object^ /*s*/, System::EventArgs^ /*e*/)
        {
            SettingsForm^ f = gcnew SettingsForm(_pp);
            Hide();
            f->ShowDialog();
            Show();
            LocalizationManager::ApplyTo(this);
            Refresh();
        }
        System::Void OnExit(System::Object^ /*s*/, System::EventArgs^ /*e*/)
        {
            _pp->Save();
            Application::Exit();
        }
    };
}
