#pragma once
// =============================================================
// Hi Script! — рендер "стеклянной" поверхности.
// Полупрозрачный fill + blurред backdrop + gradient border.
// Простая GDI+ имитация (без backdrop blur).
// =============================================================

using namespace System;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;

namespace HiScript {

    public value struct GlassStyle {
        Color FillColor;
        int   FillAlpha;            // 0..255 (рекомендуется 30..60)
        Color BorderColor;
        int   BorderAlpha;
        float BorderWidth;
        int   CornerRadius;
        int   ShadowAlpha;          // тень снизу
        int   ShadowOffsetY;
    };

    public ref class GlassMorphism abstract sealed {
    public:
        // Возвращает GraphicsPath со скруглёнными углами.
        static GraphicsPath^ RoundedRect(Rectangle r, int radius);

        // Дефолтный стиль (тёмная стеклянная панель).
        static GlassStyle DefaultDark();

        // Светлый стиль.
        static GlassStyle DefaultLight();

        // Цветной стиль с заданным акцентным цветом.
        static GlassStyle Colored(Color accent);

        // Рисует glass-панель на g по rect с заданным стилем.
        static void Draw(Graphics^ g, Rectangle rect, GlassStyle style);
    };
}
