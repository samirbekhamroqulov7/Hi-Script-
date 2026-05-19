#pragma once
// =============================================================
// Hi Script! — утилиты работы с цветом (HSL, gradient, blend).
// Разработчики: Hamroqulov Samirbek, Avezjanov Bobur, Sultonov Husan
// =============================================================

using namespace System;
using namespace System::Drawing;

namespace HiScript {

    public ref class ColorUtils abstract sealed {
    public:
        // Линейная интерполяция между двумя цветами.
        static Color Lerp(Color a, Color b, float t) {
            if (t < 0.0f) t = 0.0f;
            if (t > 1.0f) t = 1.0f;
            int A = (int)(a.A + (b.A - a.A) * t);
            int R = (int)(a.R + (b.R - a.R) * t);
            int G = (int)(a.G + (b.G - a.G) * t);
            int B = (int)(a.B + (b.B - a.B) * t);
            return Color::FromArgb(A, R, G, B);
        }

        // Тот же цвет, но с заданной альфой [0..255].
        static Color WithAlpha(Color c, int alpha) {
            if (alpha < 0) alpha = 0;
            if (alpha > 255) alpha = 255;
            return Color::FromArgb(alpha, c.R, c.G, c.B);
        }

        // Тот же цвет с альфой 0..1.
        static Color WithOpacity(Color c, float opacity) {
            return WithAlpha(c, (int)(255.0f * opacity));
        }

        // Затемнение/осветление по фактору [-1..1].
        static Color Tint(Color c, float factor) {
            if (factor > 0) {
                int R = (int)(c.R + (255 - c.R) * factor);
                int G = (int)(c.G + (255 - c.G) * factor);
                int B = (int)(c.B + (255 - c.B) * factor);
                return Color::FromArgb(c.A, R, G, B);
            } else {
                float f = 1.0f + factor;
                if (f < 0) f = 0;
                int R = (int)(c.R * f);
                int G = (int)(c.G * f);
                int B = (int)(c.B * f);
                return Color::FromArgb(c.A, R, G, B);
            }
        }

        // Преобразование HSL → RGB. h:[0..360), s:[0..1], l:[0..1].
        static Color FromHsl(float h, float s, float l) {
            h = (float)Math::IEEERemainder(h, 360.0f);
            if (h < 0) h += 360.0f;
            if (s < 0) s = 0;
            if (s > 1) s = 1;
            if (l < 0) l = 0;
            if (l > 1) l = 1;
            float c = (1.0f - (float)Math::Abs(2.0f * l - 1.0f)) * s;
            float hp = h / 60.0f;
            float x = c * (1.0f - (float)Math::Abs(Math::IEEERemainder(hp, 2.0) - 1.0));
            float r1 = 0, g1 = 0, b1 = 0;
            if (hp < 1)      { r1 = c; g1 = x; b1 = 0; }
            else if (hp < 2) { r1 = x; g1 = c; b1 = 0; }
            else if (hp < 3) { r1 = 0; g1 = c; b1 = x; }
            else if (hp < 4) { r1 = 0; g1 = x; b1 = c; }
            else if (hp < 5) { r1 = x; g1 = 0; b1 = c; }
            else             { r1 = c; g1 = 0; b1 = x; }
            float m = l - c / 2.0f;
            int R = (int)((r1 + m) * 255.0f);
            int G = (int)((g1 + m) * 255.0f);
            int B = (int)((b1 + m) * 255.0f);
            if (R < 0) R = 0; if (R > 255) R = 255;
            if (G < 0) G = 0; if (G > 255) G = 255;
            if (B < 0) B = 0; if (B > 255) B = 255;
            return Color::FromArgb(255, R, G, B);
        }

        // Парсинг HEX-строки в Color (#RRGGBB или #AARRGGBB).
        static Color ParseHex(String^ hex) {
            if (String::IsNullOrEmpty(hex)) return Color::Transparent;
            String^ s = hex->TrimStart('#');
            try {
                if (s->Length == 6) {
                    int r = Convert::ToInt32(s->Substring(0, 2), 16);
                    int g = Convert::ToInt32(s->Substring(2, 2), 16);
                    int b = Convert::ToInt32(s->Substring(4, 2), 16);
                    return Color::FromArgb(255, r, g, b);
                }
                if (s->Length == 8) {
                    int a = Convert::ToInt32(s->Substring(0, 2), 16);
                    int r = Convert::ToInt32(s->Substring(2, 2), 16);
                    int g = Convert::ToInt32(s->Substring(4, 2), 16);
                    int b = Convert::ToInt32(s->Substring(6, 2), 16);
                    return Color::FromArgb(a, r, g, b);
                }
            } catch (...) {}
            return Color::Transparent;
        }
    };
}
