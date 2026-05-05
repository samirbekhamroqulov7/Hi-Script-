#pragma once
// =============================================================
// Hi Script! — всплывающее уведомление "Achievement unlocked".
// Появляется снизу-справа, автоматически уезжает через ~4 секунды.
// =============================================================

#include "../Models/Achievement.h"

using namespace System;
using namespace System::Drawing;
using namespace System::Windows::Forms;

namespace HiScript {

    public ref class AchievementToast : public Form {
    public:
        AchievementToast(Achievement^ ach, String^ title, String^ desc);

        // Удобный shortcut.
        static void Show(Form^ ownerScreen, Achievement^ ach, String^ title, String^ desc);

    protected:
        void OnPaint(PaintEventArgs^ e) override;

    private:
        Achievement^ _ach;
        String^ _title;
        String^ _desc;
        Timer^ _life;
        Timer^ _move;
        int _phase;     // 0 — въезд, 1 — стоит, 2 — выезд
        int _ticks;
        int _targetX;
        void OnLife(Object^ sender, EventArgs^ e);
        void OnMove(Object^ sender, EventArgs^ e);
    };
}
