#pragma once
// =============================================================
// Hi Script! — математические утилиты для анимаций и эффектов.
// Разработчики: Hamroqulov Samirbek, Avezjanov Bobur, Sultonov Husan
// =============================================================

using namespace System;
using namespace System::Drawing;

namespace HiScript {

    public ref class MathUtils abstract sealed {
    public:
        // Линейная интерполяция: a + (b-a) * t
        static float Lerp(float a, float b, float t) {
            return a + (b - a) * t;
        }

        // Ограничение значения в диапазоне [min, max].
        static float Clamp(float v, float min, float max) {
            if (v < min) return min;
            if (v > max) return max;
            return v;
        }

        static int Clamp(int v, int min, int max) {
            if (v < min) return min;
            if (v > max) return max;
            return v;
        }

        // Smoothstep: гладкая интерполяция Hermite.
        static float SmoothStep(float edge0, float edge1, float x) {
            float t = Clamp((x - edge0) / (edge1 - edge0), 0.0f, 1.0f);
            return t * t * (3.0f - 2.0f * t);
        }

        // Расстояние между двумя точками.
        static float Distance(PointF a, PointF b) {
            float dx = a.X - b.X;
            float dy = a.Y - b.Y;
            return (float)Math::Sqrt(dx * dx + dy * dy);
        }

        // Угол между точкой a и b в радианах.
        static float Angle(PointF a, PointF b) {
            return (float)Math::Atan2(b.Y - a.Y, b.X - a.X);
        }

        // Случайное float в диапазоне [min, max).
        static float RandRange(Random^ rng, float min, float max) {
            return min + (float)rng->NextDouble() * (max - min);
        }

        // Перевод градусов в радианы и обратно.
        static float DegToRad(float deg) { return deg * 3.14159265f / 180.0f; }
        static float RadToDeg(float rad) { return rad * 180.0f / 3.14159265f; }

        // Wrap значения в диапазон [0, max).
        static float Wrap(float value, float max) {
            float r = (float)Math::IEEERemainder(value, max);
            if (r < 0) r += max;
            return r;
        }
    };
}
