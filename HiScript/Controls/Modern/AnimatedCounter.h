#pragma once
// =============================================================
// Hi Script! — счётчик с анимированной прокруткой цифр.
// Применяется к XP/coins/level индикаторам.
// =============================================================

using namespace System;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace System::Windows::Forms;

namespace HiScript {

    public ref class AnimatedCounter : public Control {
    public:
        AnimatedCounter();

        property int    TargetValue    { int get() { return _target; } void set(int v); }
        property int    CurrentValue   { int get() { return _current; } }
        property String^ Prefix        { String^ get() { return _prefix; } void set(String^ v) { _prefix = v; Invalidate(); } }
        property String^ Suffix        { String^ get() { return _suffix; } void set(String^ v) { _suffix = v; Invalidate(); } }
        property Color  AccentColor    { Color get() { return _accent; } void set(Color v) { _accent = v; Invalidate(); } }
        property int    AnimDurationMs { int get() { return _durationMs; } void set(int v) { _durationMs = v; } }

    protected:
        void OnPaint(PaintEventArgs^ e) override;
        void OnPaintBackground(PaintEventArgs^ e) override;

    private:
        int   _target;
        int   _current;
        int   _animFrom;
        DateTime _animStart;
        int   _durationMs;
        String^ _prefix;
        String^ _suffix;
        Color _accent;
        bool  _animating;
        void OnGlobalTick(Object^ sender, EventArgs^ e);
    };
}
