#include "NeonButton.h"
#include "../Theme.h"
#include "../Services/TimerService.h"
#include "../Services/SoundService.h"

using namespace System;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace System::Windows::Forms;

namespace HiScript {

    NeonButton::NeonButton() {
        _glow = Theme::AccentPrimary;
        _radius = 10;
        _hovered = false;
        _pressed = false;
        _iconLeft = true;
        _glyph = "";
        _intensity = 0.3f;
        SetStyle(
            ControlStyles::AllPaintingInWmPaint |
            ControlStyles::UserPaint |
            ControlStyles::OptimizedDoubleBuffer |
            ControlStyles::ResizeRedraw |
            ControlStyles::SupportsTransparentBackColor, true);
        BackColor = Color::Transparent;
        ForeColor = Theme::TextPrimary;
        Cursor = Cursors::Hand;
        Width = 200; Height = 48;
        Font = gcnew System::Drawing::Font("Segoe UI", 11, FontStyle::Bold);
        TimerService::Tick += gcnew EventHandler(this, &NeonButton::OnGlobalTick);
    }

    void NeonButton::OnGlobalTick(Object^ /*sender*/, EventArgs^ /*e*/) {
        float target = _hovered ? 1.0f : 0.3f;
        if (_pressed) target = 0.7f;
        if (!Enabled) target = 0.0f;
        float diff = target - _intensity;
        if (Math::Abs(diff) < 0.01f) return;
        _intensity += diff * 0.18f;
        if (Visible && Created) Invalidate();
    }

    GraphicsPath^ NeonButton::RoundedRect(Rectangle r, int radius) {
        GraphicsPath^ path = gcnew GraphicsPath();
        int d = radius * 2;
        if (d <= 0) {
            path->AddRectangle(r);
            return path;
        }
        path->AddArc(r.X, r.Y, d, d, 180, 90);
        path->AddArc(r.Right - d, r.Y, d, d, 270, 90);
        path->AddArc(r.Right - d, r.Bottom - d, d, d, 0, 90);
        path->AddArc(r.X, r.Bottom - d, d, d, 90, 90);
        path->CloseFigure();
        return path;
    }

    void NeonButton::OnPaint(PaintEventArgs^ e) {
        Graphics^ g = e->Graphics;
        g->SmoothingMode = SmoothingMode::AntiAlias;
        g->TextRenderingHint = System::Drawing::Text::TextRenderingHint::ClearTypeGridFit;

        Rectangle rect = ClientRectangle;
        rect.Inflate(-10, -10);
        if (rect.Width <= 0 || rect.Height <= 0) return;

        // Glow
        if (_intensity > 0.05f && Enabled) {
            for (int i = 7; i >= 1; i--) {
                int alpha = (int)(_intensity * 28 * (8 - i) / 7);
                if (alpha <= 0) continue;
                Rectangle gr = rect;
                gr.Inflate(i * 2, i * 2);
                Pen^ pen = gcnew Pen(Color::FromArgb(alpha, _glow.R, _glow.G, _glow.B), 2.0f);
                GraphicsPath^ p = RoundedRect(gr, _radius + i);
                g->DrawPath(pen, p);
                delete pen;
                delete p;
            }
        }

        // Background
        Color bg;
        if (!Enabled)         bg = Color::FromArgb(20, 90, 90, 110);
        else if (_pressed)    bg = Color::FromArgb(70, _glow.R, _glow.G, _glow.B);
        else if (_hovered)    bg = Color::FromArgb(40, _glow.R, _glow.G, _glow.B);
        else                  bg = Color::FromArgb(22, _glow.R, _glow.G, _glow.B);

        GraphicsPath^ body = RoundedRect(rect, _radius);
        SolidBrush^ b = gcnew SolidBrush(bg);
        g->FillPath(b, body);
        delete b;

        // Border
        int borderAlpha = Enabled ? (_hovered ? 255 : 180) : 80;
        Pen^ borderPen = gcnew Pen(Color::FromArgb(borderAlpha, _glow.R, _glow.G, _glow.B), 1.5f);
        g->DrawPath(borderPen, body);
        delete borderPen;
        delete body;

        // Text + Glyph
        String^ text = Text == nullptr ? "" : Text;
        StringFormat^ sf = gcnew StringFormat();
        sf->Alignment = StringAlignment::Center;
        sf->LineAlignment = StringAlignment::Center;
        Color textColor = Enabled ? (_hovered ? _glow : Color::FromArgb(220, _glow.R, _glow.G, _glow.B))
                                  : Color::FromArgb(120, 120, 140);
        SolidBrush^ tb = gcnew SolidBrush(textColor);
        if (!String::IsNullOrEmpty(_glyph)) {
            String^ combined = _iconLeft ? (_glyph + "  " + text) : (text + "  " + _glyph);
            g->DrawString(combined, Font, tb, rect, sf);
        } else {
            g->DrawString(text, Font, tb, rect, sf);
        }
        delete tb;
    }

    void NeonButton::OnMouseEnter(EventArgs^ e) { Control::OnMouseEnter(e); _hovered = true; Invalidate(); }
    void NeonButton::OnMouseLeave(EventArgs^ e) { Control::OnMouseLeave(e); _hovered = false; _pressed = false; Invalidate(); }
    void NeonButton::OnMouseDown(MouseEventArgs^ e) { Control::OnMouseDown(e); _pressed = true; Invalidate(); }
    void NeonButton::OnMouseUp(MouseEventArgs^ e) {
        Control::OnMouseUp(e);
        if (_pressed && Enabled && ClientRectangle.Contains(e->Location)) SoundService::Click();
        _pressed = false;
        Invalidate();
    }
    void NeonButton::OnEnabledChanged(EventArgs^ e) { Control::OnEnabledChanged(e); Invalidate(); }
    void NeonButton::OnResize(EventArgs^ e) { Control::OnResize(e); Invalidate(); }
}
