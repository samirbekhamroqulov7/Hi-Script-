#pragma once
// =============================================================
// Hi Script! — настройки: язык, тема, звук и фоновые треки.
// =============================================================

#include "../Data/PlayerProgress.h"
#include "../Data/DatabaseManager.h"
#include "../Controls/NeonButton.h"
#include "../Services/SoundService.h"
#include "../Theme.h"
#include "../AppIcon.h"
#include "../Localization/LocalizationManager.h"
#include "FormLayoutHelper.h"

namespace HiScript {

    using namespace System;
    using namespace System::ComponentModel;
    using namespace System::Collections;
    using namespace System::Collections::Generic;
    using namespace System::Drawing;
    using namespace System::Windows::Forms;

    public ref class SettingsForm : public System::Windows::Forms::Form
    {
    public:
        SettingsForm(void)
        {
            InitializeComponent();
            AppIcon::ApplyToForm(this);
        }

        SettingsForm(PlayerProgress^ pp)
        {
            _pp = pp;
            InitializeComponent();
            ApplyThemeToForm();

            this->ClientSize = System::Drawing::Size(820, 680);
            this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
            this->WindowState = System::Windows::Forms::FormWindowState::Maximized;
            this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::Sizable;
            this->MaximizeBox = true;

            this->Tag = "title:settings_title";
            _title->Tag = "text:settings_title";
            _lblLocale->Tag = "text:settings_language";
            _lblTheme->Tag = "text:settings_theme";
            _lblBackground->Tag = "text:settings_background_sound";
            _soundCheck->Tag = "text:settings_sound";
            _aboutTitle->Tag = "text:settings_about";
            _btnBack->Tag = "text:button_back";

            FillLocaleCombo();
            FillThemeCombo();
            FillBackgroundCombo();

            _loading = true;
            _soundCheck->Checked = SoundService::Enabled;
            _loading = false;
            UpdateTexts();
            LayoutSettings();

            HiScript::FormLayoutHelper::FixOutOfBoundsControls(this);
            LocalizationManager::RegisterForm(this);
            LocalizationManager::ApplyTo(this);
        }

        void UpdateTexts()
        {
            Text = Theme::AppName + " — " + LocalizationManager::T("settings_title");
            _title->Text = LocalizationManager::T("settings_title");
            _lblLocale->Text = LocalizationManager::T("settings_language");
            _lblTheme->Text = LocalizationManager::T("settings_theme");
            _lblBackground->Text = LocalizationManager::T("settings_background_sound");
            _langCount->Text = LocalizationManager::T("settings_lang_count",
                (Object^)LocalizationManager::ListLocales()->Count);
            _soundCheck->Text = LocalizationManager::T("settings_sound");
            _aboutTitle->Text = LocalizationManager::T("settings_about");
            _aboutBody->Text = String::Format(
                "{0} v{1}\n© {2}\n\n{3}",
                Theme::AppName, Theme::AppVersion, Theme::Developer,
                LocalizationManager::T("settings_about_body"));
            _btnBack->Text = LocalizationManager::T("button_back");
        }

    protected:
        ~SettingsForm()
        {
            LocalizationManager::UnregisterForm(this);
            if (components) delete components;
        }

        virtual void OnResize(EventArgs^ e) override
        {
            Form::OnResize(e);
            LayoutSettings();
        }

    private:
        PlayerProgress^ _pp;
        bool _loading;

        System::ComponentModel::IContainer^ components;
        System::Windows::Forms::Label^      _title;
        System::Windows::Forms::Label^      _lblLocale;
        System::Windows::Forms::ComboBox^   _localeCombo;
        System::Windows::Forms::Label^      _langCount;
        System::Windows::Forms::Label^      _lblTheme;
        System::Windows::Forms::ComboBox^   _themeCombo;
        System::Windows::Forms::CheckBox^   _soundCheck;
        System::Windows::Forms::Label^      _lblBackground;
        System::Windows::Forms::ComboBox^   _backgroundCombo;
        System::Windows::Forms::Label^      _aboutTitle;
        System::Windows::Forms::Label^      _aboutBody;
        HiScript::NeonButton^               _btnBack;

        void FillLocaleCombo()
        {
            bool oldLoading = _loading;
            _loading = true;
            _localeCombo->Items->Clear();
            for each (LocaleInfo^ info in LocalizationManager::ListLocales()) {
                _localeCombo->Items->Add(info->NativeName + " (" + info->Code + ")");
                if (info->Code == LocalizationManager::CurrentCode)
                    _localeCombo->SelectedIndex = _localeCombo->Items->Count - 1;
            }
            if (_localeCombo->SelectedIndex < 0 && _localeCombo->Items->Count > 0)
                _localeCombo->SelectedIndex = 0;
            _loading = oldLoading;
        }

        void FillThemeCombo()
        {
            bool oldLoading = _loading;
            _loading = true;
            _themeCombo->Items->Clear();
            array<String^>^ ids = Theme::ThemeIds();
            for each (String^ id in ids) {
                _themeCombo->Items->Add(Theme::DisplayName(id));
                if (id == Theme::CurrentThemeId) _themeCombo->SelectedIndex = _themeCombo->Items->Count - 1;
            }
            if (_themeCombo->SelectedIndex < 0 && _themeCombo->Items->Count > 0) _themeCombo->SelectedIndex = 0;
            _loading = oldLoading;
        }

        void FillBackgroundCombo()
        {
            bool oldLoading = _loading;
            _loading = true;
            _backgroundCombo->Items->Clear();
            array<String^>^ ids = SoundService::BackgroundIds();
            for each (String^ id in ids) {
                String^ label = SoundService::BackgroundDisplayName(id);
                if (id == "none") label = LocalizationManager::T("settings_background_none");
                _backgroundCombo->Items->Add(label);
                if (id == SoundService::BackgroundId) _backgroundCombo->SelectedIndex = _backgroundCombo->Items->Count - 1;
            }
            if (_backgroundCombo->SelectedIndex < 0 && _backgroundCombo->Items->Count > 0) _backgroundCombo->SelectedIndex = 0;
            _loading = oldLoading;
        }

        void ApplyThemeToForm()
        {
            BackColor = Theme::Background;
            ForeColor = Theme::TextPrimary;
            ApplyThemeToControls(this->Controls);
            if (_title != nullptr) _title->ForeColor = Theme::AccentPrimary;
            if (_aboutTitle != nullptr) _aboutTitle->ForeColor = Theme::AccentGold;
            if (_btnBack != nullptr) _btnBack->GlowColor = Theme::AccentDanger;
        }

        void ApplyThemeToControls(Control::ControlCollection^ controls)
        {
            for each (Control^ c in controls) {
                if (dynamic_cast<ComboBox^>(c) != nullptr) {
                    c->BackColor = Theme::BackgroundAlt;
                    c->ForeColor = Theme::TextPrimary;
                } else if (dynamic_cast<CheckBox^>(c) != nullptr) {
                    c->BackColor = Theme::Background;
                    c->ForeColor = Theme::TextPrimary;
                } else if (dynamic_cast<Label^>(c) != nullptr) {
                    c->BackColor = Color::Transparent;
                    c->ForeColor = Theme::TextPrimary;
                }
                if (c->Controls != nullptr && c->Controls->Count > 0) ApplyThemeToControls(c->Controls);
            }
        }

        void LayoutSettings()
        {
            if (_title == nullptr || ClientSize.Width <= 0 || ClientSize.Height <= 0) return;

            int x = 42;
            int w = Math::Min(520, Math::Max(320, ClientSize.Width - 84));
            _title->Location = System::Drawing::Point(x, 28);
            _title->Size = System::Drawing::Size(w, 48);

            int y = 104;
            int labelH = 22;
            int comboH = 30;
            int gap = 20;

            _lblLocale->Location = System::Drawing::Point(x, y);
            _lblLocale->Size = System::Drawing::Size(w, labelH);
            _localeCombo->Location = System::Drawing::Point(x, y + 28);
            _localeCombo->Size = System::Drawing::Size(w, comboH);
            _langCount->Location = System::Drawing::Point(x, y + 62);
            _langCount->Size = System::Drawing::Size(w, 18);

            y += 96;
            _lblTheme->Location = System::Drawing::Point(x, y);
            _lblTheme->Size = System::Drawing::Size(w, labelH);
            _themeCombo->Location = System::Drawing::Point(x, y + 28);
            _themeCombo->Size = System::Drawing::Size(w, comboH);

            y += 82;
            _soundCheck->Location = System::Drawing::Point(x, y);
            _soundCheck->Size = System::Drawing::Size(w, 30);

            y += 54;
            _lblBackground->Location = System::Drawing::Point(x, y);
            _lblBackground->Size = System::Drawing::Size(w, labelH);
            _backgroundCombo->Location = System::Drawing::Point(x, y + 28);
            _backgroundCombo->Size = System::Drawing::Size(w, comboH);

            y += 88 + gap;
            _aboutTitle->Location = System::Drawing::Point(x, y);
            _aboutTitle->Size = System::Drawing::Size(w, 26);
            _aboutBody->Location = System::Drawing::Point(x, y + 34);
            _aboutBody->Size = System::Drawing::Size(Math::Max(300, ClientSize.Width - 84), Math::Max(110, ClientSize.Height - y - 132));

            _btnBack->Location = System::Drawing::Point(x, ClientSize.Height - 72);
            _btnBack->Size = System::Drawing::Size(220, 52);
        }

#pragma region Windows Form Designer generated code
        void InitializeComponent(void)
        {
            this->components = (gcnew System::ComponentModel::Container());
            this->_title = (gcnew System::Windows::Forms::Label());
            this->_lblLocale = (gcnew System::Windows::Forms::Label());
            this->_localeCombo = (gcnew System::Windows::Forms::ComboBox());
            this->_langCount = (gcnew System::Windows::Forms::Label());
            this->_lblTheme = (gcnew System::Windows::Forms::Label());
            this->_themeCombo = (gcnew System::Windows::Forms::ComboBox());
            this->_soundCheck = (gcnew System::Windows::Forms::CheckBox());
            this->_lblBackground = (gcnew System::Windows::Forms::Label());
            this->_backgroundCombo = (gcnew System::Windows::Forms::ComboBox());
            this->_aboutTitle = (gcnew System::Windows::Forms::Label());
            this->_aboutBody = (gcnew System::Windows::Forms::Label());
            this->_btnBack = (gcnew HiScript::NeonButton());
            this->SuspendLayout();
            //
            // _title
            //
            this->_title->Font = (gcnew System::Drawing::Font(L"Segoe UI", 24, System::Drawing::FontStyle::Bold));
            this->_title->ForeColor = Theme::AccentPrimary;
            this->_title->Text = L"Настройки";
            //
            // labels and combos
            //
            this->_lblLocale->Font = (gcnew System::Drawing::Font(L"Segoe UI", 11, System::Drawing::FontStyle::Bold));
            this->_lblLocale->Text = L"Язык интерфейса";
            this->_localeCombo->BackColor = Theme::BackgroundAlt;
            this->_localeCombo->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
            this->_localeCombo->Font = (gcnew System::Drawing::Font(L"Segoe UI", 11));
            this->_localeCombo->ForeColor = Theme::TextPrimary;
            this->_localeCombo->SelectedIndexChanged += gcnew System::EventHandler(this, &SettingsForm::OnLocale);

            this->_langCount->Font = (gcnew System::Drawing::Font(L"Cascadia Code", 9));
            this->_langCount->ForeColor = Theme::TextSecondary;
            this->_langCount->Text = L"194 языков";

            this->_lblTheme->Font = (gcnew System::Drawing::Font(L"Segoe UI", 11, System::Drawing::FontStyle::Bold));
            this->_lblTheme->Text = L"Тема оформления";
            this->_themeCombo->BackColor = Theme::BackgroundAlt;
            this->_themeCombo->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
            this->_themeCombo->Font = (gcnew System::Drawing::Font(L"Segoe UI", 11));
            this->_themeCombo->ForeColor = Theme::TextPrimary;
            this->_themeCombo->SelectedIndexChanged += gcnew System::EventHandler(this, &SettingsForm::OnTheme);

            this->_soundCheck->BackColor = Theme::Background;
            this->_soundCheck->Font = (gcnew System::Drawing::Font(L"Segoe UI", 11));
            this->_soundCheck->ForeColor = Theme::TextPrimary;
            this->_soundCheck->Text = L"Звуковые эффекты";
            this->_soundCheck->UseVisualStyleBackColor = false;
            this->_soundCheck->CheckedChanged += gcnew System::EventHandler(this, &SettingsForm::OnSound);

            this->_lblBackground->Font = (gcnew System::Drawing::Font(L"Segoe UI", 11, System::Drawing::FontStyle::Bold));
            this->_lblBackground->Text = L"Фоновый звук";
            this->_backgroundCombo->BackColor = Theme::BackgroundAlt;
            this->_backgroundCombo->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
            this->_backgroundCombo->Font = (gcnew System::Drawing::Font(L"Segoe UI", 11));
            this->_backgroundCombo->ForeColor = Theme::TextPrimary;
            this->_backgroundCombo->SelectedIndexChanged += gcnew System::EventHandler(this, &SettingsForm::OnBackground);
            //
            // about
            //
            this->_aboutTitle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 11, System::Drawing::FontStyle::Bold));
            this->_aboutTitle->ForeColor = Theme::AccentGold;
            this->_aboutTitle->Text = L"О приложении";
            this->_aboutBody->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10));
            this->_aboutBody->ForeColor = Theme::TextPrimary;
            this->_aboutBody->Text = L"Hi Script!";
            //
            // _btnBack
            //
            this->_btnBack->GlowColor = Theme::AccentDanger;
            this->_btnBack->Glyph = L"←";
            this->_btnBack->Text = L"Назад";
            this->_btnBack->Click += gcnew System::EventHandler(this, &SettingsForm::OnBack);
            //
            // SettingsForm
            //
            this->AutoScaleDimensions = System::Drawing::SizeF(7, 15);
            this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
            this->BackColor = Theme::Background;
            this->ClientSize = System::Drawing::Size(820, 680);
            this->Controls->Add(this->_btnBack);
            this->Controls->Add(this->_aboutBody);
            this->Controls->Add(this->_aboutTitle);
            this->Controls->Add(this->_backgroundCombo);
            this->Controls->Add(this->_lblBackground);
            this->Controls->Add(this->_soundCheck);
            this->Controls->Add(this->_themeCombo);
            this->Controls->Add(this->_lblTheme);
            this->Controls->Add(this->_langCount);
            this->Controls->Add(this->_localeCombo);
            this->Controls->Add(this->_lblLocale);
            this->Controls->Add(this->_title);
            this->ForeColor = Theme::TextPrimary;
            this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::Sizable;
            this->MaximizeBox = true;
            this->Name = L"SettingsForm";
            this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
            this->Text = L"Hi Script!";
            this->ResumeLayout(false);
        }
