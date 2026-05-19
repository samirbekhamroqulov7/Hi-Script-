#pragma once
// =============================================================
// Hi Script! — Timeline для последовательных анимаций.
// Позволяет описать сценарий: tween1 → пауза → tween2 → callback.
// =============================================================

#include "AnimationEngine.h"

using namespace System;
using namespace System::Collections::Generic;

namespace HiScript {

    private ref class TimelineStep {
    public:
        property float From;
        property float To;
        property int   DurationMs;
        property EasingType Easing;
        property Action<float>^ OnUpdate;
        property Action^ OnComplete;
        property int    DelayMs;     // пауза перед стартом
    };

    public ref class Timeline {
    public:
        Timeline() {
            _steps = gcnew List<TimelineStep^>();
            _running = false;
        }

        // Добавить шаг анимации.
        Timeline^ Add(float from, float to, int durationMs, EasingType easing,
                      Action<float>^ onUpdate);

        // Добавить шаг с callback по завершении.
        Timeline^ Add(float from, float to, int durationMs, EasingType easing,
                      Action<float>^ onUpdate, Action^ onComplete);

        // Добавить паузу.
        Timeline^ Wait(int ms);

        // Добавить простой callback.
        Timeline^ Then(Action^ action);

        // Запустить timeline.
        void Play();

        // Прервать.
        void Stop();

    private:
        List<TimelineStep^>^ _steps;
        bool _running;
        int _currentIndex;
        void RunNext();
    };
}
