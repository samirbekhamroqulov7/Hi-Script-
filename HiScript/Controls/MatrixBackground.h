#pragma once
// =============================================================
// Hi Script! — анимированный "матричный дождь" фон.
// =============================================================

using namespace System;
using namespace System::Drawing;
using namespace System::Windows::Forms;

namespace HiScript {

    public ref class MatrixBackground : public Control {
    public:
        MatrixBackground();

        property Color Foreground  { Color get() { return _fg; }  void set(Color v) { _fg = v; Invalidate(); } }
        property Color Highlight   { Color get() { return _hi; }  void set(Color v) { _hi = v; Invalidate(); } }
        property String^ Charset   { String^ get() { return _chars; } void set(String^ v) { _chars = v; } }
        property int   ColumnWidth { int   get() { return _colWidth; } void set(int v) { _colWidth = v; ResetColumns(); } }

    protected:
        void OnPaint(PaintEventArgs^ e) override;
        void OnResize(EventArgs^ e) override;

    private:
        Color _fg;
        Color _hi;
        String^ _chars;
        int _colWidth;
        array<int>^ _y;
        array<int>^ _speed;
        Random^ _rnd;
        System::Drawing::Font^ _font;
        void ResetColumns();
        void OnGlobalTick(Object^ sender, EventArgs^ e);
    };
}
