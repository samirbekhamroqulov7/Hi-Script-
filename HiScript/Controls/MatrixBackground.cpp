#include "MatrixBackground.h"
#include "../Theme.h"
#include "../Services/TimerService.h"

using namespace System;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace System::Drawing::Text;
using namespace System::Windows::Forms;

namespace HiScript {

    MatrixBackground::MatrixBackground() {
        _fg = Color::FromArgb(0, 200, 100);
        _hi = Color::FromArgb(220, 255, 220);
        _chars = "01ABCDEFGHIJKLMNOPQRSTUVWXYZ<>{}[]();+-*/=&|!~?:.";
        _colWidth = 18;
        _rnd = gcnew Random();
        _font = gcnew System::Drawing::Font("Cascadia Code", 12, FontStyle::Bold);

        SetStyle(
            ControlStyles::AllPaintingInWmPaint |
            ControlStyles::UserPaint |
            ControlStyles::OptimizedDoubleBuffer |
            ControlStyles::ResizeRedraw, true);
        BackColor = Theme::Background;
        Dock = DockStyle::Fill;
        ResetColumns();
        TimerService::Tick += gcnew EventHandler(this, &MatrixBackground::OnGlobalTick);
    }

    void MatrixBackground::ResetColumns() {
        int cols = Math::Max(1, Width / _colWidth);
        _y = gcnew array<int>(cols);
        _speed = gcnew array<int>(cols);
        for (int i = 0; i < cols; i++) {
            _y[i] = _rnd->Next(-Height, 0);
            _speed[i] = 2 + _rnd->Next(0, 4);
        }
    }

    void MatrixBackground::OnResize(EventArgs^ e) {
        Control::OnResize(e);
        ResetColumns();
    }

    void MatrixBackground::OnGlobalTick(Object^ /*s*/, EventArgs^ /*e*/) {
        if (!Visible || !Created) return;
        if (_y == nullptr) return;
        for (int i = 0; i < _y->Length; i++) {
            _y[i] += _speed[i];
            if (_y[i] > Height + 60) {
                _y[i] = -_rnd->Next(40, 200);
                _speed[i] = 2 + _rnd->Next(0, 4);
            }
        }
        Invalidate();
    }

    void MatrixBackground::OnPaint(PaintEventArgs^ e) {
        Graphics^ g = e->Graphics;
        g->TextRenderingHint = TextRenderingHint::AntiAlias;

        SolidBrush^ bg = gcnew SolidBrush(Theme::Background);
        g->FillRectangle(bg, ClientRectangle);
        delete bg;

        if (_y == nullptr) return;
        int cols = _y->Length;
        for (int i = 0; i < cols; i++) {
            // голова
            String^ ch = _chars->Substring(_rnd->Next(0, _chars->Length), 1);
            SolidBrush^ headBrush = gcnew SolidBrush(_hi);
            g->DrawString(ch, _font, headBrush, static_cast<float>(i * _colWidth), static_cast<float>(_y[i]));
            delete headBrush;
            // хвост
            for (int j = 1; j < 12; j++) {
                int alpha = 200 - j * 18;
                if (alpha <= 0) break;
                Color c = Color::FromArgb(alpha, _fg.R, _fg.G, _fg.B);
                String^ ch2 = _chars->Substring(_rnd->Next(0, _chars->Length), 1);
                SolidBrush^ b = gcnew SolidBrush(c);
                g->DrawString(ch2, _font, b, static_cast<float>(i * _colWidth), static_cast<float>(_y[i] - j * 18));
                delete b;
            }
        }
    }
}
