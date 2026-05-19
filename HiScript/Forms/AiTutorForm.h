#pragma once
// =============================================================
// Hi Script! — форма AI Tutor (виртуальный наставник).
// Текстовый чат с моделью (через AiTutorService). Поддерживает
// офлайн-режим с шаблонными ответами, если ключ не настроен.
// =============================================================

#include "../Theme.h"
#include "../AppIcon.h"
#include "../Localization/LocalizationManager.h"
#include "../Services/AiTutorService.h"
#include "../Controls/NeonButton.h"

namespace HiScript {

    using namespace System;
    using namespace System::Drawing;
    using namespace System::Drawing::Drawing2D;
    using namespace System::Windows::Forms;
    using namespace System::Collections::Generic;

    public ref class AiTutorForm : public Form {
    public:
        AiTutorForm() { InitializeComponent();
            AppIcon::ApplyToForm(this); _history = gcnew List<AiMessage^>(); _languageId = "python"; }

        AiTutorForm(String^ languageId, String^ lessonId) {
            InitializeComponent();
            _history = gcnew List<AiMessage^>();
            _languageId = languageId == nullptr ? "python" : languageId;
            _lessonId = lessonId == nullptr ? "" : lessonId;
            BackColor = Theme::Background;
            ForeColor = Theme::TextPrimary;
            Text = LocalizationManager::T("ai_tutor_title");
            AppendMessage(AiRole::Assistant,
                LocalizationManager::T("ai_tutor_greeting"));
        }

    protected:
        ~AiTutorForm() { if (components) delete components; }

    private:
        System::ComponentModel::IContainer^ components;
        TextBox^      _txtChat;
        TextBox^      _txtInput;
        NeonButton^   _btnSend;
        NeonButton^   _btnClear;
        NeonButton^   _btnClose;
        Label^        _lblTitle;
        List<AiMessage^>^ _history;
        String^       _languageId;
        String^       _lessonId;

        void AppendMessage(AiRole role, String^ content) {
            AiMessage^ m = gcnew AiMessage();
            m->Role = role;
            m->Content = content;
            m->CreatedAt = DateTime::Now;
            _history->Add(m);
            String^ prefix = role == AiRole::User ? L"👤 Вы: " :
                              (role == AiRole::Assistant ? L"🤖 AI: " : L"📜 Сис: ");
            _txtChat->AppendText(prefix + content + Environment::NewLine + Environment::NewLine);
        }

#pragma region Designer
        void InitializeComponent() {
            this->components = gcnew System::ComponentModel::Container();
            this->_lblTitle = gcnew Label();
            this->_txtChat  = gcnew TextBox();
            this->_txtInput = gcnew TextBox();
            this->_btnSend  = gcnew NeonButton();
            this->_btnClear = gcnew NeonButton();
            this->_btnClose = gcnew NeonButton();
            this->SuspendLayout();
            //
            // _lblTitle
            //
            this->_lblTitle->Text = L"🤖 AI Tutor";
            this->_lblTitle->Font = gcnew System::Drawing::Font(L"Segoe UI", 18, FontStyle::Bold);
            this->_lblTitle->ForeColor = System::Drawing::Color::FromArgb(0, 255, 178);
            this->_lblTitle->Location = System::Drawing::Point(20, 16);
            this->_lblTitle->Size = System::Drawing::Size(800, 40);
            this->_lblTitle->TextAlign = ContentAlignment::MiddleCenter;
            //
            // _txtChat
            //
            this->_txtChat->Multiline = true;
            this->_txtChat->ReadOnly  = true;
            this->_txtChat->ScrollBars = ScrollBars::Vertical;
            this->_txtChat->BackColor = System::Drawing::Color::FromArgb(15, 22, 38);
            this->_txtChat->ForeColor = System::Drawing::Color::FromArgb(232, 244, 253);
            this->_txtChat->BorderStyle = BorderStyle::FixedSingle;
            this->_txtChat->Font = gcnew System::Drawing::Font(L"Consolas", 11);
            this->_txtChat->Location = System::Drawing::Point(20, 70);
            this->_txtChat->Size = System::Drawing::Size(800, 400);
            //
            // _txtInput
            //
            this->_txtInput->BackColor = System::Drawing::Color::FromArgb(20, 28, 46);
            this->_txtInput->ForeColor = System::Drawing::Color::FromArgb(232, 244, 253);
            this->_txtInput->BorderStyle = BorderStyle::FixedSingle;
            this->_txtInput->Font = gcnew System::Drawing::Font(L"Segoe UI", 12);
            this->_txtInput->Location = System::Drawing::Point(20, 484);
            this->_txtInput->Size = System::Drawing::Size(560, 32);
            this->_txtInput->KeyDown += gcnew KeyEventHandler(this, &AiTutorForm::OnInputKeyDown);
            //
            // _btnSend
            //
            this->_btnSend->Text = L"Отправить";
            this->_btnSend->Glyph = L"➤";
            this->_btnSend->GlowColor = System::Drawing::Color::FromArgb(0, 255, 178);
            this->_btnSend->Location = System::Drawing::Point(596, 480);
            this->_btnSend->Size = System::Drawing::Size(140, 40);
            this->_btnSend->Click += gcnew EventHandler(this, &AiTutorForm::OnSend);
            //
            // _btnClear
            //
            this->_btnClear->Text = L"Очистить";
            this->_btnClear->Glyph = L"♻";
            this->_btnClear->GlowColor = System::Drawing::Color::FromArgb(86, 156, 214);
            this->_btnClear->Location = System::Drawing::Point(596, 530);
            this->_btnClear->Size = System::Drawing::Size(140, 36);
            this->_btnClear->Click += gcnew EventHandler(this, &AiTutorForm::OnClear);
            //
            // _btnClose
            //
            this->_btnClose->Text = L"Закрыть";
            this->_btnClose->Glyph = L"✕";
            this->_btnClose->GlowColor = System::Drawing::Color::FromArgb(255, 45, 120);
            this->_btnClose->Location = System::Drawing::Point(20, 530);
            this->_btnClose->Size = System::Drawing::Size(140, 36);
            this->_btnClose->Click += gcnew EventHandler(this, &AiTutorForm::OnCloseClick);
            //
            // AiTutorForm
            //
            this->BackColor = System::Drawing::Color::FromArgb(10, 14, 26);
            this->ClientSize = System::Drawing::Size(840, 580);
            this->Controls->Add(this->_btnClose);
            this->Controls->Add(this->_btnClear);
            this->Controls->Add(this->_btnSend);
            this->Controls->Add(this->_txtInput);
            this->Controls->Add(this->_txtChat);
            this->Controls->Add(this->_lblTitle);
            this->Name = L"AiTutorForm";
            this->StartPosition = FormStartPosition::CenterParent;
            this->WindowState = FormWindowState::Maximized;
            this->Text = L"AI Tutor";
            this->ResumeLayout(false);
            this->PerformLayout();
        }
#pragma endregion

        void OnInputKeyDown(Object^ /*s*/, KeyEventArgs^ e) {
            if (e->KeyCode == Keys::Enter && !e->Shift) {
                e->Handled = true;
                e->SuppressKeyPress = true;
                OnSend(nullptr, EventArgs::Empty);
            }
        }

        void OnSend(Object^ /*s*/, EventArgs^ /*e*/) {
            String^ text = _txtInput->Text == nullptr ? "" : _txtInput->Text->Trim();
            if (String::IsNullOrEmpty(text)) return;
            AppendMessage(AiRole::User, text);
            _txtInput->Clear();
            _btnSend->Enabled = false;
            try {
                AiMessage^ resp = AiTutorService::Ask(_history, text, _languageId, _lessonId);
                AppendMessage(AiRole::Assistant, resp->Content);
            } catch (Exception^ ex) {
                AppendMessage(AiRole::Assistant, L"⚠ " + ex->Message);
            }
            _btnSend->Enabled = true;
            _txtInput->Focus();
        }

        void OnClear(Object^ /*s*/, EventArgs^ /*e*/) {
            _history->Clear();
            _txtChat->Clear();
            AppendMessage(AiRole::Assistant,
                LocalizationManager::T("ai_tutor_greeting"));
        }

        void OnCloseClick(Object^ /*s*/, EventArgs^ /*e*/) { Close(); }
    };
}
