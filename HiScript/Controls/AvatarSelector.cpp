#include "AvatarSelector.h"
#include "../Theme.h"

using namespace System;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace System::Windows::Forms;

namespace HiScript {

    AvatarSelector::AvatarSelector() {
        _selected = 0;
        SetStyle(
            ControlStyles::AllPaintingInWmPaint |
            ControlStyles::UserPaint |
            ControlStyles::OptimizedDoubleBuffer |
            ControlStyles::ResizeRedraw, true);
        BackColor = Theme::Panel;
        Width = 520;
        Height = 88;
        Cursor = Cursors::Hand;
    }

    Color AvatarSelector::GetAvatarColor(int idx) {
        switch (idx % 8) {
            case 0: return Color::FromArgb(255,  92, 122); // pink
            case 1: return Color::FromArgb(255, 168,  76); // orange
            case 2: return Color::FromArgb(255, 215,   0); // gold
            case 3: return Color::FromArgb(  0, 230, 118); // mint
            case 4: return Color::FromArgb(  0, 188, 212); // cyan
            case 5: return Color::FromArgb( 86, 156, 214); // blue
            case 6: return Color::FromArgb(186, 104, 200); // purple
            case 7: return Color::FromArgb(232, 244, 253); // white
        }
        return Color::White;
    }

    void AvatarSelector::DrawPixelAvatar(Graphics^ g, Rectangle r, int idx, bool selected) {
        Color base = GetAvatarColor(idx);
        SolidBrush^ bg = gcnew SolidBrush(Theme::BackgroundAlt);
        g->FillRectangle(bg, r);
        delete bg;

        // голова — простая пиксельная схема 6x6
        int cell = Math::Min(r.Width, r.Height) / 8;
        if (cell < 4) cell = 4;
        int startX = r.X + (r.Width - cell * 6) / 2;
        int startY = r.Y + (r.Height - cell * 6) / 2;

        // упрощённая маска "лицо": глаза (1,2)(4,2), рот (2,4)-(3,4)
        for (int y = 0; y < 6; y++) {
            for (int x = 0; x < 6; x++) {
                bool eye = (y == 2 && (x == 1 || x == 4));
                bool mouth = (y == 4 && (x == 2 || x == 3));
                Color c;
                if (eye)        c = Color::Black;
                else if (mouth) c = Color::FromArgb(60, 30, 30);
                else            c = base;
                SolidBrush^ b = gcnew SolidBrush(c);
                g->FillRectangle(b, startX + x * cell, startY + y * cell, cell, cell);
                delete b;
            }
        }

        Pen^ p = gcnew Pen(selected ? Theme::AccentPrimary : Color::FromArgb(60, 80, 100),
                           selected ? 2.5f : 1.0f);
        g->DrawRectangle(p, r);
        delete p;
    }

    void AvatarSelector::OnPaint(PaintEventArgs^ e) {
        Graphics^ g = e->Graphics;
        g->SmoothingMode = SmoothingMode::None;
        g->FillRectangle(gcnew SolidBrush(Theme::Panel), ClientRectangle);

        int n = 8;
        int margin = 8;
        int cellW = (Width - margin * (n + 1)) / n;
        int cellH = Height - margin * 2;
        for (int i = 0; i < n; i++) {
            Rectangle r(margin + i * (cellW + margin), margin, cellW, cellH);
            DrawPixelAvatar(g, r, i, i == _selected);
        }
    }

    void AvatarSelector::OnMouseDown(MouseEventArgs^ e) {
        Control::OnMouseDown(e);
        int n = 8;
        int margin = 8;
        int cellW = (Width - margin * (n + 1)) / n;
        for (int i = 0; i < n; i++) {
            int x = margin + i * (cellW + margin);
            if (e->X >= x && e->X <= x + cellW) {
                _selected = i;
                SelectionChanged(this, EventArgs::Empty);
                Invalidate();
                return;
            }
        }
    }
}
