#pragma once
// =============================================================
// Hi Script! — редактирование профиля игрока (никнейм + аватар).
// Совместима с WinForms-дизайнером Visual Studio 2022.
// Открывается из MainMenuForm.
// =============================================================

#include "../Controls/AvatarSelector.h"
#include "../Controls/NeonButton.h"
#include "../Data/PlayerProgress.h"
#include "../Data/DatabaseManager.h"
#include "../Theme.h"
#include "../Localization/LocalizationManager.h"

namespace HiScript {

    using namespace System;
    using namespace System::ComponentModel;
    using namespace System::Drawing;
    using namespace System::Windows::Forms;

    public ref class EditProfileForm : public System::Windows::Forms::Form
    {
    public:
        EditProfileForm(void) { InitializeComponent();
            AppIcon::ApplyToForm(this); }

        EditProfileForm(PlayerProgress^ pp)
        {
            _pp = pp;
            _originalName = pp != nullptr && pp->Hero != nullptr ? pp->Hero->Name : "";
            InitializeComponent();
            BackColor = Theme::Background;
            ForeColor = Theme::TextPrimary;

            if (_pp != nullptr && _pp->Hero != nullptr) {
                _nameInput->Text = _pp->Hero->Name;
                _avatar->CustomImagePath = _pp->Hero->AvatarPath == nullptr ? "" : _pp->Hero->AvatarPath;
                int idx = _pp->Hero->AvatarId;
                if (!String::IsNullOrEmpty(_pp->Hero->AvatarPath)) idx = 8;
                _avatar->SelectedIndex = idx;
            }

            ApplyTexts();
            LocalizationManager::RegisterForm(this, gcnew System::Action(this, &EditProfileForm::ApplyTexts));
            LocalizationManager::ApplyTo(this);
        }

    protected:
        ~EditProfileForm()
        {
            LocalizationManager::UnregisterForm(this);
            if (components) delete components;
        }

    private:
        PlayerProgress^ _pp;
        String^         _originalName;

        System::ComponentModel::IContainer^ components;
        System::Windows::Forms::Label^      _title;
        System::Windows::Forms::Label^      _hint;
        System::Windows::Forms::Label^      _lblName;
        System::Windows::Forms::TextBox^    _nameInput;
        System::Windows::Forms::Label^      _lblAvatar;
        HiScript::AvatarSelector^           _avatar;
        System::Windows::Forms::Label^      _error;
        HiScript::NeonButton^               _btnSave;
        HiScript::NeonButton^               _btnCancel;

        void ApplyTexts()
        {
            Text = Theme::AppName + " — " + LocalizationManager::T("edit_profile_title");
            _title->Text   = LocalizationManager::T("edit_profile_title");
            _hint->Text    = LocalizationManager::T("edit_profile_hint");
            _lblName->Text = LocalizationManager::T("profile_name");
            _lblAvatar->Text = LocalizationManager::T("profile_avatar");
            _btnSave->Text = LocalizationManager::T("button_save");
            _btnCancel->Text = LocalizationManager::T("button_cancel");
        }

#pragma region Designer
        void InitializeComponent(void)
        {
            this->components = (gcnew System::ComponentModel::Container());
            this->_title    = (gcnew System::Windows::Forms::Label());
            this->_hint     = (gcnew System::Windows::Forms::Label());
            this->_lblName  = (gcnew System::Windows::Forms::Label());
            this->_nameInput = (gcnew System::Windows::Forms::TextBox());
            this->_lblAvatar = (gcnew System::Windows::Forms::Label());
            this->_avatar    = (gcnew HiScript::AvatarSelector());
            this->_error     = (gcnew System::Windows::Forms::Label());
            this->_btnSave   = (gcnew HiScript::NeonButton());
            this->_btnCancel = (gcnew HiScript::NeonButton());
            this->SuspendLayout();
            //
            // _title
            //
            this->_title->AutoSize = true;
            this->_title->Font = (gcnew System::Drawing::Font(L"Segoe UI", 22, FontStyle::Bold));
            this->_title->ForeColor = Theme::AccentPrimary;
            this->_title->Location = System::Drawing::Point(32, 24);
            this->_title->Text = L"Изменить профиль";
            //
            // _hint
            //
            this->_hint->AutoSize = false;
            this->_hint->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10));
            this->_hint->ForeColor = Theme::TextSecondary;
            this->_hint->Location = System::Drawing::Point(32, 70);
            this->_hint->Size = System::Drawing::Size(560, 36);
            this->_hint->Text = L"Никнейм должен быть уникальным. Можно загрузить свою картинку аватара.";
            //
            // _lblName
            //
            this->_lblName->AutoSize = true;
            this->_lblName->Font = (gcnew System::Drawing::Font(L"Segoe UI", 11, FontStyle::Bold));
            this->_lblName->Location = System::Drawing::Point(32, 120);
            this->_lblName->Text = L"Никнейм";
            //
            // _nameInput
            //
            this->_nameInput->Font = (gcnew System::Drawing::Font(L"Segoe UI", 12));
            this->_nameInput->Location = System::Drawing::Point(32, 148);
            this->_nameInput->Size = System::Drawing::Size(420, 28);
            this->_nameInput->MaxLength = 32;
            //
            // _lblAvatar
            //
            this->_lblAvatar->AutoSize = true;
            this->_lblAvatar->Font = (gcnew System::Drawing::Font(L"Segoe UI", 11, FontStyle::Bold));
            this->_lblAvatar->Location = System::Drawing::Point(32, 196);
            this->_lblAvatar->Text = L"Аватар";
            //
            // _avatar
            //
            this->_avatar->Location = System::Drawing::Point(32, 224);
            //
            // _error
            //
            this->_error->AutoSize = false;
            this->_error->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, FontStyle::Bold));
            this->_error->ForeColor = Color::FromArgb(255, 90, 110);
            this->_error->Location = System::Drawing::Point(32, 320);
            this->_error->Size = System::Drawing::Size(560, 24);
            this->_error->Text = L"";
            //
            // _btnSave
            //
            this->_btnSave->Location = System::Drawing::Point(32, 360);
            this->_btnSave->Size = System::Drawing::Size(220, 56);
            this->_btnSave->Text = L"Сохранить";
            this->_btnSave->Glyph = L"💾";
            this->_btnSave->Click += gcnew System::EventHandler(this, &EditProfileForm::OnSave);
            //
            // _btnCancel
            //
            this->_btnCancel->Location = System::Drawing::Point(280, 360);
            this->_btnCancel->Size = System::Drawing::Size(220, 56);
            this->_btnCancel->Text = L"Отмена";
            this->_btnCancel->Glyph = L"✖";
            this->_btnCancel->Click += gcnew System::EventHandler(this, &EditProfileForm::OnCancel);
            //
            // EditProfileForm
            //
            this->AutoScaleDimensions = System::Drawing::SizeF(7, 15);
            this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
            this->ClientSize = System::Drawing::Size(640, 440);
            this->Controls->Add(this->_title);
            this->Controls->Add(this->_hint);
            this->Controls->Add(this->_lblName);
            this->Controls->Add(this->_nameInput);
            this->Controls->Add(this->_lblAvatar);
            this->Controls->Add(this->_avatar);
            this->Controls->Add(this->_error);
            this->Controls->Add(this->_btnSave);
            this->Controls->Add(this->_btnCancel);
            this->StartPosition = FormStartPosition::CenterParent;
            this->WindowState = FormWindowState::Maximized;
            this->Text = L"Hi Script!";
            this->ResumeLayout(false);
            this->PerformLayout();
        }
