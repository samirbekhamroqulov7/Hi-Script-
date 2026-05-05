#include "AchievementsForm.h"
#include "../Theme.h"
#include "../Localization/LocalizationManager.h"
#include "../Data/ContentLoader.h"
#include "../Controls/NeonButton.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Windows::Forms;

namespace HiScript {

    AchievementsForm::AchievementsForm(PlayerProgress^ pp) {
        _pp = pp;
        Text = Theme::AppName + " — " + LocalizationManager::T("achievements_title");
        Width = 1080; Height = 720;
        StartPosition = FormStartPosition::CenterScreen;
        BackColor = Theme::Background;
        ForeColor = Theme::TextPrimary;
        _all = ContentLoader::LoadAchievements();
        Build();
        LocalizationManager::ApplyTo(this);
    }

    void AchievementsForm::Build() {
        Label^ title = gcnew Label();
        title->Text = LocalizationManager::T("achievements_title");
        title->Font = gcnew System::Drawing::Font("Segoe UI", 22, FontStyle::Bold);
        title->ForeColor = Theme::AccentGold;
        title->AutoSize = true;
        title->Location = Point(32, 24);
        Controls->Add(title);

        Label^ stats = gcnew Label();
        int unlocked = _pp->UnlockedAchievements->Count;
        int total = _all->Count;
        stats->Text = LocalizationManager::T("achievements_stats", unlocked, total);
        stats->Font = gcnew System::Drawing::Font("Segoe UI", 12);
        stats->ForeColor = Theme::TextSecondary;
        stats->AutoSize = true;
        stats->Location = Point(32, 70);
        Controls->Add(stats);

        _grid = gcnew FlowLayoutPanel();
        _grid->Location = Point(32, 110);
        _grid->Width = ClientSize.Width - 64;
        _grid->Height = ClientSize.Height - 200;
        _grid->Anchor = (AnchorStyles)(AnchorStyles::Top | AnchorStyles::Left | AnchorStyles::Right | AnchorStyles::Bottom);
        _grid->AutoScroll = true;
        _grid->BackColor = Theme::Background;
        Controls->Add(_grid);

        for each (Achievement^ a in _all) {
            bool isUnlocked = _pp->UnlockedAchievements->Contains(a->Id);
            if (a->Secret && !isUnlocked) continue; // скрытые показываются только после открытия
            _grid->Controls->Add(MakeCard(a, isUnlocked));
        }

        NeonButton^ back = gcnew NeonButton();
        back->Text = LocalizationManager::T("button_back");
        back->Glyph = L"←";
        back->GlowColor = Theme::AccentDanger;
        back->Width = 200; back->Height = 48;
        back->Location = Point(32, ClientSize.Height - 72);
        back->Anchor = (AnchorStyles)(AnchorStyles::Bottom | AnchorStyles::Left);
        back->Click += gcnew EventHandler(this, &AchievementsForm::OnBack);
        Controls->Add(back);
    }

    Control^ AchievementsForm::MakeCard(Achievement^ a, bool unlocked) {
        Panel^ card = gcnew Panel();
        card->Width = 240; card->Height = 130;
        card->BackColor = unlocked ? Theme::Panel : Theme::BackgroundAlt;
        card->Margin = Padding(8);

        Label^ icon = gcnew Label();
        icon->Text = String::IsNullOrEmpty(a->Icon) ? L"⭐" : a->Icon;
        icon->Font = gcnew System::Drawing::Font("Segoe UI Emoji", 28, FontStyle::Bold);
        icon->ForeColor = unlocked ? Theme::AccentGold : Theme::TextMuted;
        icon->Width = 60; icon->Height = 60;
        icon->TextAlign = ContentAlignment::MiddleCenter;
        icon->Location = Point(8, 12);
        card->Controls->Add(icon);

        Label^ tname = gcnew Label();
        tname->Text = LocalizationManager::T(a->TitleKey);
        tname->Font = gcnew System::Drawing::Font("Segoe UI", 11, FontStyle::Bold);
        tname->ForeColor = unlocked ? Theme::AccentPrimary : Theme::TextSecondary;
        tname->AutoSize = false;
        tname->Width = 160; tname->Height = 22;
        tname->Location = Point(72, 14);
        card->Controls->Add(tname);

        Label^ desc = gcnew Label();
        desc->Text = LocalizationManager::T(a->DescKey);
        desc->Font = gcnew System::Drawing::Font("Segoe UI", 9);
        desc->ForeColor = Theme::TextPrimary;
        desc->AutoSize = false;
        desc->Width = 160; desc->Height = 50;
        desc->Location = Point(72, 36);
        card->Controls->Add(desc);

        Label^ reward = gcnew Label();
        reward->Text = String::Format("+{0} XP   +{1} 🪙", a->XpReward, a->CoinReward);
        reward->Font = gcnew System::Drawing::Font("Cascadia Code", 9);
        reward->ForeColor = Theme::AccentGold;
        reward->AutoSize = false;
        reward->Width = card->Width - 16;
        reward->Height = 18;
        reward->Location = Point(8, 100);
        reward->TextAlign = ContentAlignment::MiddleCenter;
        card->Controls->Add(reward);

        return card;
    }

    void AchievementsForm::OnBack(Object^ /*s*/, EventArgs^ /*e*/) { Close(); }
}
