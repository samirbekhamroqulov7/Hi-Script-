#pragma once
// =============================================================
// Hi Script! — встроенный YouTube-плеер через WebBrowser.
// Совместима с WinForms-дизайнером Visual Studio 2022.
// Разработчик: Hamroqulov Samirbek
// =============================================================

#include "../Controls/NeonButton.h"
#include "../Services/YouTubeService.h"
#include "../Theme.h"
#include "../Localization/LocalizationManager.h"

namespace HiScript {

    using namespace System;
    using namespace System::ComponentModel;
    using namespace System::Collections;
    using namespace System::Diagnostics;
    using namespace System::Drawing;
    using namespace System::Windows::Forms;

    /// <summary>
    /// Сводка для VideoForm
    /// </summary>
    public ref class VideoForm : public System::Windows::Forms::Form
    {
    public:
        // Конструктор для WinForms-дизайнера Visual Studio (в runtime не используется).
        VideoForm(void)
        {
            InitializeComponent();
        }

        VideoForm(String^ videoId, String^ title)
        {
            _videoId = videoId;
            _videoTitle = String::IsNullOrEmpty(title) ? "YouTube" : title;
            InitializeComponent();
            BackColor = Theme::Background;
            ForeColor = Theme::TextPrimary;
            Text = Theme::AppName + " — " + _videoTitle;
            _title->Text = _videoTitle;
            _btnClose->Text = LocalizationManager::T("button_close");
            _btnExternal->Text = LocalizationManager::T("button_open_external");
            _browser->DocumentText = YouTubeService::BuildEmbedHtml(_videoId, _videoTitle);
            LocalizationManager::ApplyTo(this);
        }

    protected:
        ~VideoForm()
        {
            if (components)
            {
                delete components;
            }
        }

    private:
        String^ _videoId;
        String^ _videoTitle;

        System::ComponentModel::IContainer^ components;
        System::Windows::Forms::Label^      _title;
        System::Windows::Forms::WebBrowser^ _browser;
        HiScript::NeonButton^               _btnClose;
        HiScript::NeonButton^               _btnExternal;

#pragma region Windows Form Designer generated code
        void InitializeComponent(void)
        {
            this->components = (gcnew System::ComponentModel::Container());
            this->_title = (gcnew System::Windows::Forms::Label());
            this->_browser = (gcnew System::Windows::Forms::WebBrowser());
            this->_btnClose = (gcnew HiScript::NeonButton());
            this->_btnExternal = (gcnew HiScript::NeonButton());
            this->SuspendLayout();
            //
            // _title
            //
            this->_title->AutoSize = true;
            this->_title->Font = (gcnew System::Drawing::Font(L"Segoe UI", 14, System::Drawing::FontStyle::Bold));
            this->_title->ForeColor = System::Drawing::Color::FromArgb(255, 45, 120);
            this->_title->Location = System::Drawing::Point(24, 16);
            this->_title->Name = L"_title";
            this->_title->Size = System::Drawing::Size(180, 25);
            this->_title->TabIndex = 0;
            this->_title->Text = L"YouTube";
            //
            // _browser
            //
            this->_browser->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top
                | System::Windows::Forms::AnchorStyles::Bottom)
                | System::Windows::Forms::AnchorStyles::Left)
                | System::Windows::Forms::AnchorStyles::Right);
            this->_browser->IsWebBrowserContextMenuEnabled = false;
            this->_browser->Location = System::Drawing::Point(24, 56);
            this->_browser->MinimumSize = System::Drawing::Size(20, 20);
            this->_browser->Name = L"_browser";
            this->_browser->ScriptErrorsSuppressed = true;
            this->_browser->Size = System::Drawing::Size(912, 480);
            this->_browser->TabIndex = 1;
            this->_browser->WebBrowserShortcutsEnabled = false;
            //
            // _btnClose
            //
            this->_btnClose->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom
                | System::Windows::Forms::AnchorStyles::Right));
            this->_btnClose->GlowColor = System::Drawing::Color::FromArgb(255, 45, 120);
            this->_btnClose->Glyph = L"✕";
            this->_btnClose->Location = System::Drawing::Point(736, 552);
            this->_btnClose->Name = L"_btnClose";
            this->_btnClose->Size = System::Drawing::Size(200, 48);
            this->_btnClose->TabIndex = 2;
            this->_btnClose->Tag = L"close";
            this->_btnClose->Text = L"Закрыть";
            this->_btnClose->Click += gcnew System::EventHandler(this, &VideoForm::OnExternal);
            //
            // _btnExternal
            //
            this->_btnExternal->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom
                | System::Windows::Forms::AnchorStyles::Left));
            this->_btnExternal->GlowColor = System::Drawing::Color::FromArgb(86, 156, 214);
            this->_btnExternal->Glyph = L"↗";
            this->_btnExternal->Location = System::Drawing::Point(24, 552);
            this->_btnExternal->Name = L"_btnExternal";
            this->_btnExternal->Size = System::Drawing::Size(240, 48);
            this->_btnExternal->TabIndex = 3;
            this->_btnExternal->Tag = L"external";
            this->_btnExternal->Text = L"Открыть в браузере";
            this->_btnExternal->Click += gcnew System::EventHandler(this, &VideoForm::OnExternal);
            //
            // VideoForm
            //
            this->AutoScaleDimensions = System::Drawing::SizeF(7, 15);
            this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
            this->BackColor = System::Drawing::Color::FromArgb(10, 14, 26);
            this->ClientSize = System::Drawing::Size(960, 620);
            this->Controls->Add(this->_btnExternal);
            this->Controls->Add(this->_btnClose);
            this->Controls->Add(this->_browser);
            this->Controls->Add(this->_title);
            this->ForeColor = System::Drawing::Color::FromArgb(232, 244, 253);
            this->Name = L"VideoForm";
            this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
            this->Text = L"Hi Script!";
            this->ResumeLayout(false);
            this->PerformLayout();
        }
#pragma endregion

        System::Void OnExternal(System::Object^ s, System::EventArgs^ /*e*/)
        {
            Control^ c = (Control^)s;
            if ((String^)c->Tag == "external") {
                try { Process::Start(YouTubeService::ExternalUrl(_videoId)); }
                catch (Exception^) {}
            } else {
                Close();
            }
        }
    };
}
