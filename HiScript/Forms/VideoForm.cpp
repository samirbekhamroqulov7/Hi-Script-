#include "VideoForm.h"
#include "../Theme.h"
#include "../Localization/LocalizationManager.h"
#include "../Services/YouTubeService.h"
#include "../Controls/NeonButton.h"

using namespace System;
using namespace System::Diagnostics;
using namespace System::Drawing;
using namespace System::Windows::Forms;

namespace HiScript {

    VideoForm::VideoForm(String^ videoId, String^ title) {
        _videoId = videoId;
        _videoTitle = String::IsNullOrEmpty(title) ? "YouTube" : title;
        Text = Theme::AppName + " — " + _videoTitle;
        Width = 960; Height = 640;
        StartPosition = FormStartPosition::CenterScreen;
        BackColor = Theme::Background;
        ForeColor = Theme::TextPrimary;
        Build();
        LocalizationManager::ApplyTo(this);
    }

    void VideoForm::Build() {
        Label^ title = gcnew Label();
        title->Text = _videoTitle;
        title->Font = gcnew System::Drawing::Font("Segoe UI", 14, FontStyle::Bold);
        title->ForeColor = Theme::AccentDanger;
        title->AutoSize = true;
        title->Location = Point(24, 16);
        Controls->Add(title);

        _browser = gcnew WebBrowser();
        _browser->Location = Point(24, 56);
        _browser->Size = System::Drawing::Size(ClientSize.Width - 48, ClientSize.Height - 140);
        _browser->Anchor = (AnchorStyles)(AnchorStyles::Top | AnchorStyles::Left | AnchorStyles::Right | AnchorStyles::Bottom);
        _browser->ScriptErrorsSuppressed = true;
        _browser->IsWebBrowserContextMenuEnabled = false;
        _browser->WebBrowserShortcutsEnabled = false;
        _browser->DocumentText = YouTubeService::BuildEmbedHtml(_videoId, _videoTitle);
        Controls->Add(_browser);

        NeonButton^ close = gcnew NeonButton();
        close->Text = LocalizationManager::T("button_close");
        close->Glyph = L"✕";
        close->GlowColor = Theme::AccentDanger;
        close->Width = 200; close->Height = 48;
        close->Location = Point(ClientSize.Width - 224, ClientSize.Height - 72);
        close->Anchor = (AnchorStyles)(AnchorStyles::Bottom | AnchorStyles::Right);
        close->Click += gcnew EventHandler(this, &VideoForm::OnExternal);
        close->Tag = "close";
        Controls->Add(close);

        NeonButton^ ext = gcnew NeonButton();
        ext->Text = LocalizationManager::T("button_open_external");
        ext->Glyph = L"↗";
        ext->GlowColor = Theme::AccentBlue;
        ext->Width = 240; ext->Height = 48;
        ext->Location = Point(24, ClientSize.Height - 72);
        ext->Anchor = (AnchorStyles)(AnchorStyles::Bottom | AnchorStyles::Left);
        ext->Click += gcnew EventHandler(this, &VideoForm::OnExternal);
        ext->Tag = "external";
        Controls->Add(ext);
    }

    void VideoForm::OnExternal(Object^ s, EventArgs^ /*e*/) {
        Control^ c = (Control^)s;
        if ((String^)c->Tag == "external") {
            try { Process::Start(YouTubeService::ExternalUrl(_videoId)); }
            catch (Exception^) {}
        } else {
            Close();
        }
    }
}
