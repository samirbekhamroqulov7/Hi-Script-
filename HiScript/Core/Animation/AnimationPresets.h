#pragma once
// =============================================================
// Hi Script! — готовые пресеты анимаций для часто используемых
// сценариев: fade in/out, slide in, scale pulse, shake, и т.д.
// =============================================================

#include "AnimationEngine.h"
#include "Timeline.h"

using namespace System;
using namespace System::Drawing;
using namespace System::Windows::Forms;

namespace HiScript {

    public ref class AnimationPresets abstract sealed {
    public:
        // Плавное появление контрола (изменение Opacity через перерисовку).
        // ctrl должен поддерживать прозрачность (BackColor::Transparent).
        static void FadeIn(Control^ ctrl, int durationMs);
        static void FadeOut(Control^ ctrl, int durationMs);
        static void FadeOut(Control^ ctrl, int durationMs, Action^ onComplete);

        // Slide in с заданного смещения.
        static void SlideInFromTop(Control^ ctrl, int distancePx, int durationMs);
        static void SlideInFromBottom(Control^ ctrl, int distancePx, int durationMs);
        static void SlideInFromLeft(Control^ ctrl, int distancePx, int durationMs);
        static void SlideInFromRight(Control^ ctrl, int distancePx, int durationMs);

        // Пульсирующий scale (1.0 → 1.05 → 1.0 в цикле).
        static void PulseScale(Control^ ctrl, float minScale, float maxScale, int durationMs);

        // Shake (для error state у ModernTextBox).
        static void Shake(Control^ ctrl, int intensityPx, int durationMs);

        // Animated counter: 0 → finalValue с easing.
        // callback вызывается с текущим целым значением.
        static void Counter(int from, int to, int durationMs, Action<int>^ onUpdate);
        static void Counter(int from, int to, int durationMs, EasingType easing, Action<int>^ onUpdate);

        // Typing effect: посимвольный вывод строки.
        // callback вызывается с накопленной строкой.
        static void TypeText(String^ fullText, int durationMs, Action<String^>^ onUpdate);
    };
}
