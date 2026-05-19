#include "GlassPanel.h"
#include "../../Theme.h"

namespace HiScript {

    GlassPanel::GlassPanel() {
        _radius       = 18;
        _fillAlpha    = 38;
        _fillTint     = Theme::Panel;
        _borderTint   = Color::FromArgb(255, 255, 255);
        _borderAlpha  = 50;
        _borderWidth  = 1.0f;
        _shadowAlpha  = 70;
        _shadowOffset = 6;
        SetStyle(ControlStyles::AllPaintingInWmPaint
               | ControlStyles::UserPaint
               | ControlStyles::OptimizedDoubleBuffer
               | ControlStyles::ResizeRedraw
               | ControlStyles::SupportsTransparentBackColor, true);
        BackColor = Color::Transparent;
    }

    void GlassPanel::OnPaintBackground(PaintEventArgs^ /*e*/) {
        // Игнорируем фон по умолчанию — рисуем сами в OnPaint.
    }

    void GlassPanel::OnPaint(PaintEventArgs^ e) {
        Graphics^ g = e->Graphics;
        Rectangle r = ClientRectangle;
        r.Inflate(-1, -_shadowOffset);
        if (r.Width <= 0 || r.Height <= 0) return;

        GlassStyle style;
        style.FillColor = _fillTint;
        style.FillAlpha = _fillAlpha;
        style.BorderColor = _borderTint;
        style.BorderAlpha = _borderAlpha;
        style.BorderWidth = _borderWidth;
        style.CornerRadius = _radius;
        style.ShadowAlpha = _shadowAlpha;
        style.ShadowOffsetY = _shadowOffset;
        GlassMorphism::Draw(g, r, style);
    }

    void GlassPanel::OnResize(EventArgs^ e) {
        Panel::OnResize(e);
        Invalidate();
    }
}
