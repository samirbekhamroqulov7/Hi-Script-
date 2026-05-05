#pragma once
// =============================================================
// Hi Script! — карта глав выбранного языка.
// =============================================================

#include "../Data/PlayerProgress.h"
#include "../Models/Language.h"

using namespace System;
using namespace System::Drawing;
using namespace System::Windows::Forms;

namespace HiScript {

    public ref class ChapterMapForm : public Form {
    public:
        ChapterMapForm(PlayerProgress^ pp, Language^ lang);

    private:
        PlayerProgress^ _pp;
        Language^ _lang;
        FlowLayoutPanel^ _grid;
        void Build();
        Control^ MakeChapterCard(Chapter^ ch, int idx);
        void OnPickChapter(Object^ sender, EventArgs^ e);
    };
}
