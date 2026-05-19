#include "AnimatedProgressBar.h"
#include "../../Theme.h"
#include "../../Services/TimerService.h"
#include "../../Core/Effects/GlassMorphism.h"
#include "../../Core/Effects/GlowEffect.h"
#include "../../Core/Utilities/ColorUtils.h"

namespace HiScript {

    AnimatedProgressBar::AnimatedProgressBar() {
        _target = 0;
        _current = 0;
        _gradStart = Color::FromArgb(0, 255, 178);
        _gradEnd   = Color::FromArgb(0, 255, 255);
        _showPercent = true;
        _status = nullptr;
        _radius = 18;
        SetStyle(ControlStyles::AllPaintingInWmPaint
               | ControlStyles::UserPaint
               | ControlStyles::OptimizedDoubleBuffer
               | ControlStyles::ResizeRedraw
               | ControlStyles::SupportsTransparentBackColor, true);
        BackColor = Color::Transparent;
        Width = 360; Height = 36;
        Font = gcnew System::Drawing::Font("Segoe UI", 11, FontStyle::Bold);
        TimerService::Tick += gcnew EventHandler(this, &AnimatedProgressBar::OnGlobalTick);
    }

    void AnimatedProgressBar::TargetValue::set(float v) {
        if (v < 0) v = 0;
        if (v > 1) v = 1;
        _target = v;
    }

    void AnimatedProgressBar::OnGlobalTick(Object^ /*sender*/, EventArgs^ /*e*/) {
        float diff = _target - _current;
        if (Math::Abs(diff) > 0.001f) {
            _current += diff * 0.12f;
            if (Visible && Created) Invalidate();
        }
    }

    void AnimatedProgressBar::OnPaintBackground(PaintEventArgs^ /*e*/) {}

    void AnimatedProgressBar::OnPaint(PaintEventArgs^ e) {
        Graphics^ g = e->Graphics;
        g->SmoothingMode = SmoothingMode::AntiAlias;

        Rectangle r(0, 0, Width, Height - 6);
        if (!String::IsNullOrEmpty(_status)) r.Height -= 16;
        if (r.Width <= 0 || r.Height <= 0) return;

        // Glass контейнер
        GlassStyle st = GlassMorphism::DefaultDark();
        st.CornerRadius = _radius;
        st.FillAlpha = 30;
        st.BorderColor = _gradStart;
        st.BorderAlpha = 80;
        st.ShadowAlpha = 0;
        GlassMorphism::Draw(g, r, st);

        // Заливка
        int fillW = (int)(r.Width * _current);
        if (fillW > 4) {
            Rectangle fillR(r.X + 2, r.Y + 2, fillW - 4, r.Height - 4);
            GraphicsPath^ p = GlassMorphism::RoundedRect(fillR, _radius - 2);
            LinearGradientBrush^ grad = gcnew LinearGradientBrush(fillR, _gradStart, _gradEnd, 0.0f);
            g->FillPath(grad, p);
            delete grad;
            // Glow на конце прогресса
            GlowEffect::Draw(g, p, _gradEnd, 0.6f, 5, 4);
            delete p;
        }

        // Процент по центру
        if (_showPercent) {
            StringFormat^ sf = gcnew StringFormat();
            sf->Alignment = StringAlignment::Center;
            sf->LineAlignment = StringAlignment::Center;
            String^ pct = ((int)(_current * 100)).ToString() + "%";
            SolidBrush^ tb = gcnew SolidBrush(Color::White);
            g->DrawString(pct, Font, tb, r, sf);
            delete tb;
        }

        // Status text
        if (!String::IsNullOrEmpty(_status)) {
            StringFormat^ sf = gcnew StringFormat();
            sf->Alignment = StringAlignment::Center;
            System::Drawing::Font^ sFont = gcnew System::Drawing::Font("Segoe UI", 9);
            SolidBrush^ sb = gcnew SolidBrush(Theme::TextSecondary);
            Rectangle sr(0, Height - 16, Width, 16);
            g->DrawString(_status, sFont, sb, sr, sf);
            delete sb; delete sFont;
        }
    }

    void AnimatedProgressBar::OnResize(EventArgs^ e) {
        Control::OnResize(e);
        Invalidate();
    }
}
