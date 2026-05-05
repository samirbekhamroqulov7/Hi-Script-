#include "ProfileForm.h"
#include "MainMenuForm.h"
#include "../Theme.h"
#include "../Localization/LocalizationManager.h"
#include "../Data/DatabaseManager.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::IO;
using namespace System::Windows::Forms;

namespace HiScript {

    ProfileForm::ProfileForm() {
        Text = Theme::AppName + " — " + LocalizationManager::T("profile_title");
        Width = 920;
        Height = 600;
        StartPosition = FormStartPosition::CenterScreen;
        BackColor = Theme::Background;
        ForeColor = Theme::TextPrimary;
        FormBorderStyle = ::FormBorderStyle::FixedSingle;
        MaximizeBox = false;
        Build();
        RefreshExisting();
        LocalizationManager::ApplyTo(this);
    }

    void ProfileForm::Build() {
        _title = gcnew Label();
        _title->Text = LocalizationManager::T("profile_title");
        _title->Font = gcnew System::Drawing::Font("Segoe UI", 22, FontStyle::Bold);
        _title->ForeColor = Theme::AccentPrimary;
        _title->AutoSize = true;
        _title->Location = Point(32, 24);
        Controls->Add(_title);

        _hint = gcnew Label();
        _hint->Text = LocalizationManager::T("profile_hint");
        _hint->Font = gcnew System::Drawing::Font("Segoe UI", 10);
        _hint->ForeColor = Theme::TextSecondary;
        _hint->AutoSize = true;
        _hint->Location = Point(32, 70);
        Controls->Add(_hint);

        // Поле имени
        Label^ lblName = gcnew Label();
        lblName->Text = LocalizationManager::T("profile_name");
        lblName->Font = gcnew System::Drawing::Font("Segoe UI", 10, FontStyle::Bold);
        lblName->ForeColor = Theme::TextPrimary;
        lblName->Location = Point(32, 110);
        lblName->AutoSize = true;
        Controls->Add(lblName);

        _nameInput = gcnew TextBox();
        _nameInput->Location = Point(32, 132);
        _nameInput->Width = 360;
        _nameInput->Font = gcnew System::Drawing::Font("Segoe UI", 12);
        _nameInput->BackColor = Theme::BackgroundAlt;
        _nameInput->ForeColor = Theme::TextPrimary;
        _nameInput->BorderStyle = ::BorderStyle::FixedSingle;
        Controls->Add(_nameInput);

        // Локаль
        Label^ lblLocale = gcnew Label();
        lblLocale->Text = LocalizationManager::T("profile_language");
        lblLocale->Font = gcnew System::Drawing::Font("Segoe UI", 10, FontStyle::Bold);
        lblLocale->ForeColor = Theme::TextPrimary;
        lblLocale->Location = Point(420, 110);
        lblLocale->AutoSize = true;
        Controls->Add(lblLocale);

        _localeCombo = gcnew ComboBox();
        _localeCombo->Location = Point(420, 132);
        _localeCombo->Width = 280;
        _localeCombo->Font = gcnew System::Drawing::Font("Segoe UI", 11);
        _localeCombo->DropDownStyle = ComboBoxStyle::DropDownList;
        _localeCombo->BackColor = Theme::BackgroundAlt;
        _localeCombo->ForeColor = Theme::TextPrimary;
        for each (LocaleInfo^ info in LocalizationManager::ListLocales()) {
            _localeCombo->Items->Add(info->NativeName + " (" + info->Code + ")");
            if (info->Code == LocalizationManager::CurrentCode)
                _localeCombo->SelectedIndex = _localeCombo->Items->Count - 1;
        }
        if (_localeCombo->SelectedIndex < 0 && _localeCombo->Items->Count > 0)
            _localeCombo->SelectedIndex = 0;
        _localeCombo->SelectedIndexChanged += gcnew EventHandler(this, &ProfileForm::OnLocaleChange);
        Controls->Add(_localeCombo);

        // Аватар
        Label^ lblAvatar = gcnew Label();
        lblAvatar->Text = LocalizationManager::T("profile_avatar");
        lblAvatar->Font = gcnew System::Drawing::Font("Segoe UI", 10, FontStyle::Bold);
        lblAvatar->ForeColor = Theme::TextPrimary;
        lblAvatar->Location = Point(32, 175);
        lblAvatar->AutoSize = true;
        Controls->Add(lblAvatar);

        _avatar = gcnew AvatarSelector();
        _avatar->Location = Point(32, 198);
        _avatar->Width = 668;
        _avatar->Height = 90;
        Controls->Add(_avatar);

        // Существующие профили
        Label^ lblExisting = gcnew Label();
        lblExisting->Text = LocalizationManager::T("profile_existing");
        lblExisting->Font = gcnew System::Drawing::Font("Segoe UI", 10, FontStyle::Bold);
        lblExisting->ForeColor = Theme::TextPrimary;
        lblExisting->Location = Point(32, 305);
        lblExisting->AutoSize = true;
        Controls->Add(lblExisting);

        _existing = gcnew ListBox();
        _existing->Location = Point(32, 328);
        _existing->Width = 668;
        _existing->Height = 140;
        _existing->Font = gcnew System::Drawing::Font("Segoe UI", 11);
        _existing->BackColor = Theme::BackgroundAlt;
        _existing->ForeColor = Theme::TextPrimary;
        _existing->BorderStyle = ::BorderStyle::FixedSingle;
        Controls->Add(_existing);

        // Кнопки
        _btnPlay = gcnew NeonButton();
        _btnPlay->Text = LocalizationManager::T("profile_play");
        _btnPlay->GlowColor = Theme::AccentPrimary;
        _btnPlay->Glyph = L"▶";
        _btnPlay->Width = 200;
        _btnPlay->Location = Point(720, 132);
        _btnPlay->Click += gcnew EventHandler(this, &ProfileForm::OnPlay);
        Controls->Add(_btnPlay);

        _btnNew = gcnew NeonButton();
        _btnNew->Text = LocalizationManager::T("profile_new");
        _btnNew->GlowColor = Theme::AccentBlue;
        _btnNew->Glyph = L"+";
        _btnNew->Width = 200;
        _btnNew->Location = Point(720, 196);
        _btnNew->Click += gcnew EventHandler(this, &ProfileForm::OnNew);
        Controls->Add(_btnNew);

        _btnDelete = gcnew NeonButton();
        _btnDelete->Text = LocalizationManager::T("profile_delete");
        _btnDelete->GlowColor = Theme::AccentDanger;
        _btnDelete->Glyph = L"✕";
        _btnDelete->Width = 200;
        _btnDelete->Location = Point(720, 260);
        _btnDelete->Click += gcnew EventHandler(this, &ProfileForm::OnDelete);
        Controls->Add(_btnDelete);

        Label^ footer = gcnew Label();
        footer->Text = "© " + Theme::Developer + " — Hi Script! v" + Theme::AppVersion;
        footer->Font = gcnew System::Drawing::Font("Segoe UI", 9);
        footer->ForeColor = Theme::TextSecondary;
        footer->AutoSize = true;
        footer->Location = Point(32, 528);
        Controls->Add(footer);
    }

