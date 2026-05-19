#pragma once
// =============================================================
// Hi Script! — форма входа в облачный аккаунт.
// Email/Password или Anonymous. Использует AuthService.
// Google/GitHub OAuth — отложены до Phase 2 (требуют WebView2).
// =============================================================

#include "../Theme.h"
#include "../AppIcon.h"
#include "../Localization/LocalizationManager.h"
#include "../Services/AuthService.h"
#include "../Controls/NeonButton.h"

namespace HiScript {

    using namespace System;
    using namespace System::Drawing;
    using namespace System::Windows::Forms;

    public ref class LoginForm : public Form {
    public:
        LoginForm() {
            InitializeComponent();
            AppIcon::ApplyToForm(this);
            BackColor = Theme::Background;
            ForeColor = Theme::TextPrimary;
            Text = LocalizationManager::T("login_title");
        }

        property CloudUser^ Result;

    protected:
        ~LoginForm() { if (components) delete components; }

    private:
        System::ComponentModel::IContainer^ components;
        Label^      _lblTitle;
        Label^      _lblEmail;
        Label^      _lblPassword;
        TextBox^    _txtEmail;
        TextBox^    _txtPassword;
        NeonButton^ _btnSignIn;
        NeonButton^ _btnSignUp;
        NeonButton^ _btnAnonymous;
        NeonButton^ _btnCancel;
        Label^      _lblStatus;

#pragma region Designer
        void InitializeComponent() {
            this->components = gcnew System::ComponentModel::Container();
            this->_lblTitle    = gcnew Label();
            this->_lblEmail    = gcnew Label();
            this->_lblPassword = gcnew Label();
            this->_txtEmail    = gcnew TextBox();
            this->_txtPassword = gcnew TextBox();
            this->_btnSignIn   = gcnew NeonButton();
            this->_btnSignUp   = gcnew NeonButton();
            this->_btnAnonymous = gcnew NeonButton();
            this->_btnCancel   = gcnew NeonButton();
            this->_lblStatus   = gcnew Label();
            this->SuspendLayout();
            //
            // _lblTitle
            //
            this->_lblTitle->Text = L"☁ Облачный аккаунт";
            this->_lblTitle->Font = gcnew System::Drawing::Font(L"Segoe UI", 20, FontStyle::Bold);
            this->_lblTitle->ForeColor = System::Drawing::Color::FromArgb(0, 255, 178);
            this->_lblTitle->Location = System::Drawing::Point(20, 20);
            this->_lblTitle->Size = System::Drawing::Size(440, 40);
            this->_lblTitle->TextAlign = ContentAlignment::MiddleCenter;
            //
            // _lblEmail
            //
            this->_lblEmail->Text = L"Email:";
            this->_lblEmail->Font = gcnew System::Drawing::Font(L"Segoe UI", 11);
            this->_lblEmail->Location = System::Drawing::Point(40, 80);
            this->_lblEmail->Size = System::Drawing::Size(80, 24);
            this->_lblEmail->TextAlign = ContentAlignment::MiddleLeft;
            //
            // _txtEmail
            //
            this->_txtEmail->BackColor = System::Drawing::Color::FromArgb(20, 28, 46);
            this->_txtEmail->ForeColor = System::Drawing::Color::FromArgb(232, 244, 253);
            this->_txtEmail->BorderStyle = BorderStyle::FixedSingle;
            this->_txtEmail->Font = gcnew System::Drawing::Font(L"Segoe UI", 11);
            this->_txtEmail->Location = System::Drawing::Point(130, 80);
            this->_txtEmail->Size = System::Drawing::Size(310, 28);
            //
            // _lblPassword
            //
            this->_lblPassword->Text = L"Пароль:";
            this->_lblPassword->Font = gcnew System::Drawing::Font(L"Segoe UI", 11);
            this->_lblPassword->Location = System::Drawing::Point(40, 120);
            this->_lblPassword->Size = System::Drawing::Size(80, 24);
            this->_lblPassword->TextAlign = ContentAlignment::MiddleLeft;
            //
            // _txtPassword
            //
            this->_txtPassword->BackColor = System::Drawing::Color::FromArgb(20, 28, 46);
            this->_txtPassword->ForeColor = System::Drawing::Color::FromArgb(232, 244, 253);
            this->_txtPassword->BorderStyle = BorderStyle::FixedSingle;
            this->_txtPassword->UseSystemPasswordChar = true;
            this->_txtPassword->Font = gcnew System::Drawing::Font(L"Segoe UI", 11);
            this->_txtPassword->Location = System::Drawing::Point(130, 120);
            this->_txtPassword->Size = System::Drawing::Size(310, 28);
            //
            // _btnSignIn
            //
            this->_btnSignIn->Text = L"Войти";
            this->_btnSignIn->Glyph = L"🔓";
            this->_btnSignIn->GlowColor = System::Drawing::Color::FromArgb(0, 255, 178);
            this->_btnSignIn->Location = System::Drawing::Point(40, 170);
            this->_btnSignIn->Size = System::Drawing::Size(190, 50);
            this->_btnSignIn->Click += gcnew EventHandler(this, &LoginForm::OnSignIn);
            //
            // _btnSignUp
            //
            this->_btnSignUp->Text = L"Регистрация";
            this->_btnSignUp->Glyph = L"➕";
            this->_btnSignUp->GlowColor = System::Drawing::Color::FromArgb(86, 156, 214);
            this->_btnSignUp->Location = System::Drawing::Point(250, 170);
            this->_btnSignUp->Size = System::Drawing::Size(190, 50);
            this->_btnSignUp->Click += gcnew EventHandler(this, &LoginForm::OnSignUp);
            //
            // _btnAnonymous
            //
            this->_btnAnonymous->Text = L"Гостевой режим";
            this->_btnAnonymous->Glyph = L"👤";
            this->_btnAnonymous->GlowColor = System::Drawing::Color::FromArgb(197, 134, 192);
            this->_btnAnonymous->Location = System::Drawing::Point(40, 230);
            this->_btnAnonymous->Size = System::Drawing::Size(400, 44);
            this->_btnAnonymous->Click += gcnew EventHandler(this, &LoginForm::OnAnonymous);
            //
            // _btnCancel
            //
            this->_btnCancel->Text = L"Отмена";
            this->_btnCancel->Glyph = L"✕";
            this->_btnCancel->GlowColor = System::Drawing::Color::FromArgb(255, 45, 120);
            this->_btnCancel->Location = System::Drawing::Point(40, 284);
            this->_btnCancel->Size = System::Drawing::Size(400, 40);
            this->_btnCancel->Click += gcnew EventHandler(this, &LoginForm::OnCancel);
            //
            // _lblStatus
            //
            this->_lblStatus->Font = gcnew System::Drawing::Font(L"Segoe UI", 10, FontStyle::Italic);
            this->_lblStatus->ForeColor = System::Drawing::Color::FromArgb(255, 215, 0);
            this->_lblStatus->Location = System::Drawing::Point(40, 334);
            this->_lblStatus->Size = System::Drawing::Size(400, 32);
            this->_lblStatus->TextAlign = ContentAlignment::MiddleCenter;
            //
            // LoginForm
            //
            this->BackColor = System::Drawing::Color::FromArgb(10, 14, 26);
            this->ClientSize = System::Drawing::Size(480, 380);
            this->Controls->Add(this->_lblStatus);
            this->Controls->Add(this->_btnCancel);
            this->Controls->Add(this->_btnAnonymous);
            this->Controls->Add(this->_btnSignUp);
            this->Controls->Add(this->_btnSignIn);
            this->Controls->Add(this->_txtPassword);
            this->Controls->Add(this->_lblPassword);
            this->Controls->Add(this->_txtEmail);
            this->Controls->Add(this->_lblEmail);
            this->Controls->Add(this->_lblTitle);
            this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::Sizable;
            this->MaximizeBox = true;
            this->MinimizeBox = false;
            this->Name = L"LoginForm";
            this->StartPosition = FormStartPosition::CenterParent;
            this->WindowState = FormWindowState::Maximized;
            this->Text = L"Hi Script! — Login";
            this->ResumeLayout(false);
            this->PerformLayout();
        }
#pragma endregion

        void SetStatus(String^ msg, bool ok) {
            _lblStatus->ForeColor = ok ? Theme::AccentPrimary : Theme::AccentDanger;
            _lblStatus->Text = msg == nullptr ? "" : msg;
        }

        void OnSignIn(Object^ /*s*/, EventArgs^ /*e*/) {
            String^ email = _txtEmail->Text;
            String^ pwd   = _txtPassword->Text;
            if (String::IsNullOrEmpty(email) || String::IsNullOrEmpty(pwd)) {
                SetStatus(L"Введите email и пароль.", false);
                return;
            }
            SetStatus(L"Подключение...", true);
            try {
                Threading::Tasks::Task<AuthResult^>^ t = AuthService::SignInEmailAsync(email, pwd);
                t->Wait();
                AuthResult^ r = t->Result;
                if (r->Success) {
                    Result = r->User;
                    DialogResult = System::Windows::Forms::DialogResult::OK;
                    Close();
                } else {
                    SetStatus(L"Ошибка: " + r->ErrorMessage, false);
                }
            } catch (Exception^ ex) {
                SetStatus(L"Сбой: " + ex->Message, false);
            }
        }

        void OnSignUp(Object^ /*s*/, EventArgs^ /*e*/) {
            String^ email = _txtEmail->Text;
            String^ pwd   = _txtPassword->Text;
            if (String::IsNullOrEmpty(email) || String::IsNullOrEmpty(pwd)) {
                SetStatus(L"Введите email и пароль.", false);
                return;
            }
            if (pwd->Length < 6) {
                SetStatus(L"Пароль должен быть не менее 6 символов.", false);
                return;
            }
            SetStatus(L"Регистрация...", true);
            try {
                Threading::Tasks::Task<AuthResult^>^ t =
                    AuthService::SignUpEmailAsync(email, pwd, email);
                t->Wait();
                AuthResult^ r = t->Result;
                if (r->Success) {
                    Result = r->User;
                    DialogResult = System::Windows::Forms::DialogResult::OK;
                    Close();
                } else {
                    SetStatus(L"Ошибка: " + r->ErrorMessage, false);
                }
            } catch (Exception^ ex) {
                SetStatus(L"Сбой: " + ex->Message, false);
            }
        }

        void OnAnonymous(Object^ /*s*/, EventArgs^ /*e*/) {
            SetStatus(L"Анонимный вход...", true);
            try {
                Threading::Tasks::Task<AuthResult^>^ t = AuthService::SignInAnonymousAsync();
                t->Wait();
                AuthResult^ r = t->Result;
                if (r->Success) {
                    Result = r->User;
                    DialogResult = System::Windows::Forms::DialogResult::OK;
                    Close();
                } else {
                    SetStatus(L"Ошибка: " + r->ErrorMessage, false);
                }
            } catch (Exception^ ex) {
                SetStatus(L"Сбой: " + ex->Message, false);
            }
        }

        void OnCancel(Object^ /*s*/, EventArgs^ /*e*/) {
            DialogResult = System::Windows::Forms::DialogResult::Cancel;
            Close();
        }
    };
}
