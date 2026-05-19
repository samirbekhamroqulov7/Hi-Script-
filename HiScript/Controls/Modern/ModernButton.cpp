#include "ModernButton.h"
#include "../../Theme.h"
#include "../../Services/TimerService.h"
#include "../../Core/Effects/GlassMorphism.h"
#include "../../Core/Effects/GlowEffect.h"
#include "../../Core/Utilities/ColorUtils.h"

namespace HiScript {

    ModernButton::ModernButton() {
        _style = ModernButtonStyle::Primary;
        _glow = Theme::AccentPrimary;
        _intensity = 0.4f;
        _radius = 14;
        _hovered = false;
        _pressed = false;
        _icon = "";
        _badge = nullptr;
        _loading = false;
        _scale = 1.0f;
        _spinnerAngle = 0.0f;
        _ripples = gcnew RippleLayer();

        SetStyle(ControlStyles::AllPaintingInWmPaint
               | ControlStyles::UserPaint
               | ControlStyles::OptimizedDoubleBuffer
               | ControlStyles::ResizeRedraw
               | ControlStyles::SupportsTransparentBackColor, true);
        BackColor = Color::Transparent;
        ForeColor = Theme::TextPrimary;
        Cursor = Cursors::Hand;
        Width = 200; Height = 48;
        Font = gcnew System::Drawing::Font("Segoe UI", 11, FontStyle::Bold);
        TimerService::Tick += gcnew EventHandler(this, &ModernButton::OnGlobalTick);
    }

    void ModernButton::OnGlobalTick(Object^ /*sender*/, EventArgs^ /*e*/) {
        // Spinner
        if (_loading) {
            _spinnerAngle += 8.0f;
            if (_spinnerAngle >= 360.0f) _spinnerAngle -= 360.0f;
        }
        // Smooth scale (1.0 ↔ 1.03 ↔ 0.98).
        float target = 1.0f;
        if (_pressed) target = 0.98f;
        else if (_hovered) target = 1.03f;
        float diff = target - _scale;
        if (Math::Abs(diff) > 0.002f) {
            _scale += diff * 0.25f;
        }
        // Smooth glow.
        float glowTarget = _hovered ? 0.85f : 0.4f;
        if (_pressed) glowTarget = 1.0f;
        if (!Enabled) glowTarget = 0.0f;
        float dg = glowTarget - _intensity;
        if (Math::Abs(dg) > 0.005f) {
            _intensity += dg * 0.18f;
        }
        bool needsRedraw = (Math::Abs(diff) > 0.002f) || (Math::Abs(dg) > 0.005f) || _loading || _ripples->HasActive();
        if (needsRedraw && Visible && Created) Invalidate();
    }

    Color ModernButton::FillColor() {
        switch (_style) {
            case ModernButtonStyle::Primary:
                return ColorUtils::WithAlpha(_glow, _hovered ? 60 : 40);
            case ModernButtonStyle::Secondary:
                return Color::FromArgb(28, _glow.R, _glow.G, _glow.B);
            case ModernButtonStyle::Danger: {
                Color danger = Theme::AccentDanger;
                return Color::FromArgb(_hovered ? 70 : 50, danger.R, danger.G, danger.B);
            }
            case ModernButtonStyle::Ghost:
                return Color::Transparent;
        }
        return Color::Transparent;
    }

    Color ModernButton::TextColor() {
        if (!Enabled) return Color::FromArgb(120, 120, 140);
        switch (_style) {
            case ModernButtonStyle::Primary:    return Color::White;
            case ModernButtonStyle::Secondary:  return _glow;
            case ModernButtonStyle::Danger:     return Color::White;
            case ModernButtonStyle::Ghost:      return _hovered ? _glow : Theme::TextPrimary;
        }
        return Theme::TextPrimary;
    }

