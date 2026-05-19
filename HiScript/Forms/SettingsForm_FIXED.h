#pragma once
// =============================================================
// Hi Script! — настройки: язык интерфейса, звук, разработчик.
// ИСПРАВЛЕНА версия с правильным макетом и локализацией
// =============================================================

#include "../Data/PlayerProgress.h"
#include "../Controls/NeonButton.h"
#include "../Services/SoundService.h"
#include "../Theme.h"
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
        }

        SettingsForm(PlayerProgress^ pp)
        {
            _pp = pp;
            InitializeComponent();

            // ===== УСТАНОВИТЬ ЯВНЫЙ РАЗМЕР И ПОЗИЦИЮ =====
            this->ClientSize = System::Drawing::Size(800, 650);
            this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
            this->WindowState = System::Windows::Forms::FormWindowState::Maximized;
            this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::Sizable;
            this->MaximizeBox = true;
            this->MinimizeBox = true;

            BackColor = Theme::Background;
            ForeColor = Theme::TextPrimary;

            // Устанавливаем теги для автоматического обновления
            this->Tag = "title:settings_title";
            _title->Tag = "text:settings_title";
            _lblLocale->Tag = "text:settings_language";
            _soundCheck->Tag = "text:settings_sound";
            _aboutTitle->Tag = "text:settings_about";
            _btnBack->Tag = "text:button_back";

            // Обновляем текстовые строки
            UpdateTexts();

            // Заполняем список языков
            _localeCombo->Items->Clear();
            List<LocaleInfo^>^ locales = LocalizationManager::ListLocales();
            for each (LocaleInfo^ info in locales) {
                _localeCombo->Items->Add(info->NativeName + " (" + info->Code + ")");
                if (info->Code == LocalizationManager::CurrentCode)
                    _localeCombo->SelectedIndex = _localeCombo->Items->Count - 1;
            }
            if (_localeCombo->SelectedIndex < 0 && _localeCombo->Items->Count > 0)
                _localeCombo->SelectedIndex = 0;

            _soundCheck->Checked = SoundService::Enabled;

            // ===== УСТАНОВИТЬ ЯКОРИРОВАНИЕ =====
            // Заголовок вверху
            _title->Anchor = System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Left;

            // Содержимое посередине (тянется)
            _lblLocale->Anchor = System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Left;
            _localeCombo->Anchor = System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Left | System::Windows::Forms::AnchorStyles::Right;
            _langCount->Anchor = System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Left;
            _soundCheck->Anchor = System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Left;
            _aboutTitle->Anchor = System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Left;
            _aboutBody->Anchor = System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Left | 
                                System::Windows::Forms::AnchorStyles::Right | System::Windows::Forms::AnchorStyles::Bottom;

            // Кнопка внизу
            _btnBack->Anchor = System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Left;

            // ===== ПРОВЕРИТЬ ВЫХОД ЗА ГРАНИЦЫ =====
            HiScript::FormLayoutHelper::FixOutOfBoundsControls(this);

            // Регистрируем форму для автоматического обновления
            LocalizationManager::RegisterForm(this);
            LocalizationManager::ApplyTo(this);
        }

        void UpdateTexts()
        {
            Text = Theme::AppName + " — " + LocalizationManager::T("settings_title");
            _title->Text = LocalizationManager::T("settings_title");
            _lblLocale->Text = LocalizationManager::T("settings_language");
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
            if (components)
            {
                delete components;
            }
        }

    private:
        PlayerProgress^ _pp;
        System::ComponentModel::IContainer^ components;
        System::Windows::Forms::Label^      _title;
        System::Windows::Forms::Label^      _lblLocale;
        System::Windows::Forms::ComboBox^   _localeCombo;
        System::Windows::Forms::Label^      _langCount;
        System::Windows::Forms::CheckBox^   _soundCheck;
        System::Windows::Forms::Label^      _aboutTitle;
        System::Windows::Forms::Label^      _aboutBody;
        HiScript::NeonButton^               _btnBack;

