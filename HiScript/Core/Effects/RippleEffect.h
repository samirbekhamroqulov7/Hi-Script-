#pragma once
// =============================================================
// Hi Script! — Ripple эффект (кольцо при клике).
// Прикрепляется к Control и отрисовывается поверх в OnPaint.
// =============================================================

using namespace System;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace System::Collections::Generic;

namespace HiScript {

    private ref class Ripple {
    public:
        Point  Origin;
        DateTime StartTime;
        Color  Color;
        int    DurationMs;
        int    MaxRadius;
        bool IsAlive(DateTime now) {
            return (now - StartTime).TotalMilliseconds < DurationMs;
        }
        float Progress(DateTime now) {
            float t = (float)((now - StartTime).TotalMilliseconds / (double)DurationMs);
            if (t < 0) t = 0; if (t > 1) t = 1;
            return t;
        }
    };

    public ref class RippleLayer {
    public:
        RippleLayer() {
            _ripples = gcnew List<Ripple^>(4);
        }

        // Добавить новый ripple от точки клика.
        void Spawn(Point origin, Color color, int durationMs, int maxRadius);

        // Отрисовать активные ripples в g (предполагается clip = ClientRectangle).
        void Render(Graphics^ g, Rectangle clientRect);

        // Есть ли активные эффекты (для решения, нужна ли перерисовка).
        bool HasActive();

    private:
        List<Ripple^>^ _ripples;
    };
}