#pragma endregion

        System::Void OnLocale(System::Object^ /*s*/, System::EventArgs^ /*e*/)
        {
            if (_loading) return;
            int i = _localeCombo->SelectedIndex;
            List<LocaleInfo^>^ all = LocalizationManager::ListLocales();
            if (i < 0 || i >= all->Count) return;

            LocalizationManager::SetLocale(all[i]->Code);
            DatabaseManager::SetSetting("ui.locale", all[i]->Code);
            if (_pp != nullptr && _pp->Hero != nullptr) {
                _pp->Hero->PreferredLocale = all[i]->Code;
                _pp->Save();
            }
            FillBackgroundCombo();
            UpdateTexts();
        }

        System::Void OnTheme(System::Object^ /*s*/, System::EventArgs^ /*e*/)
        {
            if (_loading) return;
            int i = _themeCombo->SelectedIndex;
            array<String^>^ ids = Theme::ThemeIds();
            if (i < 0 || i >= ids->Length) return;
            Theme::SetTheme(ids[i]);
            DatabaseManager::SetSetting("app.theme", ids[i]);
            ApplyThemeToForm();
            LayoutSettings();
            Invalidate(true);
            SoundService::Click();
        }

        System::Void OnBackground(System::Object^ /*s*/, System::EventArgs^ /*e*/)
        {
            if (_loading) return;
            int i = _backgroundCombo->SelectedIndex;
            array<String^>^ ids = SoundService::BackgroundIds();
            if (i < 0 || i >= ids->Length) return;
            SoundService::SetBackground(ids[i]);
            SoundService::Click();
        }

        System::Void OnSound(System::Object^ /*s*/, System::EventArgs^ /*e*/)
        {
            if (_loading) return;
            SoundService::Enabled = _soundCheck->Checked;
            SoundService::Click();
        }

        System::Void OnBack(System::Object^ /*s*/, System::EventArgs^ /*e*/)
        {
            SoundService::SaveSettings();
            if (_pp != nullptr) _pp->Save();
            Close();
        }
    };
}