    void ModernButton::OnPaint(PaintEventArgs^ e) {
        Graphics^ g = e->Graphics;
        g->SmoothingMode = SmoothingMode::AntiAlias;
        g->TextRenderingHint = System::Drawing::Text::TextRenderingHint::ClearTypeGridFit;

        Rectangle full = ClientRectangle;
        // Применяем _scale через прямоугольник.
        int pad = 10;
        Rectangle rect = full;
        rect.Inflate(-pad, -pad);
        if (rect.Width <= 0 || rect.Height <= 0) return;

        if (_scale != 1.0f) {
            float dw = rect.Width * (_scale - 1.0f);
            float dh = rect.Height * (_scale - 1.0f);
            rect.X -= (int)(dw / 2.0f);
            rect.Y -= (int)(dh / 2.0f);
            rect.Width += (int)dw;
            rect.Height += (int)dh;
        }

        Color fill = FillColor();
        Color border = ColorUtils::WithAlpha(_glow, _hovered ? 220 : 170);
        if (!Enabled) border = Color::FromArgb(80, 90, 90, 110);

        GraphicsPath^ body = GlassMorphism::RoundedRect(rect, _radius);

        // Glow snowit
        if (Enabled && _intensity > 0.05f) {
            GlowEffect::Draw(g, body, _glow, _intensity, 6, 8);
        }

        // Fill
        if (fill.A > 0) {
            // Gradient для Primary/Danger.
            if (_style == ModernButtonStyle::Primary || _style == ModernButtonStyle::Danger) {
                Color baseColor = (_style == ModernButtonStyle::Danger) ? Theme::AccentDanger : _glow;
                Color top = ColorUtils::WithAlpha(ColorUtils::Tint(baseColor, 0.10f), fill.A);
                Color bot = ColorUtils::WithAlpha(ColorUtils::Tint(baseColor, -0.20f), fill.A);
                LinearGradientBrush^ grad = gcnew LinearGradientBrush(rect, top, bot, 90.0f);
                g->FillPath(grad, body);
                delete grad;
            } else {
                SolidBrush^ sb = gcnew SolidBrush(fill);
                g->FillPath(sb, body);
                delete sb;
            }
        }

        // Border
        Pen^ pen = gcnew Pen(border, _style == ModernButtonStyle::Primary ? 1.5f : 1.2f);
        g->DrawPath(pen, body);
        delete pen;

        // Ripples
        System::Drawing::Region^ savedClip = g->Clip;
        g->Clip = gcnew System::Drawing::Region(body);
        _ripples->Render(g, rect);
        g->Clip = savedClip;

        // Loading spinner OR text+icon+badge
        if (_loading) {
            DrawSpinner(g, rect);
        } else {
            String^ text = Text == nullptr ? "" : Text;
            String^ display = text;
            if (!String::IsNullOrEmpty(_icon)) display = _icon + "  " + text;

            StringFormat^ sf = gcnew StringFormat();
            sf->Alignment = StringAlignment::Center;
            sf->LineAlignment = StringAlignment::Center;
            SolidBrush^ tb = gcnew SolidBrush(TextColor());
            g->DrawString(display, Font, tb, rect, sf);
            delete tb;

            if (!String::IsNullOrEmpty(_badge)) DrawBadge(g, rect);
        }

        delete body;
    }

    void ModernButton::DrawSpinner(Graphics^ g, Rectangle rect) {
        int size = Math::Min(rect.Height - 12, 24);
        if (size < 12) size = 12;
        Rectangle r(rect.X + (rect.Width - size) / 2, rect.Y + (rect.Height - size) / 2, size, size);
        Color spinnerColor = _style == ModernButtonStyle::Ghost ? _glow : Color::White;
        Pen^ pen = gcnew Pen(ColorUtils::WithAlpha(spinnerColor, 80), 2.5f);
        g->DrawArc(pen, r, 0, 360);
        delete pen;
        Pen^ p2 = gcnew Pen(spinnerColor, 2.5f);
        p2->StartCap = LineCap::Round;
        p2->EndCap = LineCap::Round;
        g->DrawArc(p2, r, _spinnerAngle, 90);
        delete p2;
    }

    void ModernButton::DrawBadge(Graphics^ g, Rectangle rect) {
        if (String::IsNullOrEmpty(_badge)) return;
        System::Drawing::Font^ bf = gcnew System::Drawing::Font("Segoe UI", 8, FontStyle::Bold);
        SizeF measured = g->MeasureString(_badge, bf);
        int bw = (int)measured.Width + 12;
        int bh = (int)measured.Height + 4;
        Rectangle b(rect.Right - bw - 8, rect.Y + 4, bw, bh);
        Color danger = Theme::AccentDanger;
        SolidBrush^ bg = gcnew SolidBrush(Color::FromArgb(220, danger));
        g->FillEllipse(bg, b);
        StringFormat^ sf = gcnew StringFormat();
        sf->Alignment = StringAlignment::Center;
        sf->LineAlignment = StringAlignment::Center;
        SolidBrush^ tb = gcnew SolidBrush(Color::White);
        g->DrawString(_badge, bf, tb, b, sf);
        delete bg; delete tb; delete bf;
    }

    void ModernButton::OnMouseEnter(EventArgs^ e) { Control::OnMouseEnter(e); _hovered = true; Invalidate(); }
    void ModernButton::OnMouseLeave(EventArgs^ e) { Control::OnMouseLeave(e); _hovered = false; _pressed = false; Invalidate(); }
    void ModernButton::OnMouseDown(MouseEventArgs^ e) {
        Control::OnMouseDown(e);
        _pressed = true;
        Color c = _style == ModernButtonStyle::Ghost ? _glow : Color::White;
        _ripples->Spawn(e->Location, ColorUtils::WithAlpha(c, 80), 500, Math::Max(Width, Height));
        Invalidate();
    }
    void ModernButton::OnMouseUp(MouseEventArgs^ e)   { Control::OnMouseUp(e); _pressed = false; Invalidate(); }
    void ModernButton::OnEnabledChanged(EventArgs^ e) { Control::OnEnabledChanged(e); Invalidate(); }
    void ModernButton::OnResize(EventArgs^ e)         { Control::OnResize(e); Invalidate(); }
}
