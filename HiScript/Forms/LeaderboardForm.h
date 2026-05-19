#pragma once
// =============================================================
// Hi Script! — экран рейтингов (15 категорий, ТОП-100).
// Совместима с WinForms-дизайнером Visual Studio 2022.
// Разработчики: Hamroqulov Samirbek, Avezjanov Bobur, Sultonov Husan
// =============================================================

#include "../Data/PlayerProgress.h"
#include "../Data/LeaderboardManager.h"
#include "../Models/LeaderboardEntry.h"
#include "../Controls/NeonButton.h"
#include "../Controls/AvatarViewHelper.h"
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
    /// Сводка для LeaderboardForm
    /// </summary>
    public ref class LeaderboardForm : public System::Windows::Forms::Form
    {
    public:
        // Конструктор для WinForms-дизайнера Visual Studio (в runtime не используется).
        LeaderboardForm(void)
        {
            InitializeComponent();
            AppIcon::ApplyToForm(this);
        }

        LeaderboardForm(PlayerProgress^ pp)
        {
            _pp = pp;
            InitializeComponent();
            BackColor = Theme::Background;
            ForeColor = Theme::TextPrimary;
            Text = Theme::AppName + " — " + LocalizationManager::T("leaderboard_title");

            _title->Text = LocalizationManager::T("leaderboard_title");
            for each (LeaderboardType t in LeaderboardManager::AllCategories()) {
                _typeCombo->Items->Add(LocalizationManager::T(LeaderboardManager::TitleKey(t)));
            }
            _typeCombo->SelectedIndex = 0;
            _list->SmallImageList = _avatars;
            _list->Columns->Add(LocalizationManager::T("col_player"), 360);
            _list->Columns->Add("#", 80);
            _list->Columns->Add(LocalizationManager::T("col_level"), 80);
            _list->Columns->Add(LocalizationManager::T("col_value"), 120);
            _list->Columns->Add(LocalizationManager::T("col_badge"), 100);
            _btnBack->Text = LocalizationManager::T("button_back");
            Reload();
            LocalizationManager::ApplyTo(this);
        }

    protected:
        ~LeaderboardForm()
        {
            if (components)
            {
                delete components;
            }
        }

    private:
        PlayerProgress^ _pp;

        System::ComponentModel::IContainer^   components;
        System::Windows::Forms::Label^        _title;
        System::Windows::Forms::ComboBox^     _typeCombo;
        System::Windows::Forms::ListView^     _list;
        System::Windows::Forms::ImageList^    _avatars;
        HiScript::NeonButton^                 _btnBack;

#pragma region Windows Form Designer generated code
        void InitializeComponent(void)
        {
            this->components = (gcnew System::ComponentModel::Container());
            this->_title = (gcnew System::Windows::Forms::Label());
            this->_typeCombo = (gcnew System::Windows::Forms::ComboBox());
            this->_list = (gcnew System::Windows::Forms::ListView());
            this->_avatars = (gcnew System::Windows::Forms::ImageList(this->components));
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
            this->_title->Text = L"Рейтинги";
            //
            // _typeCombo
            //
            this->_typeCombo->BackColor = System::Drawing::Color::FromArgb(15, 22, 38);
            this->_typeCombo->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
            this->_typeCombo->Font = (gcnew System::Drawing::Font(L"Segoe UI", 11));
            this->_typeCombo->ForeColor = System::Drawing::Color::FromArgb(232, 244, 253);
            this->_typeCombo->FormattingEnabled = true;
            this->_typeCombo->Location = System::Drawing::Point(32, 80);
            this->_typeCombo->Name = L"_typeCombo";
            this->_typeCombo->Size = System::Drawing::Size(360, 26);
            this->_typeCombo->TabIndex = 1;
            this->_typeCombo->SelectedIndexChanged += gcnew System::EventHandler(this, &LeaderboardForm::OnSelect);
            //
            // _avatars
            //
            this->_avatars->ColorDepth = System::Windows::Forms::ColorDepth::Depth32Bit;
            this->_avatars->ImageSize = System::Drawing::Size(40, 40);
            //
            // _list
            //
            this->_list->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top
                | System::Windows::Forms::AnchorStyles::Bottom)
                | System::Windows::Forms::AnchorStyles::Left)
                | System::Windows::Forms::AnchorStyles::Right);
            this->_list->BackColor = System::Drawing::Color::FromArgb(20, 28, 50);
            this->_list->Font = (gcnew System::Drawing::Font(L"Segoe UI", 11));
            this->_list->ForeColor = System::Drawing::Color::FromArgb(232, 244, 253);
            this->_list->FullRowSelect = true;
            this->_list->HideSelection = false;
            this->_list->Location = System::Drawing::Point(32, 130);
            this->_list->Name = L"_list";
            this->_list->Size = System::Drawing::Size(896, 480);
            this->_list->TabIndex = 2;
            this->_list->UseCompatibleStateImageBehavior = false;
            this->_list->View = System::Windows::Forms::View::Details;
            //
            // _btnBack
            //
            this->_btnBack->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom
                | System::Windows::Forms::AnchorStyles::Left));
            this->_btnBack->GlowColor = System::Drawing::Color::FromArgb(255, 45, 120);
            this->_btnBack->Glyph = L"←";
            this->_btnBack->Location = System::Drawing::Point(32, 632);
            this->_btnBack->Name = L"_btnBack";
            this->_btnBack->Size = System::Drawing::Size(200, 48);
            this->_btnBack->TabIndex = 3;
            this->_btnBack->Text = L"Назад";
            this->_btnBack->Click += gcnew System::EventHandler(this, &LeaderboardForm::OnBack);
            //
            // LeaderboardForm
            //
            this->AutoScaleDimensions = System::Drawing::SizeF(7, 15);
            this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
            this->BackColor = System::Drawing::Color::FromArgb(10, 14, 26);
            this->ClientSize = System::Drawing::Size(960, 720);
            this->Controls->Add(this->_btnBack);
            this->Controls->Add(this->_list);
            this->Controls->Add(this->_typeCombo);
            this->Controls->Add(this->_title);
            this->ForeColor = System::Drawing::Color::FromArgb(232, 244, 253);
            this->Name = L"LeaderboardForm";
            this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
            this->WindowState = System::Windows::Forms::FormWindowState::Maximized;
            this->Text = L"Hi Script!";
            this->ResumeLayout(false);
            this->PerformLayout();
        }
