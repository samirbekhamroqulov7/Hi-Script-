#pragma once
// =============================================================
// Hi Script! — прогресс-бар в стиле терминала: █░░░░ + лейбл.
// =============================================================

using namespace System;
using namespace System::Drawing;
using namespace System::Windows::Forms;

namespace HiScript {

    public ref class NeonProgressBar : public Control {
    public:
        NeonProgressBar();

        property double Value { double get() { return _value; } void set(double v); }
        property double Maximum { double get() { return _max; } void set(double v) { _max = v; Invalidate(); } }
        property Color GlowColor { Color get() { return _glow; } void set(Color v) { _glow = v; Invalidate(); } }
        property bool ShowValue { bool get() { return _showValue; } void set(bool v) { _showValue = v; Invalidate(); } }
        property bool TerminalStyle { bool get() { return _terminal; } void set(bool v) { _terminal = v; Invalidate(); } }

    protected:
        void OnPaint(PaintEventArgs^ e) override;

    private:
        double _value;
        double _max;
        Color _glow;
        bool _showValue;
        bool _terminal;
    };
}
