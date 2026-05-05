#include "SettingsForm.h"
#include "../Theme.h"
#include "../Localization/LocalizationManager.h"
#include "../Services/SoundService.h"
#include "../Controls/NeonButton.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace System::Drawing::Text;
using namespace System::Windows::Forms;

namespace HiScript {

    SettingsForm::SettingsForm(PlayerProgress^ pp) {
        _pp = pp;
        Text = Theme::AppName + " — " + LocalizationManager::T("settings_title");
        Width = 760; Height = 600;
        StartPosition = FormStartPosition::CenterScreen;
        BackColor = Theme::Background;
        ForeColor = Theme::TextPrimary;
        FormBorderStyle = ::FormBorderStyle::FixedSingle;
        MaximizeBox = false;
        Build();
        LocalizationManager::ApplyTo(this);
    }

    void SettingsForm::Build() {
        Label^ title = gcnew Label();
        title->Text = LocalizationManager::T("settings_title");
        title->Font = gcnew System::Drawing::Font("Segoe UI", 22, FontStyle::Bold);
        title->ForeColor = Theme::AccentPrimary;
        title->AutoSize = true;
        title->Location = Point(32, 24);
        Controls->Add(title);

        Label^ lblLocale = gcnew Label();
        lblLocale->Text = LocalizationManager::T("settings_language");
        lblLocale->Font = gcnew System::Drawing::Font("Segoe UI", 11, FontStyle::Bold);
        lblLocale->ForeColor = Theme::TextPrimary;
        lblLocale->AutoSize = true;
        lblLocale->Location = Point(32, 100);
        Controls->Add(lblLocale);

        _localeCombo = gcnew ComboBox();
        _localeCombo->Location = Point(32, 128);
        _localeCombo->Width = 380;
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
        _localeCombo->SelectedIndexChanged += gcnew EventHandler(this, &SettingsForm::OnLocale);
        Controls->Add(_localeCombo);

        Label^ langCount = gcnew Label();
        langCount->Text = LocalizationManager::T("settings_lang_count",
            LocalizationManager::ListLocales()->Count);
        langCount->Font = gcnew System::Drawing::Font("Cascadia Code", 9);
        langCount->ForeColor = Theme::TextSecondary;
        langCount->AutoSize = true;
        langCount->Location = Point(32, 158);
        Controls->Add(langCount);

        // Звук
        _soundCheck = gcnew CheckBox();
        _soundCheck->Text = LocalizationManager::T("settings_sound");
        _soundCheck->Font = gcnew System::Drawing::Font("Segoe UI", 11);
        _soundCheck->ForeColor = Theme::TextPrimary;
        _soundCheck->BackColor = Theme::Background;
        _soundCheck->Checked = SoundService::Enabled;
        _soundCheck->AutoSize = true;
        _soundCheck->Location = Point(32, 210);
        _soundCheck->CheckedChanged += gcnew EventHandler(this, &SettingsForm::OnSound);
        Controls->Add(_soundCheck);

        // О приложении
        Label^ aboutTitle = gcnew Label();
        aboutTitle->Text = LocalizationManager::T("settings_about");
        aboutTitle->Font = gcnew System::Drawing::Font("Segoe UI", 11, FontStyle::Bold);
        aboutTitle->ForeColor = Theme::AccentGold;
        aboutTitle->AutoSize = true;
        aboutTitle->Location = Point(32, 270);
        Controls->Add(aboutTitle);

        Label^ aboutBody = gcnew Label();
        aboutBody->Text = String::Format(
            "{0} v{1}\n© {2}\n\n{3}",
            Theme::AppName, Theme::AppVersion, Theme::Developer,
            LocalizationManager::T("settings_about_body"));
        aboutBody->Font = gcnew System::Drawing::Font("Segoe UI", 10);
        aboutBody->ForeColor = Theme::TextPrimary;
        aboutBody->AutoSize = false;
        aboutBody->Width = ClientSize.Width - 64;
        aboutBody->Height = 120;
        aboutBody->Location = Point(32, 296);
        Controls->Add(aboutBody);

        NeonButton^ back = gcnew NeonButton();
        back->Text = LocalizationManager::T("button_back");
        back->Glyph = L"←";
        back->GlowColor = Theme::AccentDanger;
        back->Width = 200; back->Height = 48;
        back->Location = Point(32, ClientSize.Height - 80);
        back->Click += gcnew EventHandler(this, &SettingsForm::OnBack);
        Controls->Add(back);
    }

    void SettingsForm::OnLocale(Object^ /*s*/, EventArgs^ /*e*/) {
        int i = _localeCombo->SelectedIndex;
        List<LocaleInfo^>^ all = LocalizationManager::ListLocales();
        if (i < 0 || i >= all->Count) return;
        LocalizationManager::SetLocale(all[i]->Code);
        _pp->Player->PreferredLocale = all[i]->Code;
        _pp->Save();
        LocalizationManager::ApplyTo(this);
        // Обновляем подписи
        Text = Theme::AppName + " — " + LocalizationManager::T("settings_title");
    }

    void SettingsForm::OnSound(Object^ /*s*/, EventArgs^ /*e*/) {
        SoundService::Enabled = _soundCheck->Checked;
    }

    void SettingsForm::OnBack(Object^ /*s*/, EventArgs^ /*e*/) {
        _pp->Save();
        Close();
    }
}
