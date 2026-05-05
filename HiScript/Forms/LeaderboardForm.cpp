#include "LeaderboardForm.h"
#include "../Theme.h"
#include "../Localization/LocalizationManager.h"
#include "../Data/LeaderboardManager.h"
#include "../Controls/NeonButton.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Windows::Forms;

namespace HiScript {

    LeaderboardForm::LeaderboardForm(PlayerProgress^ pp) {
        _pp = pp;
        Text = Theme::AppName + " — " + LocalizationManager::T("leaderboard_title");
        Width = 960; Height = 720;
        StartPosition = FormStartPosition::CenterScreen;
        BackColor = Theme::Background;
        ForeColor = Theme::TextPrimary;
        Build();
        Reload();
        LocalizationManager::ApplyTo(this);
    }

    void LeaderboardForm::Build() {
        Label^ title = gcnew Label();
        title->Text = LocalizationManager::T("leaderboard_title");
        title->Font = gcnew System::Drawing::Font("Segoe UI", 22, FontStyle::Bold);
        title->ForeColor = Theme::AccentGold;
        title->AutoSize = true;
        title->Location = Point(32, 24);
        Controls->Add(title);

        _typeCombo = gcnew ComboBox();
        _typeCombo->Location = Point(32, 80);
        _typeCombo->Width = 360;
        _typeCombo->Font = gcnew System::Drawing::Font("Segoe UI", 11);
        _typeCombo->DropDownStyle = ComboBoxStyle::DropDownList;
        _typeCombo->BackColor = Theme::BackgroundAlt;
        _typeCombo->ForeColor = Theme::TextPrimary;
        for each (LeaderboardType t in LeaderboardManager::AllCategories()) {
            _typeCombo->Items->Add(LocalizationManager::T(LeaderboardManager::TitleKey(t)));
        }
        _typeCombo->SelectedIndex = 0;
        _typeCombo->SelectedIndexChanged += gcnew EventHandler(this, &LeaderboardForm::OnSelect);
        Controls->Add(_typeCombo);

        _list = gcnew ListView();
        _list->View = ::View::Details;
        _list->FullRowSelect = true;
        _list->GridLines = false;
        _list->BackColor = Theme::Panel;
        _list->ForeColor = Theme::TextPrimary;
        _list->Font = gcnew System::Drawing::Font("Segoe UI", 11);
        _list->Location = Point(32, 130);
        _list->Size = System::Drawing::Size(ClientSize.Width - 64, ClientSize.Height - 220);
        _list->Anchor = (AnchorStyles)(AnchorStyles::Top | AnchorStyles::Left | AnchorStyles::Right | AnchorStyles::Bottom);
        _list->Columns->Add("#", 60);
        _list->Columns->Add(LocalizationManager::T("col_player"), 280);
        _list->Columns->Add(LocalizationManager::T("col_level"), 80);
        _list->Columns->Add(LocalizationManager::T("col_value"), 120);
        _list->Columns->Add(LocalizationManager::T("col_badge"), 100);
        Controls->Add(_list);

        NeonButton^ back = gcnew NeonButton();
        back->Text = LocalizationManager::T("button_back");
        back->Glyph = L"←";
        back->GlowColor = Theme::AccentDanger;
        back->Width = 200; back->Height = 48;
        back->Location = Point(32, ClientSize.Height - 72);
        back->Anchor = (AnchorStyles)(AnchorStyles::Bottom | AnchorStyles::Left);
        back->Click += gcnew EventHandler(this, &LeaderboardForm::OnBack);
        Controls->Add(back);
    }

    void LeaderboardForm::Reload() {
        _list->Items->Clear();
        List<LeaderboardType>^ cats = LeaderboardManager::AllCategories();
        if (_typeCombo->SelectedIndex < 0 || _typeCombo->SelectedIndex >= cats->Count) return;
        LeaderboardType t = cats[_typeCombo->SelectedIndex];
        for each (LeaderboardEntry^ e in LeaderboardManager::Top(t, 100)) {
            ListViewItem^ item = gcnew ListViewItem(e->Rank.ToString());
            item->SubItems->Add(e->PlayerName == nullptr ? "?" : e->PlayerName);
            item->SubItems->Add(e->Level.ToString());
            item->SubItems->Add(e->Value.ToString());
            item->SubItems->Add(e->Badge);
            if (e->Badge == "gold")    item->ForeColor = Theme::AccentGold;
            else if (e->Badge == "silver") item->ForeColor = Color::Silver;
            else if (e->Badge == "bronze") item->ForeColor = Color::Goldenrod;
            _list->Items->Add(item);
        }
    }

    void LeaderboardForm::OnSelect(Object^ /*s*/, EventArgs^ /*e*/) { Reload(); }
    void LeaderboardForm::OnBack(Object^ /*s*/, EventArgs^ /*e*/) { Close(); }
}
