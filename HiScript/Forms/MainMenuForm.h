#pragma once
// =============================================================
// Hi Script! — главное меню.
// Совместима с WinForms-дизайнером Visual Studio 2022.
// Разработчики: Hamroqulov Samirbek, Avezjanov Bobur, Sultonov Husan
// =============================================================

#include "../Controls/NeonButton.h"
#include "../Controls/AvatarViewHelper.h"
#include "../Controls/XPBar.h"
#include "../Data/PlayerProgress.h"
#include "../Data/StreakManager.h"
#include "../Data/DailyChallengeService.h"
#include "../Theme.h"
#include "../AppIcon.h"
#include "../Localization/LocalizationManager.h"
#include "LanguageSelectForm.h"
#include "LeaderboardForm.h"
#include "AchievementsForm.h"
#include "SettingsForm.h"
#include "DailyChallengeForm.h"
#include "AiTutorForm.h"
#include "MiniGamesForm.h"
#include "LoginForm.h"
#include "EditProfileForm.h"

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
            ApplyThemeToMenu();
            AppIcon::ApplyToForm(this);
            DoubleBuffered = true;
            AutoScroll = true;
            SetStyle(ControlStyles::AllPaintingInWmPaint |
                     ControlStyles::UserPaint |
                     ControlStyles::OptimizedDoubleBuffer, true);

            // Устанавливаем теги для автоматического обновления текстов
            this->Tag = "title:menu_title";
            _btnPlay->Tag = "text:menu_play";
            _btnLeaderboards->Tag = "text:menu_leaderboards";
            _btnAchievements->Tag = "text:menu_achievements";
            _btnSettings->Tag = "text:menu_settings";
            _btnMiniGames->Tag = "text:menu_minigames";
            _btnExit->Tag = "text:menu_exit";
            _btnDaily->Tag = "text:menu_daily";
            _btnAi->Tag = "text:menu_ai_tutor";
            _btnEditProfile->Tag = "text:menu_edit_profile";

            // Обновляем текстовые строки
            UpdateTexts();

            // Регистрируем форму для автоматического обновления при смене языка
            LocalizationManager::RegisterForm(this);

            // Регистрируем дневной заход в streak.
            try {
                StreakState^ st = StreakManager::LoadOrDefault();
                StreakManager::RegisterDailyLogin(st, _pp->Hero);
                _streak->Text = L"🔥 " + _pp->Hero->StreakDays + " " + LocalizationManager::T("days");
            } catch (...) {}

            LocalizationManager::ApplyTo(this);
            LayoutMenu();
        }

        void UpdateTexts()
        {
            Text = Theme::AppName + " — " + LocalizationManager::T("menu_title");
            _xpBar->PlayerInfo = _pp->Hero;
            _coins->Text = L"🪙 " + _pp->Hero->Coins;
            _lives->Text = L"❤ " + _pp->Hero->Lives + "/" + _pp->Hero->MaxLives;
            _streak->Text = L"🔥 " + _pp->Hero->StreakDays + " " + LocalizationManager::T("days");
            _btnPlay->Text = LocalizationManager::T("menu_play");
            _btnLeaderboards->Text = LocalizationManager::T("menu_leaderboards");
            _btnAchievements->Text = LocalizationManager::T("menu_achievements");
            _btnSettings->Text = LocalizationManager::T("menu_settings");
            _btnMiniGames->Text = LocalizationManager::T("menu_minigames");
            _btnExit->Text = LocalizationManager::T("menu_exit");
            _btnDaily->Text = LocalizationManager::T("menu_daily");
            _btnAi->Text = LocalizationManager::T("menu_ai_tutor");
            _btnEditProfile->Text = LocalizationManager::T("menu_edit_profile");
            _profileLabel->Text = _pp->Hero->Name == nullptr ? String::Empty : _pp->Hero->Name;
            AvatarViewHelper::SetPictureBox(_avatarBox, _pp->Hero, 42);
            LayoutMenu();
        }

    protected:
        ~MainMenuForm()
        {
            // Отменяем регистрацию формы при закрытии
            LocalizationManager::UnregisterForm(this);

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

            LinearGradientBrush^ bg = gcnew LinearGradientBrush(ClientRectangle,
                Theme::Background, Theme::BackgroundAlt, LinearGradientMode::ForwardDiagonal);
            g->FillRectangle(bg, ClientRectangle);
            delete bg;

            DrawGlow(g, System::Drawing::Rectangle(-120, 48, 360, 360), Theme::AccentPrimary, 46);
            DrawGlow(g, System::Drawing::Rectangle(Width - 260, 70, 360, 360), Theme::AccentPurple, 34);
            DrawGlow(g, System::Drawing::Rectangle(Width / 2 - 180, Height - 210, 420, 260), Theme::AccentBlue, 24);

            bool compact = ClientSize.Height < 650;
            int heroTop = compact ? 58 : 88;
            int heroHeight = compact ? 90 : 122;
            int heroWidth = Math::Min(720, Math::Max(360, Width - 120));
            System::Drawing::Rectangle hero((Width - heroWidth) / 2, heroTop, heroWidth, heroHeight);
            GraphicsPath^ heroPath = RoundedRect(hero, 28);
            SolidBrush^ heroBrush = gcnew SolidBrush(Color::FromArgb(118, Theme::Panel.R, Theme::Panel.G, Theme::Panel.B));
            Pen^ heroPen = gcnew Pen(Color::FromArgb(130, Theme::AccentPrimary.R, Theme::AccentPrimary.G, Theme::AccentPrimary.B), 1.5f);
            g->FillPath(heroBrush, heroPath);
            g->DrawPath(heroPen, heroPath);
            delete heroPen;
            delete heroBrush;
            delete heroPath;

            float logoSize = compact ? 34.0f : 46.0f;
            System::Drawing::Font^ logoFont = gcnew System::Drawing::Font(L"Segoe UI", logoSize, FontStyle::Bold);
            SolidBrush^ logoBrush = gcnew SolidBrush(Theme::AccentPrimary);
            StringFormat^ sf = gcnew StringFormat();
            sf->Alignment = StringAlignment::Center;
            sf->LineAlignment = StringAlignment::Center;
            System::Drawing::Rectangle title(0, heroTop + 8, Width, compact ? 46 : 64);
            g->DrawString(Theme::AppName, logoFont, logoBrush, title, sf);
            delete logoFont;
            delete logoBrush;

            System::Drawing::Font^ subFont = gcnew System::Drawing::Font(L"Segoe UI", compact ? 10.0f : 12.0f);
            SolidBrush^ subBrush = gcnew SolidBrush(Theme::TextSecondary);
            System::Drawing::Rectangle sub(0, heroTop + (compact ? 56 : 76), Width, 26);
            g->DrawString(LocalizationManager::T("menu_subtitle"), subFont, subBrush, sub, sf);

            System::Drawing::Rectangle foot(0, Height - 30, Width, 22);
            g->DrawString("© " + Theme::Developer + " — Hi Script! v" + Theme::AppVersion,
                subFont, subBrush, foot, sf);
            delete subFont;
            delete subBrush;
        }

        virtual void OnResize(EventArgs^ e) override
        {
            Form::OnResize(e);
            LayoutMenu();
            Invalidate();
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
        HiScript::NeonButton^           _btnMiniGames;
        HiScript::NeonButton^           _btnExit;
        HiScript::NeonButton^           _btnDaily;
        HiScript::NeonButton^           _btnAi;
        HiScript::NeonButton^           _btnEditProfile;
        System::Windows::Forms::PictureBox^ _avatarBox;
        System::Windows::Forms::Label^  _profileLabel;

        static GraphicsPath^ RoundedRect(System::Drawing::Rectangle r, int radius)
        {
            GraphicsPath^ p = gcnew GraphicsPath();
            int d = radius * 2;
            if (d <= 0) { p->AddRectangle(r); return p; }
            p->AddArc(r.X, r.Y, d, d, 180, 90);
            p->AddArc(r.Right - d, r.Y, d, d, 270, 90);
            p->AddArc(r.Right - d, r.Bottom - d, d, d, 0, 90);
            p->AddArc(r.X, r.Bottom - d, d, d, 90, 90);
            p->CloseFigure();
            return p;
        }

        static void DrawGlow(Graphics^ g, System::Drawing::Rectangle r, Color c, int alpha)
        {
            GraphicsPath^ p = gcnew GraphicsPath();
            p->AddEllipse(r);
            PathGradientBrush^ brush = gcnew PathGradientBrush(p);
            brush->CenterColor = Color::FromArgb(alpha, c.R, c.G, c.B);
            brush->SurroundColors = gcnew array<Color> { Color::FromArgb(0, c.R, c.G, c.B) };
            g->FillPath(brush, p);
            delete brush;
            delete p;
        }

        void ApplyThemeToMenu()
        {
            BackColor = Theme::Background;
            ForeColor = Theme::TextPrimary;
            if (_btnPlay != nullptr) _btnPlay->GlowColor = Theme::AccentPrimary;
            if (_btnMiniGames != nullptr) _btnMiniGames->GlowColor = Theme::AccentBlue;
            if (_btnLeaderboards != nullptr) _btnLeaderboards->GlowColor = Theme::AccentGold;
            if (_btnAchievements != nullptr) _btnAchievements->GlowColor = Theme::AccentBlue;
            if (_btnSettings != nullptr) _btnSettings->GlowColor = Theme::AccentPurple;
            if (_btnExit != nullptr) _btnExit->GlowColor = Theme::AccentDanger;
            if (_btnDaily != nullptr) _btnDaily->GlowColor = Theme::AccentGold;
            if (_btnAi != nullptr) _btnAi->GlowColor = Theme::AccentBlue;
            if (_btnEditProfile != nullptr) _btnEditProfile->GlowColor = Theme::AccentPrimary;
            if (_profileLabel != nullptr) _profileLabel->ForeColor = Theme::TextPrimary;
        }

        void LayoutMenu()
        {
            if (_btnPlay == nullptr || _btnLeaderboards == nullptr || _btnAchievements == nullptr ||
                _btnSettings == nullptr || _btnMiniGames == nullptr || _btnExit == nullptr || _btnDaily == nullptr ||
                _btnAi == nullptr || _btnEditProfile == nullptr || _avatarBox == nullptr ||
                _profileLabel == nullptr || _xpBar == nullptr || _coins == nullptr || _lives == nullptr || _streak == nullptr ||
                ClientSize.Width <= 0) return;

            int menuW = Math::Min(380, Math::Max(300, ClientSize.Width - 80));
            int menuX = (ClientSize.Width - menuW) / 2;
            if (menuX < 20) menuX = 20;

            bool compact = ClientSize.Height < 650;
            int menuY = compact ? 160 : 226;
            int mainH = compact ? 50 : 54;
            int rowH = compact ? 48 : 52;
            int gap = compact ? 4 : 6;
            int rowGap = compact ? 4 : 8;
            int smallW = (menuW - 12) / 2;

            System::Drawing::Font^ buttonFont = gcnew System::Drawing::Font(L"Segoe UI", compact ? 9.0f : 10.0f, FontStyle::Bold);
            array<HiScript::NeonButton^>^ allButtons = gcnew array<HiScript::NeonButton^> {
                _btnPlay, _btnLeaderboards, _btnAchievements, _btnSettings, _btnMiniGames, _btnExit, _btnDaily, _btnAi, _btnEditProfile
            };
            for each (HiScript::NeonButton^ b in allButtons) {
                if (b != nullptr) b->Font = buttonFont;
            }

            _btnDaily->Size = System::Drawing::Size(smallW, rowH);
            _btnAi->Size = System::Drawing::Size(smallW, rowH);
            _btnDaily->Location = System::Drawing::Point(menuX, menuY);
            _btnAi->Location = System::Drawing::Point(menuX + smallW + 12, menuY);

            int y = menuY + rowH + rowGap;
            array<HiScript::NeonButton^>^ mainButtons = gcnew array<HiScript::NeonButton^> {
                _btnPlay, _btnMiniGames, _btnLeaderboards, _btnAchievements, _btnSettings, _btnExit
            };
            for each (HiScript::NeonButton^ b in mainButtons) {
                b->Size = System::Drawing::Size(menuW, mainH);
                b->Location = System::Drawing::Point(menuX, y);
                y += mainH + gap;
            }

            int editW = Math::Min(220, Math::Max(178, ClientSize.Width / 4));
            int editX = ClientSize.Width - editW - 24;
            if (editX < 24) editX = 24;
            _btnEditProfile->Size = System::Drawing::Size(editW, compact ? 44 : 48);
            _btnEditProfile->Location = System::Drawing::Point(editX, 18);
            _avatarBox->Size = System::Drawing::Size(compact ? 36 : 42, compact ? 36 : 42);
            _avatarBox->Location = System::Drawing::Point(editX, compact ? 62 : 72);
            _profileLabel->AutoSize = false;
            _profileLabel->AutoEllipsis = true;
            _profileLabel->Size = System::Drawing::Size(editW - _avatarBox->Width - 8, 28);
            _profileLabel->TextAlign = ContentAlignment::MiddleLeft;
            _profileLabel->Location = System::Drawing::Point(_avatarBox->Right + 8, compact ? 66 : 79);

            int xpW = Math::Min(380, Math::Max(260, editX - 60));
            _xpBar->Location = System::Drawing::Point(24, 18);
            _xpBar->Size = System::Drawing::Size(xpW, compact ? 52 : 56);

            int statsX = _xpBar->Right + 18;
            int maxStatsRight = editX - 12;
            if (statsX + 120 > maxStatsRight) statsX = 24;
            int statsY = (statsX == 24) ? (compact ? 74 : 82) : 24;
            System::Drawing::Font^ statsFont = gcnew System::Drawing::Font(L"Segoe UI", compact ? 10.0f : 12.0f, FontStyle::Bold);
            _coins->Font = statsFont;
            _lives->Font = statsFont;
            _streak->Font = statsFont;
            _coins->Location = System::Drawing::Point(statsX, statsY);
            _lives->Location = System::Drawing::Point(statsX, statsY + (compact ? 22 : 26));
            _streak->Location = System::Drawing::Point(statsX + 115, statsY + (compact ? 10 : 13));

            AutoScrollMinSize = System::Drawing::Size(0, Math::Max(ClientSize.Height, y + 44));
        }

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
            this->_btnMiniGames = (gcnew HiScript::NeonButton());
            this->_btnExit = (gcnew HiScript::NeonButton());
            this->_btnDaily = (gcnew HiScript::NeonButton());
            this->_btnAi    = (gcnew HiScript::NeonButton());
            this->_btnEditProfile = (gcnew HiScript::NeonButton());
            this->_avatarBox = (gcnew System::Windows::Forms::PictureBox());
            this->_profileLabel = (gcnew System::Windows::Forms::Label());
            this->SuspendLayout();
            //
            // _xpBar
            //
            this->_xpBar->Location = System::Drawing::Point(32, 24);
            this->_xpBar->Name = L"_xpBar";
            this->_xpBar->Size = System::Drawing::Size(400, 60);
            this->_xpBar->TabIndex = 0;
            //
            // _coins
            //
            this->_coins->AutoSize = true;
            this->_coins->Font = (gcnew System::Drawing::Font(L"Segoe UI", 14, System::Drawing::FontStyle::Bold));
            this->_coins->ForeColor = System::Drawing::Color::FromArgb(255, 215, 0);
            this->_coins->Location = System::Drawing::Point(460, 30);
            this->_coins->Name = L"_coins";
            this->_coins->Size = System::Drawing::Size(80, 25);
            this->_coins->TabIndex = 1;
            this->_coins->Text = L"🪙 0";
            //
            // _lives
            //
            this->_lives->AutoSize = true;
            this->_lives->Font = (gcnew System::Drawing::Font(L"Segoe UI", 14, System::Drawing::FontStyle::Bold));
            this->_lives->ForeColor = System::Drawing::Color::FromArgb(255, 45, 120);
            this->_lives->Location = System::Drawing::Point(460, 60);
            this->_lives->Name = L"_lives";
            this->_lives->Size = System::Drawing::Size(80, 25);
            this->_lives->TabIndex = 2;
            this->_lives->Text = L"❤ 5/5";
            //
            // _streak
            //
            this->_streak->AutoSize = true;
            this->_streak->Font = (gcnew System::Drawing::Font(L"Segoe UI", 14, System::Drawing::FontStyle::Bold));
            this->_streak->ForeColor = System::Drawing::Color::FromArgb(0, 255, 178);
            this->_streak->Location = System::Drawing::Point(600, 45);
            this->_streak->Name = L"_streak";
            this->_streak->Size = System::Drawing::Size(100, 25);
            this->_streak->TabIndex = 3;
            this->_streak->Text = L"🔥 0";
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
            // _btnMiniGames
            //
            this->_btnMiniGames->GlowColor = System::Drawing::Color::FromArgb(0, 188, 212);
            this->_btnMiniGames->Glyph = L"🎮";
            this->_btnMiniGames->Location = System::Drawing::Point(332, 600);
            this->_btnMiniGames->Name = L"_btnMiniGames";
            this->_btnMiniGames->Size = System::Drawing::Size(360, 64);
            this->_btnMiniGames->TabIndex = 8;
            this->_btnMiniGames->Text = L"Мини-игры";
            this->_btnMiniGames->Click += gcnew System::EventHandler(this, &MainMenuForm::OnMiniGames);
            //
            // _btnExit
            //
            this->_btnExit->GlowColor = System::Drawing::Color::FromArgb(255, 45, 120);
            this->_btnExit->Glyph = L"⏻";
            this->_btnExit->Location = System::Drawing::Point(332, 600);
            this->_btnExit->Name = L"_btnExit";
            this->_btnExit->Size = System::Drawing::Size(360, 64);
            this->_btnExit->TabIndex = 9;
            this->_btnExit->Text = L"Выход";
            this->_btnExit->Click += gcnew System::EventHandler(this, &MainMenuForm::OnExit);
            //
            // _btnDaily (Daily Challenge)
            //
            this->_btnDaily->GlowColor = System::Drawing::Color::FromArgb(255, 215, 0);
            this->_btnDaily->Glyph = L"⚡";
            this->_btnDaily->Location = System::Drawing::Point(332, 200);
            this->_btnDaily->Name = L"_btnDaily";
            this->_btnDaily->Size = System::Drawing::Size(176, 60);
            this->_btnDaily->TabIndex = 10;
            this->_btnDaily->Text = L"Daily Challenge";
            this->_btnDaily->Click += gcnew System::EventHandler(this, &MainMenuForm::OnDaily);
            //
            // _btnAi (AI Tutor)
            //
            this->_btnAi->GlowColor = System::Drawing::Color::FromArgb(86, 156, 214);
            this->_btnAi->Glyph = L"🤖";
            this->_btnAi->Location = System::Drawing::Point(516, 200);
            this->_btnAi->Name = L"_btnAi";
            this->_btnAi->Size = System::Drawing::Size(176, 60);
            this->_btnAi->TabIndex = 11;
            this->_btnAi->Text = L"AI Tutor";
            this->_btnAi->Click += gcnew System::EventHandler(this, &MainMenuForm::OnAi);
            //
            // _btnEditProfile
            //
            this->_btnEditProfile->GlowColor = System::Drawing::Color::FromArgb(0, 188, 212);
            this->_btnEditProfile->Glyph = L"✎";
            this->_btnEditProfile->Location = System::Drawing::Point(740, 32);
            this->_btnEditProfile->Name = L"_btnEditProfile";
            this->_btnEditProfile->Size = System::Drawing::Size(248, 56);
            this->_btnEditProfile->TabIndex = 12;
            this->_btnEditProfile->Text = L"Изменить профиль";
            this->_btnEditProfile->Click += gcnew System::EventHandler(this, &MainMenuForm::OnEditProfile);
            //
            // _avatarBox
            //
            this->_avatarBox->BackColor = System::Drawing::Color::Transparent;
            this->_avatarBox->Location = System::Drawing::Point(740, 96);
            this->_avatarBox->Name = L"_avatarBox";
            this->_avatarBox->Size = System::Drawing::Size(42, 42);
            this->_avatarBox->SizeMode = System::Windows::Forms::PictureBoxSizeMode::Zoom;
            this->_avatarBox->TabIndex = 13;
            this->_avatarBox->TabStop = false;
            //
            // _profileLabel
            //
            this->_profileLabel->AutoEllipsis = true;
            this->_profileLabel->AutoSize = false;
            this->_profileLabel->Font = (gcnew System::Drawing::Font(L"Segoe UI", 11, System::Drawing::FontStyle::Bold));
            this->_profileLabel->ForeColor = System::Drawing::Color::FromArgb(232, 244, 253);
            this->_profileLabel->Location = System::Drawing::Point(740, 96);
            this->_profileLabel->Name = L"_profileLabel";
            this->_profileLabel->Size = System::Drawing::Size(80, 20);
            this->_profileLabel->TabIndex = 14;
            this->_profileLabel->Text = L"👤";
            //
            // MainMenuForm
            //
            this->AutoScaleDimensions = System::Drawing::SizeF(7, 15);
            this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
            this->AutoScroll = true;
            this->BackColor = System::Drawing::Color::FromArgb(10, 14, 26);
            this->ClientSize = System::Drawing::Size(900, 620);
            this->Controls->Add(this->_btnExit);
            this->Controls->Add(this->_btnMiniGames);
            this->Controls->Add(this->_btnSettings);
            this->Controls->Add(this->_btnAchievements);
            this->Controls->Add(this->_btnLeaderboards);
            this->Controls->Add(this->_btnPlay);
            this->Controls->Add(this->_btnDaily);
            this->Controls->Add(this->_btnAi);
            this->Controls->Add(this->_btnEditProfile);
            this->Controls->Add(this->_avatarBox);
            this->Controls->Add(this->_profileLabel);
            this->Controls->Add(this->_streak);
            this->Controls->Add(this->_lives);
            this->Controls->Add(this->_coins);
            this->Controls->Add(this->_xpBar);
            this->ForeColor = System::Drawing::Color::FromArgb(232, 244, 253);
            this->MinimumSize = System::Drawing::Size(760, 560);
            this->Name = L"MainMenuForm";
            this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
            this->WindowState = System::Windows::Forms::FormWindowState::Maximized;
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
            ApplyThemeToMenu();
            Show();
            LocalizationManager::ApplyTo(this);
            UpdateTexts();
            Refresh();
        }
        System::Void OnMiniGames(System::Object^ /*s*/, System::EventArgs^ /*e*/)
        {
            MiniGamesForm^ f = gcnew MiniGamesForm(_pp);
            Hide();
            f->ShowDialog();
            _xpBar->PlayerInfo = _pp->Hero;
            _coins->Text = L"🪙 " + _pp->Hero->Coins;
            Show();
            Refresh();
        }
        System::Void OnExit(System::Object^ /*s*/, System::EventArgs^ /*e*/)
        {
            _pp->Save();
            Application::Exit();
        }
        System::Void OnDaily(System::Object^ /*s*/, System::EventArgs^ /*e*/)
        {
            DailyChallengeForm^ f = gcnew DailyChallengeForm(_pp);
            Hide();
            f->ShowDialog();
            _xpBar->PlayerInfo = _pp->Hero;
            _coins->Text = L"🪙 " + _pp->Hero->Coins;
            Show();
            Refresh();
        }
        System::Void OnAi(System::Object^ /*s*/, System::EventArgs^ /*e*/)
        {
            AiTutorForm^ f = gcnew AiTutorForm(_pp->Hero->FavoriteLanguage, "");
            Hide();
            f->ShowDialog();
            Show();
            Refresh();
        }
        System::Void OnEditProfile(System::Object^ /*s*/, System::EventArgs^ /*e*/)
        {
            EditProfileForm^ f = gcnew EditProfileForm(_pp);
            f->ShowDialog(this);
            // Перечитаем игрока, потому что имя/аватар могли поменяться (RenamePlayer
            // переписал имя файла, но Hero уже в памяти; обновим UI вручную).
            UpdateTexts();
            Refresh();
        }
    };
}
