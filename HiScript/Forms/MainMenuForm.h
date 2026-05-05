#pragma once
// =============================================================
// Hi Script! — главное меню.
// =============================================================

#include "../Controls/NeonButton.h"
#include "../Controls/XPBar.h"
#include "../Data/PlayerProgress.h"

using namespace System;
using namespace System::Drawing;
using namespace System::Windows::Forms;

namespace HiScript {

    public ref class MainMenuForm : public Form {
    public:
        MainMenuForm(PlayerProgress^ pp);
    protected:
        void OnPaint(PaintEventArgs^ e) override;
    private:
        PlayerProgress^ _pp;
        XPBar^ _xpBar;
        Label^ _coins;
        Label^ _lives;
        Label^ _streak;
        void Build();
        void OnPlay(Object^ s, EventArgs^ e);
        void OnLeaderboards(Object^ s, EventArgs^ e);
        void OnAchievements(Object^ s, EventArgs^ e);
        void OnSettings(Object^ s, EventArgs^ e);
        void OnExit(Object^ s, EventArgs^ e);
    };
}
