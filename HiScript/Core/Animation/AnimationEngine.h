#pragma once
// =============================================================
// Hi Script! — глобальный движок анимаций.
// Tweens между float значениями с easing-функциями.
// Регистрируется в TimerService и обновляется на каждом тике.
// Использование:
//   AnimationEngine::Tween(0.0f, 1.0f, 800, EasingType::EaseOutCubic,
//       gcnew Action<float>(this, &MyForm::OnAnimUpdate));
// =============================================================

#include "Easing.h"

using namespace System;
using namespace System::Collections::Generic;

namespace HiScript {

    public delegate void AnimationCallback(float value);

    public ref class Tween {
    public:
        property float From;
        property float To;
        property int   DurationMs;
        property EasingType Easing;
        property Action<float>^ OnUpdate;
        property Action^ OnComplete;
        property bool IsComplete;
        property bool Loop;
        property bool PingPong;

        DateTime StartTime;
        bool _reversed;

        Tween() {
            From = 0.0f;
            To = 1.0f;
            DurationMs = 300;
            Easing = EasingType::EaseOutCubic;
            IsComplete = false;
            Loop = false;
            PingPong = false;
            StartTime = DateTime::Now;
            _reversed = false;
        }

        // Текущее значение по прошедшему времени.
        float Sample(DateTime now);
    };

    public ref class AnimationEngine abstract sealed {
    public:
        static void Start();
        static void Stop();

        // Создать tween и добавить в очередь.
        static Tween^ Animate(
            float from,
            float to,
            int durationMs,
            EasingType easing,
            Action<float>^ onUpdate);

        // Создать tween с callback по завершению.
        static Tween^ Animate(
            float from,
            float to,
            int durationMs,
            EasingType easing,
            Action<float>^ onUpdate,
            Action^ onComplete);

        // Зацикленный tween (бесконечный).
        static Tween^ Loop(
            float from,
            float to,
            int durationMs,
            EasingType easing,
            Action<float>^ onUpdate,
            bool pingPong);

        // Удалить tween.
        static void Cancel(Tween^ tween);

        // Очистить все tweens.
        static void CancelAll();

    private:
        static List<Tween^>^ _tweens;
        static bool _running;
        static void OnTick(Object^ sender, EventArgs^ e);
    };
}
