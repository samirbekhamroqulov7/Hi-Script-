#pragma once
// =============================================================
// Hi Script! — выбор/создание профиля игрока.
// Совместима с WinForms-дизайнером Visual Studio 2022.
// Разработчики: Hamroqulov Samirbek, Avezjanov Bobur, Sultonov Husan
// =============================================================

#include "../Controls/AvatarSelector.h"
#include "../Controls/NeonButton.h"
#include "../Data/PlayerProgress.h"
#include "../Data/DatabaseManager.h"
#include "../Theme.h"
#include "../AppIcon.h"
#include "../Localization/LocalizationManager.h"
#include "MainMenuForm.h"

namespace HiScript {

    using namespace System;
    using namespace System::ComponentModel;
    using namespace System::Collections;
    using namespace System::Collections::Generic;
    using namespace System::Drawing;
    using namespace System::IO;
    using namespace System::Windows::Forms;

    /// <summary>
    /// Сводка для ProfileForm
    /// </summary>
    public ref class ProfileForm : public System::Windows::Forms::Form
    {
    public:
        ProfileForm(void)
        {
            InitializeComponent();
            BackColor = Theme::Background;
            ForeColor = Theme::TextPrimary;
            AppIcon::ApplyToForm(this);
            Text = Theme::AppName + " — " + LocalizationManager::T("profile_title");
            _title->Text = LocalizationManager::T("profile_title");
            _hint->Text = LocalizationManager::T("profile_hint");
            _lblName->Text = LocalizationManager::T("profile_name");
            _lblLocale->Text = LocalizationManager::T("profile_language");
            _lblAvatar->Text = LocalizationManager::T("profile_avatar");
            _lblExisting->Text = LocalizationManager::T("profile_existing");
            _btnPlay->Text = LocalizationManager::T("profile_play");
            _btnNew->Text = LocalizationManager::T("profile_new");
            _btnDelete->Text = LocalizationManager::T("profile_delete");
            _footer->Text = "© " + Theme::Developer + " — Hi Script! v" + Theme::AppVersion;

            for each (LocaleInfo^ info in LocalizationManager::ListLocales()) {
                _localeCombo->Items->Add(info->NativeName + " (" + info->Code + ")");
                if (info->Code == LocalizationManager::CurrentCode)
                    _localeCombo->SelectedIndex = _localeCombo->Items->Count - 1;
            }
            if (_localeCombo->SelectedIndex < 0 && _localeCombo->Items->Count > 0)
                _localeCombo->SelectedIndex = 0;

            RefreshExisting();
            LocalizationManager::ApplyTo(this);
        }

        property PlayerProgress^ Progress { PlayerProgress^ get() { return _pp; } }

    protected:
        ~ProfileForm()
        {
            if (components)
            {
                delete components;
            }
        }

    private:
        PlayerProgress^ _pp;

        System::ComponentModel::IContainer^ components;

        System::Windows::Forms::Label^      _title;
        System::Windows::Forms::Label^      _hint;
        System::Windows::Forms::Label^      _lblName;
        System::Windows::Forms::TextBox^    _nameInput;
        System::Windows::Forms::Label^      _lblLocale;
        System::Windows::Forms::ComboBox^   _localeCombo;
        System::Windows::Forms::Label^      _lblAvatar;
        HiScript::AvatarSelector^           _avatar;
        System::Windows::Forms::Label^      _lblExisting;
        System::Windows::Forms::ListBox^    _existing;
        HiScript::NeonButton^               _btnPlay;
        HiScript::NeonButton^               _btnNew;
        HiScript::NeonButton^               _btnDelete;
        System::Windows::Forms::Label^      _footer;

#pragma region Windows Form Designer generated code
        void InitializeComponent(void)
        {
            this->components = (gcnew System::ComponentModel::Container());
            this->_title = (gcnew System::Windows::Forms::Label());
            this->_hint = (gcnew System::Windows::Forms::Label());
            this->_lblName = (gcnew System::Windows::Forms::Label());
            this->_nameInput = (gcnew System::Windows::Forms::TextBox());
            this->_lblLocale = (gcnew System::Windows::Forms::Label());
            this->_localeCombo = (gcnew System::Windows::Forms::ComboBox());
            this->_lblAvatar = (gcnew System::Windows::Forms::Label());
            this->_avatar = (gcnew HiScript::AvatarSelector());
            this->_lblExisting = (gcnew System::Windows::Forms::Label());
            this->_existing = (gcnew System::Windows::Forms::ListBox());
            this->_btnPlay = (gcnew HiScript::NeonButton());
            this->_btnNew = (gcnew HiScript::NeonButton());
            this->_btnDelete = (gcnew HiScript::NeonButton());
            this->_footer = (gcnew System::Windows::Forms::Label());
            this->SuspendLayout();
            //
            // _title
            //
            this->_title->AutoSize = true;
            this->_title->Font = (gcnew System::Drawing::Font(L"Segoe UI", 22, System::Drawing::FontStyle::Bold));
            this->_title->ForeColor = System::Drawing::Color::FromArgb(0, 255, 178);
            this->_title->Location = System::Drawing::Point(32, 24);
            this->_title->Name = L"_title";
            this->_title->Size = System::Drawing::Size(180, 40);
            this->_title->TabIndex = 0;
            this->_title->Text = L"Профиль";
            //
            // _hint
            //
            this->_hint->AutoSize = true;
            this->_hint->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10));
            this->_hint->ForeColor = System::Drawing::Color::FromArgb(90, 122, 154);
            this->_hint->Location = System::Drawing::Point(32, 70);
            this->_hint->Name = L"_hint";
            this->_hint->Size = System::Drawing::Size(180, 17);
            this->_hint->TabIndex = 1;
            this->_hint->Text = L"Введите имя или выберите профиль";
            //
            // _lblName
            //
            this->_lblName->AutoSize = true;
            this->_lblName->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Bold));
            this->_lblName->ForeColor = System::Drawing::Color::FromArgb(232, 244, 253);
            this->_lblName->Location = System::Drawing::Point(32, 110);
            this->_lblName->Name = L"_lblName";
            this->_lblName->Size = System::Drawing::Size(80, 17);
            this->_lblName->TabIndex = 2;
            this->_lblName->Text = L"Имя";
            //
            // _nameInput
            //
            this->_nameInput->BackColor = System::Drawing::Color::FromArgb(15, 22, 38);
            this->_nameInput->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
            this->_nameInput->Font = (gcnew System::Drawing::Font(L"Segoe UI", 12));
            this->_nameInput->ForeColor = System::Drawing::Color::FromArgb(232, 244, 253);
            this->_nameInput->Location = System::Drawing::Point(32, 132);
            this->_nameInput->Name = L"_nameInput";
            this->_nameInput->Size = System::Drawing::Size(360, 27);
            this->_nameInput->TabIndex = 3;
            //
            // _lblLocale
            //
            this->_lblLocale->AutoSize = true;
            this->_lblLocale->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Bold));
            this->_lblLocale->ForeColor = System::Drawing::Color::FromArgb(232, 244, 253);
            this->_lblLocale->Location = System::Drawing::Point(420, 110);
            this->_lblLocale->Name = L"_lblLocale";
            this->_lblLocale->Size = System::Drawing::Size(80, 17);
            this->_lblLocale->TabIndex = 4;
            this->_lblLocale->Text = L"Язык";
            //
            // _localeCombo
            //
            this->_localeCombo->BackColor = System::Drawing::Color::FromArgb(15, 22, 38);
            this->_localeCombo->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
            this->_localeCombo->Font = (gcnew System::Drawing::Font(L"Segoe UI", 11));
            this->_localeCombo->ForeColor = System::Drawing::Color::FromArgb(232, 244, 253);
            this->_localeCombo->FormattingEnabled = true;
            this->_localeCombo->Location = System::Drawing::Point(420, 132);
            this->_localeCombo->Name = L"_localeCombo";
            this->_localeCombo->Size = System::Drawing::Size(280, 26);
            this->_localeCombo->TabIndex = 5;
            this->_localeCombo->SelectedIndexChanged += gcnew System::EventHandler(this, &ProfileForm::OnLocaleChange);
            //
            // _lblAvatar
            //
            this->_lblAvatar->AutoSize = true;
            this->_lblAvatar->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Bold));
            this->_lblAvatar->ForeColor = System::Drawing::Color::FromArgb(232, 244, 253);
            this->_lblAvatar->Location = System::Drawing::Point(32, 175);
            this->_lblAvatar->Name = L"_lblAvatar";
            this->_lblAvatar->Size = System::Drawing::Size(80, 17);
            this->_lblAvatar->TabIndex = 6;
            this->_lblAvatar->Text = L"Аватар";
            //
            // _avatar
            //
            this->_avatar->Location = System::Drawing::Point(32, 198);
            this->_avatar->Name = L"_avatar";
            this->_avatar->Size = System::Drawing::Size(668, 90);
            this->_avatar->TabIndex = 7;
            //
            // _lblExisting
            //
            this->_lblExisting->AutoSize = true;
            this->_lblExisting->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Bold));
            this->_lblExisting->ForeColor = System::Drawing::Color::FromArgb(232, 244, 253);
            this->_lblExisting->Location = System::Drawing::Point(32, 305);
            this->_lblExisting->Name = L"_lblExisting";
            this->_lblExisting->Size = System::Drawing::Size(120, 17);
            this->_lblExisting->TabIndex = 8;
            this->_lblExisting->Text = L"Существующие";
            //
            // _existing
            //
            this->_existing->BackColor = System::Drawing::Color::FromArgb(15, 22, 38);
            this->_existing->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
            this->_existing->Font = (gcnew System::Drawing::Font(L"Segoe UI", 11));
            this->_existing->ForeColor = System::Drawing::Color::FromArgb(232, 244, 253);
            this->_existing->FormattingEnabled = true;
            this->_existing->ItemHeight = 18;
            this->_existing->Location = System::Drawing::Point(32, 328);
            this->_existing->Name = L"_existing";
            this->_existing->Size = System::Drawing::Size(668, 130);
            this->_existing->TabIndex = 9;
            //
            // _btnPlay
            //
            this->_btnPlay->GlowColor = System::Drawing::Color::FromArgb(0, 255, 178);
            this->_btnPlay->Glyph = L"▶";
            this->_btnPlay->Location = System::Drawing::Point(720, 132);
            this->_btnPlay->Name = L"_btnPlay";
            this->_btnPlay->Size = System::Drawing::Size(200, 48);
            this->_btnPlay->TabIndex = 10;
            this->_btnPlay->Text = L"Играть";
            this->_btnPlay->Click += gcnew System::EventHandler(this, &ProfileForm::OnPlay);
            //
            // _btnNew
            //
            this->_btnNew->GlowColor = System::Drawing::Color::FromArgb(86, 156, 214);
            this->_btnNew->Glyph = L"+";
            this->_btnNew->Location = System::Drawing::Point(720, 196);
            this->_btnNew->Name = L"_btnNew";
            this->_btnNew->Size = System::Drawing::Size(200, 48);
            this->_btnNew->TabIndex = 11;
            this->_btnNew->Text = L"Новый";
            this->_btnNew->Click += gcnew System::EventHandler(this, &ProfileForm::OnNew);
            //
            // _btnDelete
            //
            this->_btnDelete->GlowColor = System::Drawing::Color::FromArgb(255, 45, 120);
            this->_btnDelete->Glyph = L"✕";
            this->_btnDelete->Location = System::Drawing::Point(720, 260);
            this->_btnDelete->Name = L"_btnDelete";
            this->_btnDelete->Size = System::Drawing::Size(200, 48);
            this->_btnDelete->TabIndex = 12;
            this->_btnDelete->Text = L"Удалить";
            this->_btnDelete->Click += gcnew System::EventHandler(this, &ProfileForm::OnDelete);
            //
            // _footer
            //
            this->_footer->AutoSize = true;
            this->_footer->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9));
            this->_footer->ForeColor = System::Drawing::Color::FromArgb(90, 122, 154);
            this->_footer->Location = System::Drawing::Point(32, 528);
            this->_footer->Name = L"_footer";
            this->_footer->Size = System::Drawing::Size(280, 15);
            this->_footer->TabIndex = 13;
            this->_footer->Text = L"© Hamroqulov Samirbek, Avezjanov Bobur, Sultonov Husan — Hi Script!";
            //
            // ProfileForm
            //
            this->AutoScaleDimensions = System::Drawing::SizeF(7, 15);
            this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
            this->BackColor = System::Drawing::Color::FromArgb(10, 14, 26);
            this->ClientSize = System::Drawing::Size(940, 600);
            this->Controls->Add(this->_footer);
            this->Controls->Add(this->_btnDelete);
            this->Controls->Add(this->_btnNew);
            this->Controls->Add(this->_btnPlay);
            this->Controls->Add(this->_existing);
            this->Controls->Add(this->_lblExisting);
            this->Controls->Add(this->_avatar);
            this->Controls->Add(this->_lblAvatar);
            this->Controls->Add(this->_localeCombo);
            this->Controls->Add(this->_lblLocale);
            this->Controls->Add(this->_nameInput);
            this->Controls->Add(this->_lblName);
            this->Controls->Add(this->_hint);
            this->Controls->Add(this->_title);
            this->ForeColor = System::Drawing::Color::FromArgb(232, 244, 253);
            this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::Sizable;
            this->MaximizeBox = true;
            this->Name = L"ProfileForm";
            this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
            this->WindowState = System::Windows::Forms::FormWindowState::Maximized;
            this->Text = L"Hi Script!";
            this->ResumeLayout(false);
            this->PerformLayout();
        }
