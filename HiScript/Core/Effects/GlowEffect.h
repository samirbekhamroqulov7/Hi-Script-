#pragma once
// =============================================================
// Hi Script! — рендер glow (свечение) вокруг GraphicsPath.
// Используется в кнопках, карточках, полях ввода в focused state.
// =============================================================

using namespace System;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;

namespace HiScript {

    public ref class GlowEffect abstract sealed {
    public:
        // Рисует glow вокруг path с заданным цветом и интенсивностью.
        // intensity: 0..1 — общий уровень свечения.
        // layers: количество "колец" свечения (3..8).
        // spread: радиус свечения в пикселях.
        static void Draw(Graphics^ g, GraphicsPath^ path, Color color, float intensity, int layers, int spread);

        // Glow для текста.
        static void DrawText(Graphics^ g, String^ text, System::Drawing::Font^ font,
                              Rectangle bounds, StringFormat^ format,
                              Color textColor, Color glowColor,
                              float intensity, int layers);
    };
}