    void ProfileForm::OnLocaleChange(Object^ /*s*/, EventArgs^ /*e*/) {
        int i = _localeCombo->SelectedIndex;
        List<LocaleInfo^>^ all = LocalizationManager::ListLocales();
        if (i < 0 || i >= all->Count) return;
        LocalizationManager::SetLocale(all[i]->Code);
        // Обновим тексты
        _title->Text = LocalizationManager::T("profile_title");
        _hint->Text = LocalizationManager::T("profile_hint");
        _btnPlay->Text = LocalizationManager::T("profile_play");
        _btnNew->Text = LocalizationManager::T("profile_new");
        _btnDelete->Text = LocalizationManager::T("profile_delete");
        LocalizationManager::ApplyTo(this);
    }

    void ProfileForm::RefreshExisting() {
        _existing->Items->Clear();
        for each (Player^ p in DatabaseManager::Instance->ListPlayers()) {
            _existing->Items->Add(String::Format("{0}  ·  Lv {1}  ·  {2} XP", p->Name, p->Level, p->Xp));
        }
    }

    void ProfileForm::OnPlay(Object^ /*s*/, EventArgs^ /*e*/) {
        String^ name = _nameInput->Text == nullptr ? "" : _nameInput->Text->Trim();
        if (String::IsNullOrEmpty(name) && _existing->SelectedIndex >= 0) {
            String^ raw = (String^)_existing->Items[_existing->SelectedIndex];
            int idx = raw->IndexOf("  ·  ");
            name = idx > 0 ? raw->Substring(0, idx) : raw;
        }
        if (String::IsNullOrEmpty(name)) {
            MessageBox::Show(this, LocalizationManager::T("profile_need_name"),
                Theme::AppName, MessageBoxButtons::OK, MessageBoxIcon::Information);
            return;
        }
        _pp = PlayerProgress::Load(name);
        _pp->Player->Name = name;
        _pp->Player->AvatarId = _avatar->SelectedIndex;

        int li = _localeCombo->SelectedIndex;
        if (li >= 0) {
            List<LocaleInfo^>^ all = LocalizationManager::ListLocales();
            _pp->Player->PreferredLocale = all[li]->Code;
        }
        _pp->Save();

        MainMenuForm^ menu = gcnew MainMenuForm(_pp);
        Hide();
        menu->ShowDialog();
        Close();
    }

    void ProfileForm::OnNew(Object^ /*s*/, EventArgs^ /*e*/) {
        _nameInput->Focus();
        _nameInput->Clear();
        _existing->ClearSelected();
    }

    void ProfileForm::OnDelete(Object^ /*s*/, EventArgs^ /*e*/) {
        if (_existing->SelectedIndex < 0) return;
        String^ raw = (String^)_existing->Items[_existing->SelectedIndex];
        int idx = raw->IndexOf("  ·  ");
        String^ name = idx > 0 ? raw->Substring(0, idx) : raw;

        ::DialogResult dr = MessageBox::Show(this,
            LocalizationManager::T("profile_delete_confirm") + "\n\n" + name,
            Theme::AppName, MessageBoxButtons::YesNo, MessageBoxIcon::Warning);
        if (dr != ::DialogResult::Yes) return;

        // Удаляем файлы профиля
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
}
