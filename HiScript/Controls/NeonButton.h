#pragma once
// =============================================================
// Hi Script! — кастомная кнопка с неоновым свечением.
// =============================================================

using namespace System;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace System::Windows::Forms;

namespace HiScript {

    public ref class NeonButton : public Control {
    public:
        NeonButton();

        property Color GlowColor { Color get() { return _glow; } void set(Color v) { _glow = v; Invalidate(); } }
        property int CornerRadius { int get() { return _radius; } void set(int v) { _radius = v; Invalidate(); } }
        property bool IconLeft { bool get() { return _iconLeft; } void set(bool v) { _iconLeft = v; Invalidate(); } }
        property String^ Glyph { String^ get() { return _glyph; } void set(String^ v) { _glyph = v; Invalidate(); } }

    protected:
        void OnPaint(PaintEventArgs^ e) override;
        void OnMouseEnter(EventArgs^ e) override;
        void OnMouseLeave(EventArgs^ e) override;
        void OnMouseDown(MouseEventArgs^ e) override;
        void OnMouseUp(MouseEventArgs^ e) override;
        void OnEnabledChanged(EventArgs^ e) override;
        void OnResize(EventArgs^ e) override;

    private:
        Color _glow;
        int _radius;
        bool _hovered;
        bool _pressed;
        bool _iconLeft;
        String^ _glyph;
        float _intensity;
        void OnGlobalTick(Object^ sender, EventArgs^ e);
        static GraphicsPath^ RoundedRect(Rectangle r, int radius);
    };
}