#pragma endregion

        void RefreshExisting()
        {
            _existing->Items->Clear();
            for each (Player^ p in DatabaseManager::Instance->ListPlayers()) {
                _existing->Items->Add(String::Format(L"{0}  ·  Lv {1}  ·  {2} XP",
                    p->Name, p->Level, p->Xp));
            }
        }

        System::Void OnLocaleChange(System::Object^ /*s*/, System::EventArgs^ /*e*/)
        {
            int i = _localeCombo->SelectedIndex;
            List<LocaleInfo^>^ all = LocalizationManager::ListLocales();
            if (i < 0 || i >= all->Count) return;
            LocalizationManager::SetLocale(all[i]->Code);
            _title->Text = LocalizationManager::T("profile_title");
            _hint->Text = LocalizationManager::T("profile_hint");
            _btnPlay->Text = LocalizationManager::T("profile_play");
            _btnNew->Text = LocalizationManager::T("profile_new");
            _btnDelete->Text = LocalizationManager::T("profile_delete");
            LocalizationManager::ApplyTo(this);
        }

        System::Void OnPlay(System::Object^ /*s*/, System::EventArgs^ /*e*/)
        {
            String^ name = _nameInput->Text == nullptr ? "" : _nameInput->Text->Trim();
            if (String::IsNullOrEmpty(name) && _existing->SelectedIndex >= 0) {
                String^ raw = (String^)_existing->Items[_existing->SelectedIndex];
                int idx = raw->IndexOf(L"  ·  ");
                name = idx > 0 ? raw->Substring(0, idx) : raw;
            }
            if (String::IsNullOrEmpty(name)) {
                MessageBox::Show(this, LocalizationManager::T("profile_need_name"),
                    Theme::AppName, MessageBoxButtons::OK, MessageBoxIcon::Information);
                return;
            }

            String^ errorKey = "";
            if (!DatabaseManager::Instance->IsValidNickname(name, errorKey)) {
                MessageBox::Show(this, LocalizationManager::T(errorKey),
                    Theme::AppName, MessageBoxButtons::OK, MessageBoxIcon::Warning);
                return;
            }

            bool creating = (DatabaseManager::Instance->LoadPlayerByIdOrName(name) == nullptr);
            if (creating && DatabaseManager::Instance->IsNicknameTaken(name)) {
                MessageBox::Show(this, LocalizationManager::T("nickname_taken"),
                    Theme::AppName, MessageBoxButtons::OK, MessageBoxIcon::Warning);
                return;
            }

            _pp = PlayerProgress::Load(name);
            _pp->Hero->Name = name;
            if (creating) {
                _pp->Hero->AvatarId = _avatar->SelectedIndex;
                _pp->Hero->AvatarPath = (_avatar->SelectedIndex == 8) ? _avatar->CustomImagePath : "";
            }

            int li = _localeCombo->SelectedIndex;
            if (li >= 0) {
                List<LocaleInfo^>^ all = LocalizationManager::ListLocales();
                _pp->Hero->PreferredLocale = all[li]->Code;
            }
            _pp->Save();

            MainMenuForm^ menu = gcnew MainMenuForm(_pp);
            Hide();
            menu->ShowDialog();
            Close();
        }

        System::Void OnNew(System::Object^ /*s*/, System::EventArgs^ /*e*/)
        {
            _nameInput->Focus();
            _nameInput->Clear();
            _existing->ClearSelected();
        }

        System::Void OnDelete(System::Object^ /*s*/, System::EventArgs^ /*e*/)
        {
            if (_existing->SelectedIndex < 0) return;
            String^ raw = (String^)_existing->Items[_existing->SelectedIndex];
            int idx = raw->IndexOf(L"  ·  ");
            String^ name = idx > 0 ? raw->Substring(0, idx) : raw;

            System::Windows::Forms::DialogResult dr = MessageBox::Show(this,
                LocalizationManager::T("profile_delete_confirm") + "\n\n" + name,
                Theme::AppName, MessageBoxButtons::YesNo, MessageBoxIcon::Warning);
            if (dr != System::Windows::Forms::DialogResult::Yes) return;

            String^ root = DatabaseManager::Instance->DataRoot;
            String^ players = Path::Combine(root, "players");
            for each (String^ f in Directory::GetFiles(players)) {
                String^ fn = Path::GetFileNameWithoutExtension(f)->ToLowerInvariant();
                if (fn->StartsWith(name->ToLowerInvariant())) {
                    try { File::Delete(f); } catch (Exception^) {}
                }
            }
            RefreshExisting();
        }
    };
}
