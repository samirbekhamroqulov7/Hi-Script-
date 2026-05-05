#pragma once
// =============================================================
// Hi Script! — XP-индикатор: уровень + прогресс к следующему.
// =============================================================

#include "NeonProgressBar.h"
#include "../Models/Player.h"

using namespace System;
using namespace System::Drawing;
using namespace System::Windows::Forms;

namespace HiScript {

    public ref class XPBar : public Control {
    public:
        XPBar();
        property Player^ PlayerInfo { Player^ get() { return _player; } void set(Player^ v) { _player = v; Invalidate(); } }

    protected:
        void OnPaint(PaintEventArgs^ e) override;

    private:
        Player^ _player;
    };
}
