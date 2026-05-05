#pragma once
// =============================================================
// Hi Script! — заставка с матричным дождём + прогресс загрузки.
// =============================================================

#include "../Controls/MatrixBackground.h"
#include "../Controls/NeonProgressBar.h"

using namespace System;
using namespace System::Drawing;
using namespace System::Windows::Forms;

namespace HiScript {

    public ref class SplashForm : public Form {
    public:
        SplashForm();
    protected:
        void OnPaint(PaintEventArgs^ e) override;
    private:
        MatrixBackground^ _bg;
        NeonProgressBar^ _bar;
        Timer^ _loadTimer;
        int _progress;
        void OnLoadTick(Object^ sender, EventArgs^ e);
    };
}
