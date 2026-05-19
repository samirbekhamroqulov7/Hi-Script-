#include "AnimationEngine.h"
#include "../../Services/TimerService.h"

namespace HiScript {

    float Tween::Sample(DateTime now) {
        if (DurationMs <= 0) {
            IsComplete = true;
            return To;
        }
        TimeSpan elapsed = now - StartTime;
        float t = (float)elapsed.TotalMilliseconds / (float)DurationMs;

        if (t >= 1.0f) {
            if (Loop) {
                StartTime = now;
                if (PingPong) {
                    _reversed = !_reversed;
                }
                t = 0.0f;
            } else {
                IsComplete = true;
                t = 1.0f;
            }
        }

        float eased = HiScript::Easing::Apply(this->Easing, t);
        if (_reversed) eased = 1.0f - eased;
        return From + (To - From) * eased;
    }

    void AnimationEngine::Start() {
        if (_running) return;
        _tweens = gcnew List<Tween^>(32);
        _running = true;
        TimerService::Tick += gcnew EventHandler(&AnimationEngine::OnTick);
    }

    void AnimationEngine::Stop() {
        _running = false;
        if (_tweens != nullptr) _tweens->Clear();
    }

    Tween^ AnimationEngine::Animate(
        float from, float to, int durationMs, EasingType easing,
        Action<float>^ onUpdate)
    {
        return Animate(from, to, durationMs, easing, onUpdate, nullptr);
    }

    Tween^ AnimationEngine::Animate(
        float from, float to, int durationMs, EasingType easing,
        Action<float>^ onUpdate, Action^ onComplete)
    {
        if (_tweens == nullptr) Start();
        Tween^ t = gcnew Tween();
        t->From = from;
        t->To = to;
        t->DurationMs = durationMs;
        t->Easing = easing;
        t->OnUpdate = onUpdate;
        t->OnComplete = onComplete;
        t->StartTime = DateTime::Now;
        _tweens->Add(t);
        return t;
    }

    Tween^ AnimationEngine::Loop(
        float from, float to, int durationMs, EasingType easing,
        Action<float>^ onUpdate, bool pingPong)
    {
        if (_tweens == nullptr) Start();
        Tween^ t = gcnew Tween();
        t->From = from;
        t->To = to;
        t->DurationMs = durationMs;
        t->Easing = easing;
        t->OnUpdate = onUpdate;
        t->Loop = true;
        t->PingPong = pingPong;
        t->StartTime = DateTime::Now;
        _tweens->Add(t);
        return t;
    }

    void AnimationEngine::Cancel(Tween^ tween) {
        if (_tweens == nullptr || tween == nullptr) return;
        _tweens->Remove(tween);
    }

    void AnimationEngine::CancelAll() {
        if (_tweens != nullptr) _tweens->Clear();
    }

    void AnimationEngine::OnTick(Object^ /*sender*/, EventArgs^ /*e*/) {
        if (!_running || _tweens == nullptr) return;
        if (_tweens->Count == 0) return;
        DateTime now = DateTime::Now;

        // Снимок для безопасной итерации (в callback может удалиться tween).
        array<Tween^>^ snapshot = _tweens->ToArray();
        for each (Tween^ t in snapshot) {
            if (t == nullptr) continue;
            float v = t->Sample(now);
            if (t->OnUpdate != nullptr) {
                try { t->OnUpdate(v); } catch (...) {}
            }
            if (t->IsComplete && !t->Loop) {
                if (t->OnComplete != nullptr) {
                    try { t->OnComplete(); } catch (...) {}
                }
                _tweens->Remove(t);
            }
        }
    }
}
