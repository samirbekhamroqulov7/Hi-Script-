#pragma once
// =============================================================
// Hi Script! — стеклянная панель (glass morphism).
// Полупрозрачный fill + gradient border + тень.
// Заменитель обычного Panel для модерн-форм.
// =============================================================

#include "../../Core/Effects/GlassMorphism.h"

using namespace System;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace System::Windows::Forms;

namespace HiScript {

    public ref class GlassPanel : public Panel {
    public:
        GlassPanel();

        property int   CornerRadius { int get() { return _radius; } void set(int v) { _radius = v; Invalidate(); } }
        property int   FillAlpha    { int get() { return _fillAlpha; } void set(int v) { _fillAlpha = v; Invalidate(); } }
        property Color FillTint     { Color get() { return _fillTint; } void set(Color v) { _fillTint = v; Invalidate(); } }
        property Color BorderTint   { Color get() { return _borderTint; } void set(Color v) { _borderTint = v; Invalidate(); } }
        property int   BorderAlpha  { int get() { return _borderAlpha; } void set(int v) { _borderAlpha = v; Invalidate(); } }
        property float BorderWidth  { float get() { return _borderWidth; } void set(float v) { _borderWidth = v; Invalidate(); } }
        property int   ShadowAlpha  { int get() { return _shadowAlpha; } void set(int v) { _shadowAlpha = v; Invalidate(); } }
        property int   ShadowOffsetY{ int get() { return _shadowOffset; } void set(int v) { _shadowOffset = v; Invalidate(); } }

    protected:
        void OnPaint(PaintEventArgs^ e) override;
        void OnPaintBackground(PaintEventArgs^ e) override;
        void OnResize(EventArgs^ e) override;

    private:
        int   _radius;
        int   _fillAlpha;
        Color _fillTint;
        Color _borderTint;
        int   _borderAlpha;
        float _borderWidth;
        int   _shadowAlpha;
        int   _shadowOffset;
    };
}
