#pragma once
// =============================================================
// Hi Script! — галерея достижений (50+).
// =============================================================

#include "../Data/PlayerProgress.h"
#include "../Models/Achievement.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Windows::Forms;

namespace HiScript {

    public ref class AchievementsForm : public Form {
    public:
        AchievementsForm(PlayerProgress^ pp);

    private:
        PlayerProgress^ _pp;
        FlowLayoutPanel^ _grid;
        List<Achievement^>^ _all;
        void Build();
        Control^ MakeCard(Achievement^ a, bool unlocked);
        void OnBack(Object^ s, EventArgs^ e);
    };
}