#pragma region Windows Form Designer generated code
        void InitializeComponent(void)
        {
            this->components = (gcnew System::ComponentModel::Container());
            this->_title = (gcnew System::Windows::Forms::Label());
            this->_lblLocale = (gcnew System::Windows::Forms::Label());
            this->_localeCombo = (gcnew System::Windows::Forms::ComboBox());
            this->_langCount = (gcnew System::Windows::Forms::Label());
            this->_soundCheck = (gcnew System::Windows::Forms::CheckBox());
            this->_aboutTitle = (gcnew System::Windows::Forms::Label());
            this->_aboutBody = (gcnew System::Windows::Forms::Label());
            this->_btnBack = (gcnew HiScript::NeonButton());
            this->SuspendLayout();

            // _title
            this->_title->AutoSize = true;
            this->_title->Font = (gcnew System::Drawing::Font(L"Segoe UI", 22, System::Drawing::FontStyle::Bold));
            this->_title->ForeColor = System::Drawing::Color::FromArgb(0, 255, 178);
            this->_title->Location = System::Drawing::Point(32, 24);
            this->_title->Name = L"_title";
            this->_title->Size = System::Drawing::Size(300, 40);
            this->_title->TabIndex = 0;
            this->_title->Text = L"Настройки";

            // _lblLocale
            this->_lblLocale->AutoSize = true;
            this->_lblLocale->Font = (gcnew System::Drawing::Font(L"Segoe UI", 11, System::Drawing::FontStyle::Bold));
            this->_lblLocale->ForeColor = System::Drawing::Color::FromArgb(232, 244, 253);
            this->_lblLocale->Location = System::Drawing::Point(32, 100);
            this->_lblLocale->Name = L"_lblLocale";
            this->_lblLocale->Size = System::Drawing::Size(200, 19);
            this->_lblLocale->TabIndex = 1;
            this->_lblLocale->Text = L"Язык интерфейса";

            // _localeCombo
            this->_localeCombo->BackColor = System::Drawing::Color::FromArgb(15, 22, 38);
            this->_localeCombo->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
            this->_localeCombo->Font = (gcnew System::Drawing::Font(L"Segoe UI", 11));
            this->_localeCombo->ForeColor = System::Drawing::Color::FromArgb(232, 244, 253);
            this->_localeCombo->FormattingEnabled = true;
            this->_localeCombo->Location = System::Drawing::Point(32, 128);
            this->_localeCombo->Name = L"_localeCombo";
            this->_localeCombo->Size = System::Drawing::Size(730, 28);
            this->_localeCombo->TabIndex = 2;
            this->_localeCombo->SelectedIndexChanged += gcnew System::EventHandler(this, &SettingsForm::OnLocale);

            // _langCount
            this->_langCount->AutoSize = true;
            this->_langCount->Font = (gcnew System::Drawing::Font(L"Cascadia Code", 9));
            this->_langCount->ForeColor = System::Drawing::Color::FromArgb(90, 122, 154);
            this->_langCount->Location = System::Drawing::Point(32, 165);
            this->_langCount->Name = L"_langCount";
            this->_langCount->Size = System::Drawing::Size(200, 14);
            this->_langCount->TabIndex = 3;
            this->_langCount->Text = L"170+ языков";

            // _soundCheck
            this->_soundCheck->AutoSize = true;
            this->_soundCheck->BackColor = System::Drawing::Color::FromArgb(10, 14, 26);
            this->_soundCheck->Font = (gcnew System::Drawing::Font(L"Segoe UI", 11));
            this->_soundCheck->ForeColor = System::Drawing::Color::FromArgb(232, 244, 253);
            this->_soundCheck->Location = System::Drawing::Point(32, 210);
            this->_soundCheck->Name = L"_soundCheck";
            this->_soundCheck->Size = System::Drawing::Size(120, 23);
            this->_soundCheck->TabIndex = 4;
            this->_soundCheck->Text = L"Звук";
            this->_soundCheck->UseVisualStyleBackColor = false;
            this->_soundCheck->CheckedChanged += gcnew System::EventHandler(this, &SettingsForm::OnSound);

            // _aboutTitle
            this->_aboutTitle->AutoSize = true;
            this->_aboutTitle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 11, System::Drawing::FontStyle::Bold));
            this->_aboutTitle->ForeColor = System::Drawing::Color::FromArgb(255, 215, 0);
            this->_aboutTitle->Location = System::Drawing::Point(32, 260);
            this->_aboutTitle->Name = L"_aboutTitle";
            this->_aboutTitle->Size = System::Drawing::Size(160, 19);
            this->_aboutTitle->TabIndex = 5;
            this->_aboutTitle->Text = L"О приложении";

            // _aboutBody
            this->_aboutBody->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10));
            this->_aboutBody->ForeColor = System::Drawing::Color::FromArgb(232, 244, 253);
            this->_aboutBody->Location = System::Drawing::Point(32, 290);
            this->_aboutBody->Name = L"_aboutBody";
            this->_aboutBody->Size = System::Drawing::Size(730, 250);
            this->_aboutBody->TabIndex = 6;
            this->_aboutBody->Text = L"Hi Script!";

            // _btnBack
            this->_btnBack->GlowColor = System::Drawing::Color::FromArgb(255, 45, 120);
            this->_btnBack->Glyph = L"←";
            this->_btnBack->Location = System::Drawing::Point(32, 580);
            this->_btnBack->Name = L"_btnBack";
            this->_btnBack->Size = System::Drawing::Size(200, 48);
            this->_btnBack->TabIndex = 7;
            this->_btnBack->Text = L"Назад";
            this->_btnBack->Click += gcnew System::EventHandler(this, &SettingsForm::OnBack);

            // SettingsForm
            this->AutoScaleDimensions = System::Drawing::SizeF(7, 15);
            this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
            this->BackColor = System::Drawing::Color::FromArgb(10, 14, 26);
            this->ClientSize = System::Drawing::Size(800, 650);
            this->Controls->Add(this->_btnBack);
            this->Controls->Add(this->_aboutBody);
            this->Controls->Add(this->_aboutTitle);
            this->Controls->Add(this->_soundCheck);
            this->Controls->Add(this->_langCount);
            this->Controls->Add(this->_localeCombo);
            this->Controls->Add(this->_lblLocale);
            this->Controls->Add(this->_title);
            this->ForeColor = System::Drawing::Color::FromArgb(232, 244, 253);
            this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::Sizable;
            this->MaximizeBox = true;
            this->Name = L"SettingsForm";
            this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
            this->Text = L"Hi Script! — Настройки";
            this->ResumeLayout(false);
            this->PerformLayout();
        }
#pragma endregion

        System::Void OnLocale(System::Object^ /*s*/, System::EventArgs^ /*e*/)
        {
            int i = _localeCombo->SelectedIndex;
            List<LocaleInfo^>^ all = LocalizationManager::ListLocales();
            if (i < 0 || i >= all->Count) return;

            LocalizationManager::SetLocale(all[i]->Code);
            _pp->Hero->PreferredLocale = all[i]->Code;
            _pp->Save();
        }

        System::Void OnSound(System::Object^ /*s*/, System::EventArgs^ /*e*/)
        {
            SoundService::Enabled = _soundCheck->Checked;
        }

        System::Void OnBack(System::Object^ /*s*/, System::EventArgs^ /*e*/)
        {
            _pp->Save();
            Close();
        }
    };
}
