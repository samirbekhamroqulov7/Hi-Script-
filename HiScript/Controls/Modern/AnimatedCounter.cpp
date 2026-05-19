#include "AnimatedCounter.h"
#include "../../Theme.h"
#include "../../Services/TimerService.h"
#include "../../Core/Animation/Easing.h"

namespace HiScript {

    AnimatedCounter::AnimatedCounter() {
        _target = 0;
        _current = 0;
        _animFrom = 0;
        _durationMs = 800;
        _prefix = "";
        _suffix = "";
        _accent = Theme::AccentPrimary;
        _animating = false;
        SetStyle(ControlStyles::AllPaintingInWmPaint
               | ControlStyles::UserPaint
               | ControlStyles::OptimizedDoubleBuffer
               | ControlStyles::ResizeRedraw
               | ControlStyles::SupportsTransparentBackColor, true);
        BackColor = Color::Transparent;
        ForeColor = Theme::TextPrimary;
        Width = 120; Height = 40;
        Font = gcnew System::Drawing::Font("Segoe UI", 14, FontStyle::Bold);
        TimerService::Tick += gcnew EventHandler(this, &AnimatedCounter::OnGlobalTick);
    }

    void AnimatedCounter::TargetValue::set(int v) {
        if (v == _target) return;
        _animFrom = _current;
        _target = v;
        _animStart = DateTime::Now;
        _animating = true;
    }

    void AnimatedCounter::OnGlobalTick(Object^ /*sender*/, EventArgs^ /*e*/) {
        if (!_animating) return;
        float t = (float)((DateTime::Now - _animStart).TotalMilliseconds / (double)_durationMs);
        if (t >= 1.0f) {
            _current = _target;
            _animating = false;
            if (Visible && Created) Invalidate();
            return;
        }
        float eased = Easing::OutCubic(t);
        _current = (int)(_animFrom + (_target - _animFrom) * eased);
        if (Visible && Created) Invalidate();
    }

    void AnimatedCounter::OnPaintBackground(PaintEventArgs^ /*e*/) {}

    void AnimatedCounter::OnPaint(PaintEventArgs^ e) {
        Graphics^ g = e->Graphics;
        g->SmoothingMode = SmoothingMode::AntiAlias;
        g->TextRenderingHint = System::Drawing::Text::TextRenderingHint::ClearTypeGridFit;
        StringFormat^ sf = gcnew StringFormat();
        sf->Alignment = StringAlignment::Center;
        sf->LineAlignment = StringAlignment::Center;
        String^ text = (_prefix == nullptr ? "" : _prefix) +
                       _current.ToString("N0") +
                       (_suffix == nullptr ? "" : _suffix);
        SolidBrush^ tb = gcnew SolidBrush(_accent);
        g->DrawString(text, Font, tb, ClientRectangle, sf);
        delete tb;
    }
}
