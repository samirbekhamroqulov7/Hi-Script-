#pragma once
// =============================================================
// Hi Script! — карточка с эффектами (FluidCard).
// Расширяет GlassPanel: 3D-tilt при наведении, glow, elevation.
// =============================================================

#include "GlassPanel.h"

using namespace System;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace System::Windows::Forms;

namespace HiScript {

    public ref class FluidCard : public GlassPanel {
    public:
        FluidCard();

        property bool  EnableTilt        { bool get() { return _enableTilt; } void set(bool v) { _enableTilt = v; Invalidate(); } }
        property float TiltIntensity     { float get() { return _tiltIntensity; } void set(float v) { _tiltIntensity = v; Invalidate(); } }
        property Color GlowColor         { Color get() { return _glowColor; } void set(Color v) { _glowColor = v; Invalidate(); } }
        property float GlowIntensity     { float get() { return _glowIntensity; } void set(float v) { _glowIntensity = v; Invalidate(); } }
        property int   ElevationOnHover  { int get() { return _elevation; } void set(int v) { _elevation = v; Invalidate(); } }
        property bool  IsSelected        { bool get() { return _selected; } void set(bool v) { _selected = v; Invalidate(); } }

    protected:
        void OnPaint(PaintEventArgs^ e) override;
        void OnMouseEnter(EventArgs^ e) override;
        void OnMouseLeave(EventArgs^ e) override;
        void OnMouseMove(MouseEventArgs^ e) override;

    private:
        bool  _hovered;
        bool  _enableTilt;
        float _tiltIntensity;
        Color _glowColor;
        float _glowIntensity;
        int   _elevation;
        bool  _selected;
        Point _mousePos;
        float _hoverProgress;

        void OnGlobalTick(Object^ sender, EventArgs^ e);
    };
}
