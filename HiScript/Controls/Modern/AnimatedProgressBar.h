#pragma once
// =============================================================
// Hi Script! — Glass-progress-bar с анимированным заполнением,
// gradient заливкой и glow.
// =============================================================

using namespace System;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace System::Windows::Forms;

namespace HiScript {

    public ref class AnimatedProgressBar : public Control {
    public:
        AnimatedProgressBar();

        property float TargetValue   { float get() { return _target; } void set(float v); }
        property float CurrentValue  { float get() { return _current; } }
        property Color GradientStart { Color get() { return _gradStart; } void set(Color v) { _gradStart = v; Invalidate(); } }
        property Color GradientEnd   { Color get() { return _gradEnd; } void set(Color v) { _gradEnd = v; Invalidate(); } }
        property bool  ShowPercentage{ bool get() { return _showPercent; } void set(bool v) { _showPercent = v; Invalidate(); } }
        property String^ StatusText  { String^ get() { return _status; } void set(String^ v) { _status = v; Invalidate(); } }
        property int   CornerRadius  { int get() { return _radius; } void set(int v) { _radius = v; Invalidate(); } }

    protected:
        void OnPaint(PaintEventArgs^ e) override;
        void OnPaintBackground(PaintEventArgs^ e) override;
        void OnResize(EventArgs^ e) override;

    private:
        float _target;
        float _current;
        Color _gradStart;
        Color _gradEnd;
        bool  _showPercent;
        String^ _status;
        int   _radius;
        void OnGlobalTick(Object^ sender, EventArgs^ e);
    };
}
