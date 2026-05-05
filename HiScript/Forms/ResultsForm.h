#pragma once
// =============================================================
// Hi Script! — экран результатов (после квиза/практики).
// =============================================================

#include "../Data/PlayerProgress.h"
#include "../Controls/NeonButton.h"

using namespace System;
using namespace System::Drawing;
using namespace System::Windows::Forms;

namespace HiScript {

    public ref class ResultsForm : public Form {
    public:
        ResultsForm(PlayerProgress^ pp, String^ title, int score, int total, int xpGained);
    protected:
        void OnPaint(PaintEventArgs^ e) override;
    private:
        PlayerProgress^ _pp;
        String^ _title;
        int _score;
        int _total;
        int _xp;
        void Build();
        void OnContinue(Object^ s, EventArgs^ e);
    };
}
