#include "NeonProgressBar.h"
#include "../Theme.h"

using namespace System;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;

namespace HiScript {

    NeonProgressBar::NeonProgressBar() {
        _value = 0;
        _max = 100;
        _glow = Theme::AccentPrimary;
        _showValue = true;
        _terminal = true;
        SetStyle(
            ControlStyles::AllPaintingInWmPaint |
            ControlStyles::UserPaint |
            ControlStyles::OptimizedDoubleBuffer |
            ControlStyles::ResizeRedraw, true);
        BackColor = Theme::Background;
        ForeColor = Theme::TextPrimary;
        Width = 320;
        Height = 24;
        Font = gcnew System::Drawing::Font("Cascadia Code", 10, FontStyle::Bold);
    }

    void NeonProgressBar::Value::set(double v) {
        _value = Math::Max(0.0, Math::Min(_max, v));
        Invalidate();
    }

    void NeonProgressBar::OnPaint(PaintEventArgs^ e) {
        Graphics^ g = e->Graphics;
        g->SmoothingMode = SmoothingMode::AntiAlias;
        g->TextRenderingHint = System::Drawing::Text::TextRenderingHint::ClearTypeGridFit;

        Rectangle rect = ClientRectangle;
        rect.Inflate(-2, -2);
        SolidBrush^ bg = gcnew SolidBrush(Theme::Background);
        g->FillRectangle(bg, rect);
        delete bg;

        double pct = _max <= 0 ? 0.0 : (_value / _max);
        if (pct < 0) pct = 0; if (pct > 1) pct = 1;

        if (_terminal) {
            // █░░░░ стиль
            String^ filled = "";
            String^ empty  = "";
            int totalCells = Math::Max(8, (int)((Width - 80) / 10));
            int filledN = (int)(totalCells * pct);
            for (int i = 0; i < filledN; i++) filled += L"█";
            for (int i = filledN; i < totalCells; i++) empty += L"░";

            SolidBrush^ fb = gcnew SolidBrush(_glow);
            g->DrawString(filled, Font, fb, 4, (Height - Font->Height) / 2.0f);
            float xEmpty = 4 + g->MeasureString(filled, Font).Width;
            SolidBrush^ eb = gcnew SolidBrush(Theme::TextSecondary);
            g->DrawString(empty, Font, eb, xEmpty, (Height - Font->Height) / 2.0f);
            delete fb; delete eb;

            if (_showValue) {
                String^ pctText = String::Format("{0,3}%", (int)(pct * 100));
                SolidBrush^ tb = gcnew SolidBrush(Theme::TextPrimary);
                StringFormat^ sf = gcnew StringFormat();
                sf->Alignment = StringAlignment::Far;
                sf->LineAlignment = StringAlignment::Center;
                g->DrawString(pctText, Font, tb,
                    Rectangle(rect.Right - 60, rect.Y, 56, rect.Height), sf);
                delete tb;
            }
        } else {
            // классический бар с заливкой
            int fillW = (int)(rect.Width * pct);
            using namespace System::Drawing::Drawing2D;
            LinearGradientBrush^ grad = gcnew LinearGradientBrush(
                Point(rect.X, rect.Y), Point(rect.X + fillW, rect.Y),
                Color::FromArgb(180, _glow.R, _glow.G, _glow.B), _glow);
            g->FillRectangle(grad, rect.X, rect.Y, fillW, rect.Height);
            delete grad;
            Pen^ p = gcnew Pen(_glow, 1.0f);
            g->DrawRectangle(p, rect);
            delete p;
            if (_showValue) {
                String^ pctText = ((int)(pct * 100)).ToString() + "%";
                SolidBrush^ tb = gcnew SolidBrush(Theme::TextPrimary);
                StringFormat^ sf = gcnew StringFormat();
                sf->Alignment = StringAlignment::Center;
                sf->LineAlignment = StringAlignment::Center;
                g->DrawString(pctText, Font, tb, rect, sf);
                delete tb;
            }
        }
    }
}
