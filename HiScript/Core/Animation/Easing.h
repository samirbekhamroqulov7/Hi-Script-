#pragma once
// =============================================================
// Hi Script! — функции easing (плавности) для анимаций.
// Все функции принимают t ∈ [0, 1] и возвращают [0, 1].
// =============================================================

using namespace System;

namespace HiScript {

    public enum class EasingType {
        Linear,
        EaseInQuad, EaseOutQuad, EaseInOutQuad,
        EaseInCubic, EaseOutCubic, EaseInOutCubic,
        EaseInQuart, EaseOutQuart, EaseInOutQuart,
        EaseInExpo, EaseOutExpo, EaseInOutExpo,
        EaseInElastic, EaseOutElastic, EaseInOutElastic,
        EaseInBack, EaseOutBack, EaseInOutBack,
        EaseInBounce, EaseOutBounce, EaseInOutBounce
    };

    public ref class Easing abstract sealed {
    public:
        static float Apply(EasingType type, float t);

        // Базовые
        static float Linear(float t)         { return t; }

        // Quad
        static float InQuad(float t)         { return t * t; }
        static float OutQuad(float t)        { return 1.0f - (1.0f - t) * (1.0f - t); }
        static float InOutQuad(float t)      { return t < 0.5f ? 2.0f * t * t : 1.0f - (float)Math::Pow(-2.0f * t + 2.0f, 2) / 2.0f; }

        // Cubic
        static float InCubic(float t)        { return t * t * t; }
        static float OutCubic(float t)       { float u = 1.0f - t; return 1.0f - u * u * u; }
        static float InOutCubic(float t)     { return t < 0.5f ? 4.0f * t * t * t : 1.0f - (float)Math::Pow(-2.0f * t + 2.0f, 3) / 2.0f; }

        // Quart
        static float InQuart(float t)        { return t * t * t * t; }
        static float OutQuart(float t)       { float u = 1.0f - t; return 1.0f - u * u * u * u; }
        static float InOutQuart(float t)     { return t < 0.5f ? 8.0f * t * t * t * t : 1.0f - (float)Math::Pow(-2.0f * t + 2.0f, 4) / 2.0f; }

        // Expo
        static float InExpo(float t)         { return t == 0.0f ? 0.0f : (float)Math::Pow(2, 10 * t - 10); }
        static float OutExpo(float t)        { return t == 1.0f ? 1.0f : 1.0f - (float)Math::Pow(2, -10 * t); }
        static float InOutExpo(float t);

        // Elastic
        static float InElastic(float t);
        static float OutElastic(float t);
        static float InOutElastic(float t);

        // Back
        static float InBack(float t);
        static float OutBack(float t);
        static float InOutBack(float t);

        // Bounce
        static float OutBounce(float t);
        static float InBounce(float t)       { return 1.0f - OutBounce(1.0f - t); }
        static float InOutBounce(float t)    { return t < 0.5f ? (1.0f - OutBounce(1.0f - 2.0f * t)) / 2.0f : (1.0f + OutBounce(2.0f * t - 1.0f)) / 2.0f; }
    };
}
