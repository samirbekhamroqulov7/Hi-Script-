#include "Easing.h"

namespace HiScript {

    float Easing::Apply(EasingType type, float t) {
        if (t < 0.0f) t = 0.0f;
        if (t > 1.0f) t = 1.0f;
        switch (type) {
            case EasingType::Linear:        return Linear(t);
            case EasingType::EaseInQuad:    return InQuad(t);
            case EasingType::EaseOutQuad:   return OutQuad(t);
            case EasingType::EaseInOutQuad: return InOutQuad(t);
            case EasingType::EaseInCubic:   return InCubic(t);
            case EasingType::EaseOutCubic:  return OutCubic(t);
            case EasingType::EaseInOutCubic:return InOutCubic(t);
            case EasingType::EaseInQuart:   return InQuart(t);
            case EasingType::EaseOutQuart:  return OutQuart(t);
            case EasingType::EaseInOutQuart:return InOutQuart(t);
            case EasingType::EaseInExpo:    return InExpo(t);
            case EasingType::EaseOutExpo:   return OutExpo(t);
            case EasingType::EaseInOutExpo: return InOutExpo(t);
            case EasingType::EaseInElastic: return InElastic(t);
            case EasingType::EaseOutElastic:return OutElastic(t);
            case EasingType::EaseInOutElastic: return InOutElastic(t);
            case EasingType::EaseInBack:    return InBack(t);
            case EasingType::EaseOutBack:   return OutBack(t);
            case EasingType::EaseInOutBack: return InOutBack(t);
            case EasingType::EaseInBounce:  return InBounce(t);
            case EasingType::EaseOutBounce: return OutBounce(t);
            case EasingType::EaseInOutBounce: return InOutBounce(t);
        }
        return t;
    }

    float Easing::InOutExpo(float t) {
        if (t == 0.0f) return 0.0f;
        if (t == 1.0f) return 1.0f;
        return t < 0.5f
            ? (float)Math::Pow(2, 20 * t - 10) / 2.0f
            : (2.0f - (float)Math::Pow(2, -20 * t + 10)) / 2.0f;
    }

    float Easing::InElastic(float t) {
        if (t == 0.0f) return 0.0f;
        if (t == 1.0f) return 1.0f;
        const float c4 = (2.0f * 3.14159265f) / 3.0f;
        return -(float)Math::Pow(2, 10 * t - 10) * (float)Math::Sin((t * 10.0f - 10.75f) * c4);
    }

    float Easing::OutElastic(float t) {
        if (t == 0.0f) return 0.0f;
        if (t == 1.0f) return 1.0f;
        const float c4 = (2.0f * 3.14159265f) / 3.0f;
        return (float)Math::Pow(2, -10 * t) * (float)Math::Sin((t * 10.0f - 0.75f) * c4) + 1.0f;
    }

    float Easing::InOutElastic(float t) {
        if (t == 0.0f) return 0.0f;
        if (t == 1.0f) return 1.0f;
        const float c5 = (2.0f * 3.14159265f) / 4.5f;
        return t < 0.5f
            ? -((float)Math::Pow(2, 20 * t - 10) * (float)Math::Sin((20 * t - 11.125f) * c5)) / 2.0f
            : ((float)Math::Pow(2, -20 * t + 10) * (float)Math::Sin((20 * t - 11.125f) * c5)) / 2.0f + 1.0f;
    }

    float Easing::InBack(float t) {
        const float c1 = 1.70158f;
        const float c3 = c1 + 1.0f;
        return c3 * t * t * t - c1 * t * t;
    }

    float Easing::OutBack(float t) {
        const float c1 = 1.70158f;
        const float c3 = c1 + 1.0f;
        return 1.0f + c3 * (float)Math::Pow(t - 1.0f, 3) + c1 * (float)Math::Pow(t - 1.0f, 2);
    }

    float Easing::InOutBack(float t) {
        const float c1 = 1.70158f;
        const float c2 = c1 * 1.525f;
        return t < 0.5f
            ? ((float)Math::Pow(2 * t, 2) * ((c2 + 1) * 2 * t - c2)) / 2.0f
            : ((float)Math::Pow(2 * t - 2, 2) * ((c2 + 1) * (t * 2 - 2) + c2) + 2) / 2.0f;
    }

    float Easing::OutBounce(float t) {
        const float n1 = 7.5625f;
        const float d1 = 2.75f;
        if (t < 1.0f / d1)        return n1 * t * t;
        else if (t < 2.0f / d1)   { t -= 1.5f / d1; return n1 * t * t + 0.75f; }
        else if (t < 2.5f / d1)   { t -= 2.25f / d1; return n1 * t * t + 0.9375f; }
        else                       { t -= 2.625f / d1; return n1 * t * t + 0.984375f; }
    }
}
