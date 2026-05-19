#include "Timeline.h"

namespace HiScript {

    Timeline^ Timeline::Add(float from, float to, int durationMs, EasingType easing,
                            Action<float>^ onUpdate) {
        return Add(from, to, durationMs, easing, onUpdate, nullptr);
    }

    Timeline^ Timeline::Add(float from, float to, int durationMs, EasingType easing,
                            Action<float>^ onUpdate, Action^ onComplete) {
        TimelineStep^ s = gcnew TimelineStep();
        s->From = from;
        s->To = to;
        s->DurationMs = durationMs;
        s->Easing = easing;
        s->OnUpdate = onUpdate;
        s->OnComplete = onComplete;
        s->DelayMs = 0;
        _steps->Add(s);
        return this;
    }

    Timeline^ Timeline::Wait(int ms) {
        TimelineStep^ s = gcnew TimelineStep();
        s->DurationMs = 0;
        s->DelayMs = ms;
        _steps->Add(s);
        return this;
    }

    Timeline^ Timeline::Then(Action^ action) {
        TimelineStep^ s = gcnew TimelineStep();
        s->DurationMs = 0;
        s->OnComplete = action;
        _steps->Add(s);
        return this;
    }

    void Timeline::Play() {
        if (_running) return;
        _running = true;
        _currentIndex = 0;
        RunNext();
    }

    void Timeline::Stop() {
        _running = false;
    }

    void Timeline::RunNext() {
        if (!_running) return;
        if (_currentIndex >= _steps->Count) {
            _running = false;
            return;
        }
        TimelineStep^ step = _steps[_currentIndex++];

        Action^ runStep = gcnew Action(this, &Timeline::RunNext);

        if (step->DelayMs > 0) {
            // Реализуем паузу как пустой tween, который не вызывает OnUpdate.
            AnimationEngine::Animate(0.0f, 1.0f, step->DelayMs, EasingType::Linear,
                nullptr, runStep);
            return;
        }

        if (step->DurationMs > 0 && step->OnUpdate != nullptr) {
            AnimationEngine::Animate(
                step->From, step->To, step->DurationMs, step->Easing,
                step->OnUpdate, runStep);
        } else {
            if (step->OnComplete != nullptr) {
                try { step->OnComplete(); } catch (...) {}
            }
            RunNext();
        }
    }
}
