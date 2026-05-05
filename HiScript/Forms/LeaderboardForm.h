#pragma once
// =============================================================
// Hi Script! — экран рейтингов (15 категорий, ТОП-100).
// =============================================================

#include "../Data/PlayerProgress.h"
#include "../Models/LeaderboardEntry.h"

using namespace System;
using namespace System::Drawing;
using namespace System::Windows::Forms;

namespace HiScript {

    public ref class LeaderboardForm : public Form {
    public:
        LeaderboardForm(PlayerProgress^ pp);

    private:
        PlayerProgress^ _pp;
        ComboBox^ _typeCombo;
        ListView^ _list;
        void Build();
        void Reload();
        void OnSelect(Object^ s, EventArgs^ e);
        void OnBack(Object^ s, EventArgs^ e);
    };
}
