#include "MainMenuForm.h"
#include "LanguageSelectForm.h"
#include "LeaderboardForm.h"
#include "AchievementsForm.h"
#include "SettingsForm.h"
#include "../Theme.h"
#include "../Localization/LocalizationManager.h"

using namespace System;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace System::Drawing::Text;
using namespace System::Windows::Forms;

namespace HiScript {

    MainMenuForm::MainMenuForm(PlayerProgress^ pp) {
        _pp = pp;
        Text = Theme::AppName + " — " + LocalizationManager::T("menu_title");
        Width = 1024;
        Height = 720;
        StartPosition = FormStartPosition::CenterScreen;
        BackColor = Theme::Background;
        ForeColor = Theme::TextPrimary;
        MinimumSize = System::Drawing::Size(900, 640);
        DoubleBuffered = true;
        SetStyle(ControlStyles::AllPaintingInWmPaint |
                 ControlStyles::UserPaint |
                 ControlStyles::OptimizedDoubleBuffer, true);
        Build();
        LocalizationManager::ApplyTo(this);
    }

    void MainMenuForm::Build() {
        // Шапка с XP/монетами/жизнями/streak
        _xpBar = gcnew XPBar();
        _xpBar->PlayerInfo = _pp->Player;
        _xpBar->Location = Point(32, 24);
        _xpBar->Width = 320;
        Controls->Add(_xpBar);

        _coins = gcnew Label();
        _coins->Font = gcnew System::Drawing::Font("Segoe UI", 13, FontStyle::Bold);
        _coins->ForeColor = Theme::AccentGold;
        _coins->Location = Point(380, 36);
        _coins->AutoSize = true;
        _coins->Text = L"🪙 " + _pp->Player->Coins;
        Controls->Add(_coins);

        _lives = gcnew Label();
        _lives->Font = gcnew System::Drawing::Font("Segoe UI", 13, FontStyle::Bold);
        _lives->ForeColor = Theme::AccentDanger;
        _lives->Location = Point(500, 36);
        _lives->AutoSize = true;
        _lives->Text = L"❤ " + _pp->Player->Lives + "/" + _pp->Player->MaxLives;
        Controls->Add(_lives);

        _streak = gcnew Label();
        _streak->Font = gcnew System::Drawing::Font("Segoe UI", 13, FontStyle::Bold);
        _streak->ForeColor = Theme::AccentPrimary;
        _streak->Location = Point(620, 36);
        _streak->AutoSize = true;
        _streak->Text = L"🔥 " + _pp->Player->StreakDays + " " + LocalizationManager::T("days");
        Controls->Add(_streak);

        // Кнопки
        int btnY = 280;
        int gap = 80;

        NeonButton^ btnPlay = gcnew NeonButton();
        btnPlay->Text = LocalizationManager::T("menu_play");
        btnPlay->Glyph = L"▶";
        btnPlay->GlowColor = Theme::AccentPrimary;
        btnPlay->Width = 360; btnPlay->Height = 64;
        btnPlay->Location = Point((Width - btnPlay->Width) / 2, btnY);
        btnPlay->Click += gcnew EventHandler(this, &MainMenuForm::OnPlay);
        Controls->Add(btnPlay);

        NeonButton^ btnLb = gcnew NeonButton();
        btnLb->Text = LocalizationManager::T("menu_leaderboards");
        btnLb->Glyph = L"🏆";
        btnLb->GlowColor = Theme::AccentGold;
        btnLb->Width = 360; btnLb->Height = 64;
        btnLb->Location = Point((Width - btnLb->Width) / 2, btnY + gap);
        btnLb->Click += gcnew EventHandler(this, &MainMenuForm::OnLeaderboards);
        Controls->Add(btnLb);

        NeonButton^ btnAch = gcnew NeonButton();
        btnAch->Text = LocalizationManager::T("menu_achievements");
        btnAch->Glyph = L"⭐";
        btnAch->GlowColor = Theme::AccentBlue;
        btnAch->Width = 360; btnAch->Height = 64;
        btnAch->Location = Point((Width - btnAch->Width) / 2, btnY + gap * 2);
        btnAch->Click += gcnew EventHandler(this, &MainMenuForm::OnAchievements);
        Controls->Add(btnAch);

        NeonButton^ btnSet = gcnew NeonButton();
        btnSet->Text = LocalizationManager::T("menu_settings");
        btnSet->Glyph = L"⚙";
        btnSet->GlowColor = Theme::AccentPurple;
        btnSet->Width = 360; btnSet->Height = 64;
        btnSet->Location = Point((Width - btnSet->Width) / 2, btnY + gap * 3);
        btnSet->Click += gcnew EventHandler(this, &MainMenuForm::OnSettings);
        Controls->Add(btnSet);

        NeonButton^ btnExit = gcnew NeonButton();
        btnExit->Text = LocalizationManager::T("menu_exit");
        btnExit->Glyph = L"⏻";
        btnExit->GlowColor = Theme::AccentDanger;
        btnExit->Width = 360; btnExit->Height = 64;
        btnExit->Location = Point((Width - btnExit->Width) / 2, btnY + gap * 4);
        btnExit->Click += gcnew EventHandler(this, &MainMenuForm::OnExit);
        Controls->Add(btnExit);
    }

