#pragma once
// =============================================================
// Hi Script! — современная кнопка с 4 стилями (Primary, Secondary,
// Danger, Ghost), ripple-эффектом, badge и loading-спиннером.
// =============================================================

#include "../../Core/Effects/RippleEffect.h"

using namespace System;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace System::Windows::Forms;

namespace HiScript {

    public enum class ModernButtonStyle {
        Primary, Secondary, Danger, Ghost
    };

    public ref class ModernButton : public Control {
    public:
        ModernButton();

        property ModernButtonStyle Style { ModernButtonStyle get() { return _style; } void set(ModernButtonStyle v) { _style = v; Invalidate(); } }
        property Color GlowColor      { Color get() { return _glow; } void set(Color v) { _glow = v; Invalidate(); } }
        property float GlowIntensity  { float get() { return _intensity; } void set(float v) { _intensity = v; Invalidate(); } }
        property int   CornerRadius   { int get() { return _radius; } void set(int v) { _radius = v; Invalidate(); } }
        property String^ Icon         { String^ get() { return _icon; } void set(String^ v) { _icon = v; Invalidate(); } }
        property String^ Badge        { String^ get() { return _badge; } void set(String^ v) { _badge = v; Invalidate(); } }
        property bool IsLoading       { bool get() { return _loading; } void set(bool v) { _loading = v; Invalidate(); } }

    protected:
        void OnPaint(PaintEventArgs^ e) override;
        void OnMouseEnter(EventArgs^ e) override;
        void OnMouseLeave(EventArgs^ e) override;
        void OnMouseDown(MouseEventArgs^ e) override;
        void OnMouseUp(MouseEventArgs^ e) override;
        void OnEnabledChanged(EventArgs^ e) override;
        void OnResize(EventArgs^ e) override;

    private:
        ModernButtonStyle _style;
        Color _glow;
        float _intensity;
        int   _radius;
        bool  _hovered;
        bool  _pressed;
        String^ _icon;
        String^ _badge;
        bool  _loading;
        float _scale;
        float _spinnerAngle;
        RippleLayer^ _ripples;

        void OnGlobalTick(Object^ sender, EventArgs^ e);
        void DrawSpinner(Graphics^ g, Rectangle rect);
        void DrawBadge(Graphics^ g, Rectangle rect);
        Color FillColor();
        Color TextColor();
    };
}
