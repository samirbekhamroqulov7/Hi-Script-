#pragma once
// =============================================================
// Hi Script! — встроенный YouTube-плеер через WebBrowser.
// =============================================================

using namespace System;
using namespace System::Drawing;
using namespace System::Windows::Forms;

namespace HiScript {

    public ref class VideoForm : public Form {
    public:
        VideoForm(String^ videoId, String^ title);

    private:
        String^ _videoId;
        String^ _videoTitle;
        WebBrowser^ _browser;
        void Build();
        void OnExternal(Object^ s, EventArgs^ e);
    };
}