#pragma endregion

        System::Void OnSave(System::Object^ /*s*/, System::EventArgs^ /*e*/)
        {
            if (_pp == nullptr || _pp->Hero == nullptr) {
                Close();
                return;
            }

            String^ newName = _nameInput->Text == nullptr ? "" : _nameInput->Text->Trim();
            String^ errorKey = "";
            if (!DatabaseManager::Instance->IsValidNickname(newName, errorKey)) {
                _error->Text = LocalizationManager::T(errorKey);
                return;
            }

            // Если никнейм изменился — проверяем уникальность и переименовываем
            // файлы / leaderboard.
            if (!String::Equals(newName, _originalName, StringComparison::Ordinal)) {
                if (DatabaseManager::Instance->IsNicknameTaken(newName, _originalName)) {
                    _error->Text = LocalizationManager::T("nickname_taken");
                    return;
                }
                if (!String::IsNullOrEmpty(_originalName)) {
                    if (!DatabaseManager::Instance->RenamePlayer(_originalName, newName)) {
                        _error->Text = LocalizationManager::T("nickname_rename_failed");
                        return;
                    }
                }
                _pp->Hero->Name = newName;
            }

            // Аватар
            int idx = _avatar->SelectedIndex;
            if (idx == 8) {
                _pp->Hero->AvatarPath = _avatar->CustomImagePath;
                _pp->Hero->AvatarId = 8;
            } else {
                _pp->Hero->AvatarPath = "";
                _pp->Hero->AvatarId = idx;
            }

            try {
                _pp->Save();
            } catch (Exception^ ex) {
                _error->Text = LocalizationManager::T("save_failed") + ": " + ex->Message;
                return;
            }

            DialogResult = ::System::Windows::Forms::DialogResult::OK;
            Close();
        }

        System::Void OnCancel(System::Object^ /*s*/, System::EventArgs^ /*e*/)
        {
            DialogResult = ::System::Windows::Forms::DialogResult::Cancel;
            Close();
        }
    };
}
