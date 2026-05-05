#pragma once
// =============================================================
// Hi Script! — выбор языка программирования (10 карточек).
// =============================================================

#include "../Data/PlayerProgress.h"
#include "../Models/Language.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Windows::Forms;

namespace HiScript {

    public ref class LanguageSelectForm : public Form {
    public:
        LanguageSelectForm(PlayerProgress^ pp);

    private:
        PlayerProgress^ _pp;
        List<Language^>^ _languages;
        FlowLayoutPanel^ _grid;

        void Build();
        Control^ MakeCard(Language^ lang);
        void OnPickLanguage(Object^ sender, EventArgs^ e);
    };
}
