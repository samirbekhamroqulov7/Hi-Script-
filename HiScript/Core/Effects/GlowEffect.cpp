#include "GlowEffect.h"
#include "../Utilities/ColorUtils.h"

namespace HiScript {

    void GlowEffect::Draw(Graphics^ g, GraphicsPath^ path, Color color,
                          float intensity, int layers, int spread) {
        if (g == nullptr || path == nullptr) return;
        if (intensity <= 0.01f || layers <= 0) return;
        if (intensity > 1.0f) intensity = 1.0f;
        if (layers > 12) layers = 12;

        SmoothingMode prev = g->SmoothingMode;
        g->SmoothingMode = SmoothingMode::AntiAlias;

        for (int i = layers; i >= 1; i--) {
            int alpha = (int)(intensity * 32.0f * (layers + 1 - i) / layers);
            if (alpha <= 0) continue;
            if (alpha > 255) alpha = 255;
            float w = 1.5f + i * 1.0f;
            Pen^ pen = gcnew Pen(ColorUtils::WithAlpha(color, alpha), w);
            pen->LineJoin = LineJoin::Round;
            // Делаем path шире через offset (с помощью масштабирования рамки):
            // Простой подход — рисуем тот же path с большей шириной пера.
            g->DrawPath(pen, path);
            delete pen;
        }
        g->SmoothingMode = prev;
    }

    void GlowEffect::DrawText(Graphics^ g, String^ text, System::Drawing::Font^ font,
                              Rectangle bounds, StringFormat^ format,
                              Color textColor, Color glowColor,
                              float intensity, int layers) {
        if (g == nullptr || String::IsNullOrEmpty(text)) return;
        if (intensity > 1.0f) intensity = 1.0f;
        if (intensity > 0.01f) {
            for (int i = layers; i >= 1; i--) {
                int alpha = (int)(intensity * 22.0f * (layers + 1 - i) / layers);
                if (alpha <= 0) continue;
                SolidBrush^ glow = gcnew SolidBrush(ColorUtils::WithAlpha(glowColor, alpha));
                for (int dx = -i; dx <= i; dx += i) {
                    for (int dy = -i; dy <= i; dy += i) {
                        Rectangle r(bounds.X + dx, bounds.Y + dy, bounds.Width, bounds.Height);
                        g->DrawString(text, font, glow, r, format);
                    }
                }
                delete glow;
            }
        }
        SolidBrush^ tb = gcnew SolidBrush(textColor);
        g->DrawString(text, font, tb, bounds, format);
        delete tb;
    }
}
