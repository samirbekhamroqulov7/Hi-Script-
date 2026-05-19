#include "GlassMorphism.h"
#include "../Utilities/ColorUtils.h"

namespace HiScript {

    GraphicsPath^ GlassMorphism::RoundedRect(Rectangle r, int radius) {
        GraphicsPath^ path = gcnew GraphicsPath();
        int d = radius * 2;
        if (d <= 0) {
            path->AddRectangle(r);
            return path;
        }
        if (d > r.Width)  d = r.Width;
        if (d > r.Height) d = r.Height;
        path->AddArc(r.X, r.Y, d, d, 180, 90);
        path->AddArc(r.Right - d, r.Y, d, d, 270, 90);
        path->AddArc(r.Right - d, r.Bottom - d, d, d, 0, 90);
        path->AddArc(r.X, r.Bottom - d, d, d, 90, 90);
        path->CloseFigure();
        return path;
    }

    GlassStyle GlassMorphism::DefaultDark() {
        GlassStyle s;
        s.FillColor = Color::FromArgb(255, 20, 28, 46);
        s.FillAlpha = 38;
        s.BorderColor = Color::FromArgb(255, 255, 255, 255);
        s.BorderAlpha = 50;
        s.BorderWidth = 1.0f;
        s.CornerRadius = 18;
        s.ShadowAlpha = 70;
        s.ShadowOffsetY = 6;
        return s;
    }

    GlassStyle GlassMorphism::DefaultLight() {
        GlassStyle s;
        s.FillColor = Color::FromArgb(255, 240, 248, 255);
        s.FillAlpha = 30;
        s.BorderColor = Color::FromArgb(255, 255, 255, 255);
        s.BorderAlpha = 80;
        s.BorderWidth = 1.0f;
        s.CornerRadius = 18;
        s.ShadowAlpha = 50;
        s.ShadowOffsetY = 4;
        return s;
    }

    GlassStyle GlassMorphism::Colored(Color accent) {
        GlassStyle s;
        s.FillColor = accent;
        s.FillAlpha = 30;
        s.BorderColor = accent;
        s.BorderAlpha = 100;
        s.BorderWidth = 1.5f;
        s.CornerRadius = 18;
        s.ShadowAlpha = 60;
        s.ShadowOffsetY = 5;
        return s;
    }

    void GlassMorphism::Draw(Graphics^ g, Rectangle rect, GlassStyle style) {
        if (g == nullptr || rect.Width <= 0 || rect.Height <= 0) return;
        SmoothingMode prev = g->SmoothingMode;
        g->SmoothingMode = SmoothingMode::AntiAlias;

        // Тень (снизу).
        if (style.ShadowAlpha > 0 && style.ShadowOffsetY > 0) {
            for (int i = style.ShadowOffsetY; i >= 1; i--) {
                int a = style.ShadowAlpha * i / style.ShadowOffsetY / 4;
                if (a <= 0) continue;
                Rectangle sr = rect;
                sr.Offset(0, i);
                GraphicsPath^ sp = RoundedRect(sr, style.CornerRadius);
                SolidBrush^ sb = gcnew SolidBrush(Color::FromArgb(a, 0, 0, 0));
                g->FillPath(sb, sp);
                delete sb; delete sp;
            }
        }

        GraphicsPath^ body = RoundedRect(rect, style.CornerRadius);

        // Заливка (gradient вертикальный для эффекта объёма).
        Color top    = ColorUtils::WithAlpha(ColorUtils::Tint(style.FillColor, 0.05f), style.FillAlpha);
        Color bottom = ColorUtils::WithAlpha(ColorUtils::Tint(style.FillColor, -0.10f), style.FillAlpha);
        LinearGradientBrush^ grad = gcnew LinearGradientBrush(rect, top, bottom, 90.0f);
        g->FillPath(grad, body);
        delete grad;

        // Highlights (тонкая светлая полоска сверху для эффекта стекла).
        Rectangle highlight(rect.X + 2, rect.Y + 1, rect.Width - 4, 1);
        SolidBrush^ hb = gcnew SolidBrush(Color::FromArgb(40, 255, 255, 255));
        GraphicsPath^ hp = RoundedRect(highlight, 1);
        g->FillPath(hb, hp);
        delete hb; delete hp;

        // Border (gradient).
        Color borderColor = ColorUtils::WithAlpha(style.BorderColor, style.BorderAlpha);
        Pen^ borderPen = gcnew Pen(borderColor, style.BorderWidth);
        g->DrawPath(borderPen, body);
        delete borderPen;
        delete body;

        g->SmoothingMode = prev;
    }
}