#pragma endregion

        void Reload()
        {
            _list->Items->Clear();
            if (_avatars != nullptr) _avatars->Images->Clear();
            List<LeaderboardType>^ cats = LeaderboardManager::AllCategories();
            if (_typeCombo->SelectedIndex < 0 || _typeCombo->SelectedIndex >= cats->Count) return;
            LeaderboardType t = cats[_typeCombo->SelectedIndex];
            for each (LeaderboardEntry^ e in LeaderboardManager::Top(t, 100)) {
                int imageIndex = -1;
                if (_avatars != nullptr) {
                    _avatars->Images->Add(AvatarViewHelper::CreateAvatar(e, 40));
                    imageIndex = _avatars->Images->Count - 1;
                }
                String^ nick = e->PlayerName == nullptr ? "?" : e->PlayerName;
                ListViewItem^ item = gcnew ListViewItem(nick, imageIndex);
                item->SubItems->Add(e->Rank.ToString());
                item->SubItems->Add(e->Level.ToString());
                item->SubItems->Add(e->Value.ToString());
                item->SubItems->Add(e->Badge);
                if (e->Badge == "gold")    item->ForeColor = Theme::AccentGold;
                else if (e->Badge == "silver") item->ForeColor = Color::Silver;
                else if (e->Badge == "bronze") item->ForeColor = Color::Goldenrod;
                _list->Items->Add(item);
            }
        }

        System::Void OnSelect(System::Object^ /*s*/, System::EventArgs^ /*e*/) { Reload(); }
        System::Void OnBack(System::Object^ /*s*/, System::EventArgs^ /*e*/) { Close(); }
    };
}
