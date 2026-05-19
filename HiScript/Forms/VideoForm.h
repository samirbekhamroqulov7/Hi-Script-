#pragma once
// =============================================================
// Hi Script! — YouTube видеоплеер.
// Открывает видео в системном браузере (надёжный способ).
// =============================================================

#include "../Services/YouTubeService.h"
#include "../Controls/NeonButton.h"
#include "../Theme.h"
#include "../AppIcon.h"
#include "../Localization/LocalizationManager.h"

namespace HiScript {

    using namespace System;
    using namespace System::Drawing;
    using namespace System::Windows::Forms;

    public ref class VideoForm : public System::Windows::Forms::Form
    {
    public:
        VideoForm(void) { InitializeComponent(); AppIcon::ApplyToForm(this); }

        VideoForm(String^ videoId, String^ title)
        {
            _videoId = videoId;
            _videoTitle = String::IsNullOrEmpty(title) ? "YouTube" : title;
            InitializeComponent();
            BackColor = Theme::Background;
            ForeColor = Theme::TextPrimary;
            Text = Theme::AppName + L" — " + _videoTitle;
            _lblTitle->Text = L"▶  " + _videoTitle;
            _btnClose->Text = LocalizationManager::T("button_close");
            _btnOpen->Text = LocalizationManager::T("button_open_external");

            // Сразу открываем видео в браузере
            OpenInBrowser();
            LocalizationManager::ApplyTo(this);
        }

    protected:
        ~VideoForm() { if (components) delete components; }

    private:
        String^ _videoId;
        String^ _videoTitle;
        System::ComponentModel::IContainer^ components;
        Label^ _lblTitle;
        Label^ _lblInfo;
        NeonButton^ _btnOpen;
        NeonButton^ _btnClose;

        void OpenInBrowser()
        {
            if (String::IsNullOrEmpty(_videoId)) return;
            try {
                auto psi = gcnew System::Diagnostics::ProcessStartInfo(
                    "https://www.youtube.com/watch?v=" + _videoId);
                psi->UseShellExecute = true;
                System::Diagnostics::Process::Start(psi);
                _lblInfo->Text = L"✓ Видео открыто в браузере.\nВернитесь сюда после просмотра.";
            }
            catch (Exception^) {
                _lblInfo->Text = L"Не удалось открыть браузер.\nСкопируйте ссылку: youtube.com/watch?v=" + _videoId;
            }
        }

#pragma region Windows Form Designer generated code
        void InitializeComponent(void)
        {
            this->components = (gcnew System::ComponentModel::Container());
            this->_lblTitle = (gcnew Label());
            this->_lblInfo = (gcnew Label());
            this->_btnOpen = (gcnew NeonButton());
            this->_btnClose = (gcnew NeonButton());
            this->SuspendLayout();

            // _lblTitle
            this->_lblTitle->AutoSize = false;
            this->_lblTitle->Dock = DockStyle::Top;
            this->_lblTitle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 18, FontStyle::Bold));
            this->_lblTitle->ForeColor = Color::FromArgb(0, 255, 178);
            this->_lblTitle->Height = 80;
            this->_lblTitle->Padding = System::Windows::Forms::Padding(40, 30, 40, 0);
            this->_lblTitle->Text = L"YouTube";
            this->_lblTitle->TextAlign = ContentAlignment::MiddleCenter;

            // _lblInfo
            this->_lblInfo->AutoSize = false;
            this->_lblInfo->Dock = DockStyle::Fill;
            this->_lblInfo->Font = (gcnew System::Drawing::Font(L"Segoe UI", 14));
            this->_lblInfo->ForeColor = Color::FromArgb(180, 200, 220);
            this->_lblInfo->Text = L"Открываем видео...";
            this->_lblInfo->TextAlign = ContentAlignment::MiddleCenter;

            // Bottom panel
            Panel^ bottom = gcnew Panel();
            bottom->Dock = DockStyle::Bottom;
            bottom->Height = 80;
            bottom->Padding = System::Windows::Forms::Padding(40, 15, 40, 15);

            // _btnOpen
            this->_btnOpen->Dock = DockStyle::Left;
            this->_btnOpen->GlowColor = Color::FromArgb(0, 255, 178);
            this->_btnOpen->Glyph = L"▶";
            this->_btnOpen->Size = System::Drawing::Size(280, 50);
            this->_btnOpen->Text = L"Открыть в браузере";
            this->_btnOpen->Click += gcnew EventHandler(this, &VideoForm::OnOpen);

            // _btnClose
            this->_btnClose->Dock = DockStyle::Right;
            this->_btnClose->GlowColor = Color::FromArgb(255, 45, 120);
            this->_btnClose->Glyph = L"✕";
            this->_btnClose->Size = System::Drawing::Size(200, 50);
            this->_btnClose->Text = L"Закрыть";
            this->_btnClose->Click += gcnew EventHandler(this, &VideoForm::OnClose);

            bottom->Controls->Add(this->_btnOpen);
            bottom->Controls->Add(this->_btnClose);

            // Form
            this->BackColor = Color::FromArgb(10, 14, 26);
            this->ForeColor = Color::FromArgb(232, 244, 253);
            this->ClientSize = System::Drawing::Size(600, 300);
            this->StartPosition = FormStartPosition::CenterParent;
            this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
            this->MaximizeBox = false;
            this->MinimizeBox = false;
            this->Text = L"Hi Script! — Video";
            this->Controls->Add(this->_lblInfo);
            this->Controls->Add(bottom);
            this->Controls->Add(this->_lblTitle);
            this->ResumeLayout(false);
        }
#pragma endregion

        void OnOpen(Object^ s, EventArgs^ e) { OpenInBrowser(); }
        void OnClose(Object^ s, EventArgs^ e) { Close(); }
    };
}
