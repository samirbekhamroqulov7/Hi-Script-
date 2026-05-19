#include "FluidCard.h"
#include "../../Theme.h"
#include "../../Services/TimerService.h"
#include "../../Core/Effects/GlassMorphism.h"
#include "../../Core/Effects/GlowEffect.h"
#include "../../Core/Utilities/ColorUtils.h"

namespace HiScript {

    FluidCard::FluidCard() {
        _hovered = false;
        _enableTilt = true;
        _tiltIntensity = 0.5f;
        _glowColor = Theme::AccentPrimary;
        _glowIntensity = 0.0f;
        _elevation = 12;
        _selected = false;
        _mousePos = Point(0, 0);
        _hoverProgress = 0.0f;

        // Дефолты от GlassPanel.
        CornerRadius = 22;
        FillAlpha = 38;
        BorderAlpha = 50;
        ShadowOffsetY = 6;

        TimerService::Tick += gcnew EventHandler(this, &FluidCard::OnGlobalTick);
    }

    void FluidCard::OnGlobalTick(Object^ /*sender*/, EventArgs^ /*e*/) {
        float target = (_hovered || _selected) ? 1.0f : 0.0f;
        float diff = target - _hoverProgress;
        if (Math::Abs(diff) > 0.005f) {
            _hoverProgress += diff * 0.18f;
            if (Visible && Created) Invalidate();
        }
    }

    void FluidCard::OnPaint(PaintEventArgs^ e) {
        Graphics^ g = e->Graphics;
        g->SmoothingMode = SmoothingMode::AntiAlias;

        Rectangle r = ClientRectangle;
        int extraShadow = (int)(_elevation * _hoverProgress);
        r.Inflate(-2, -ShadowOffsetY - extraShadow);
        if (r.Width <= 0 || r.Height <= 0) return;

        // 3D tilt: лёгкое сдвиг центра в сторону мыши.
        if (_enableTilt && _hovered) {
            Point center(r.X + r.Width / 2, r.Y + r.Height / 2);
            float dx = (float)(_mousePos.X - center.X) / r.Width;
            float dy = (float)(_mousePos.Y - center.Y) / r.Height;
            float ox = -dx * _tiltIntensity * 6.0f;
            float oy = -dy * _tiltIntensity * 6.0f;
            r.X += (int)ox;
            r.Y += (int)oy;
        }

        // Усиленная тень при hover.
        GlassStyle st;
        st.FillColor = FillTint;
        st.FillAlpha = FillAlpha;
        st.BorderColor = BorderTint;
        st.BorderAlpha = BorderAlpha + (int)(60.0f * _hoverProgress);
        st.BorderWidth = BorderWidth + 0.5f * _hoverProgress;
        st.CornerRadius = CornerRadius;
        st.ShadowAlpha = ShadowAlpha + (int)(80.0f * _hoverProgress);
        st.ShadowOffsetY = ShadowOffsetY + extraShadow;
        GlassMorphism::Draw(g, r, st);

        // Дополнительный glow.
        if (_glowIntensity > 0.01f || _hoverProgress > 0.05f) {
            GraphicsPath^ body = GlassMorphism::RoundedRect(r, CornerRadius);
            float gi = _glowIntensity + 0.55f * _hoverProgress;
            if (gi > 1.0f) gi = 1.0f;
            GlowEffect::Draw(g, body, _glowColor, gi, 5, 8);
            delete body;
        }
    }

    void FluidCard::OnMouseEnter(EventArgs^ e) { Panel::OnMouseEnter(e); _hovered = true; Invalidate(); }
    void FluidCard::OnMouseLeave(EventArgs^ e) { Panel::OnMouseLeave(e); _hovered = false; Invalidate(); }
    void FluidCard::OnMouseMove(MouseEventArgs^ e) { Panel::OnMouseMove(e); _mousePos = e->Location; if (_enableTilt && _hovered) Invalidate(); }
}