    void MainMenuForm::OnPaint(PaintEventArgs^ e) {
        Form::OnPaint(e);
        Graphics^ g = e->Graphics;
        g->SmoothingMode = SmoothingMode::AntiAlias;
        g->TextRenderingHint = TextRenderingHint::ClearTypeGridFit;

        // Большой логотип
        System::Drawing::Font^ logoFont = gcnew System::Drawing::Font("Segoe UI", 48, FontStyle::Bold);
        SolidBrush^ logoBrush = gcnew SolidBrush(Theme::AccentPrimary);
        StringFormat^ sf = gcnew StringFormat();
        sf->Alignment = StringAlignment::Center;
        sf->LineAlignment = StringAlignment::Center;
        Rectangle title(0, 100, Width, 80);
        g->DrawString(Theme::AppName, logoFont, logoBrush, title, sf);
        delete logoFont; delete logoBrush;

        System::Drawing::Font^ subFont = gcnew System::Drawing::Font("Segoe UI", 12);
        SolidBrush^ subBrush = gcnew SolidBrush(Theme::TextSecondary);
        Rectangle sub(0, 188, Width, 22);
        g->DrawString(LocalizationManager::T("menu_subtitle"), subFont, subBrush, sub, sf);

        // Подвал
        Rectangle foot(0, Height - 36, Width, 24);
        g->DrawString("© " + Theme::Developer + " — Hi Script! v" + Theme::AppVersion,
            subFont, subBrush, foot, sf);
        delete subFont; delete subBrush;
    }

    void MainMenuForm::OnPlay(Object^ /*s*/, EventArgs^ /*e*/) {
        LanguageSelectForm^ f = gcnew LanguageSelectForm(_pp);
        Hide();
        f->ShowDialog();
        _xpBar->PlayerInfo = _pp->Player;
        Show();
        Refresh();
    }
    void MainMenuForm::OnLeaderboards(Object^ /*s*/, EventArgs^ /*e*/) {
        LeaderboardForm^ f = gcnew LeaderboardForm(_pp);
        Hide(); f->ShowDialog(); Show();
    }
    void MainMenuForm::OnAchievements(Object^ /*s*/, EventArgs^ /*e*/) {
        AchievementsForm^ f = gcnew AchievementsForm(_pp);
        Hide(); f->ShowDialog(); Show();
    }
    void MainMenuForm::OnSettings(Object^ /*s*/, EventArgs^ /*e*/) {
        SettingsForm^ f = gcnew SettingsForm(_pp);
        Hide(); f->ShowDialog(); Show();
        LocalizationManager::ApplyTo(this);
        Refresh();
    }
    void MainMenuForm::OnExit(Object^ /*s*/, EventArgs^ /*e*/) {
        _pp->Save();
        Application::Exit();
    }
}
