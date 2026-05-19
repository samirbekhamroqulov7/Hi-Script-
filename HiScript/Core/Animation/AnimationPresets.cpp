#include "AnimationPresets.h"

namespace HiScript {

    // -- helpers ---------------------------------------------------------

    private ref class OpacityCallback {
    public:
        OpacityCallback(Control^ c) { _c = c; }
        void Apply(float v) {
            if (_c == nullptr || _c->IsDisposed) return;
            // WinForms не поддерживает alpha напрямую → используем прозрачность через Tag.
            // Для Form можно использовать Opacity property, для Control — нет.
            try {
                Form^ f = dynamic_cast<Form^>(_c);
                if (f != nullptr) {
                    f->Opacity = (double)v;
                    return;
                }
                // Для Control: сохраняем в Tag и контрол должен это учитывать в OnPaint.
                _c->Tag = v;
                _c->Invalidate();
            } catch (...) {}
        }
    private:
        Control^ _c;
    };

    private ref class HideOnComplete {
    public:
        HideOnComplete(Control^ c, Action^ andThen) { _c = c; _then = andThen; }
        void Run() {
            try { if (_c != nullptr) _c->Visible = false; } catch (...) {}
            if (_then != nullptr) {
                try { _then(); } catch (...) {}
            }
        }
    private:
        Control^ _c;
        Action^ _then;
    };

    private ref class LocationCallback {
    public:
        LocationCallback(Control^ c, Point start, Point endP) {
            _c = c; _start = start; _end = endP;
        }
        void Apply(float t) {
            if (_c == nullptr || _c->IsDisposed) return;
            int x = (int)(_start.X + (_end.X - _start.X) * t);
            int y = (int)(_start.Y + (_end.Y - _start.Y) * t);
            try { _c->Location = Point(x, y); } catch (...) {}
        }
    private:
        Control^ _c;
        Point _start;
        Point _end;
    };

    private ref class CounterCallback {
    public:
        CounterCallback(Action<int>^ onUpdate, int from, int to) {
            _cb = onUpdate; _from = from; _to = to;
        }
        void Apply(float t) {
            int v = (int)(_from + (_to - _from) * t);
            if (_cb != nullptr) {
                try { _cb(v); } catch (...) {}
            }
        }
    private:
        Action<int>^ _cb;
        int _from;
        int _to;
    };

    private ref class TypeCallback {
    public:
        TypeCallback(String^ full, Action<String^>^ onUpdate) {
            _full = full == nullptr ? "" : full;
            _cb = onUpdate;
        }
        void Apply(float t) {
            int len = (int)((float)_full->Length * t);
            if (len < 0) len = 0;
            if (len > _full->Length) len = _full->Length;
            String^ chunk = _full->Substring(0, len);
            if (_cb != nullptr) {
                try { _cb(chunk); } catch (...) {}
            }
        }
    private:
        String^ _full;
        Action<String^>^ _cb;
    };

    private ref class ShakeCallback {
    public:
        ShakeCallback(Control^ c, int intensity) {
            _c = c;
            _intensity = intensity;
            _origin = c == nullptr ? Point(0, 0) : c->Location;
        }
        void Apply(float t) {
            if (_c == nullptr || _c->IsDisposed) return;
            // Затухающие колебания: A * e^(-3t) * sin(8πt)
            float amp = _intensity * (float)Math::Exp(-3.0 * t);
            float dx = amp * (float)Math::Sin(8.0 * 3.14159265 * t);
            try { _c->Location = Point((int)(_origin.X + dx), _origin.Y); } catch (...) {}
        }
        void Restore() {
            if (_c == nullptr || _c->IsDisposed) return;
            try { _c->Location = _origin; } catch (...) {}
        }
    private:
        Control^ _c;
        int _intensity;
        Point _origin;
    };

    // -- API -------------------------------------------------------------

    void AnimationPresets::FadeIn(Control^ ctrl, int durationMs) {
        if (ctrl == nullptr) return;
        OpacityCallback^ cb = gcnew OpacityCallback(ctrl);
        try { ctrl->Visible = true; } catch (...) {}
        AnimationEngine::Animate(0.0f, 1.0f, durationMs, EasingType::EaseOutCubic,
            gcnew Action<float>(cb, &OpacityCallback::Apply));
    }

    void AnimationPresets::FadeOut(Control^ ctrl, int durationMs) {
        FadeOut(ctrl, durationMs, nullptr);
    }

    void AnimationPresets::FadeOut(Control^ ctrl, int durationMs, Action^ onComplete) {
        if (ctrl == nullptr) return;
        OpacityCallback^ cb = gcnew OpacityCallback(ctrl);
        HideOnComplete^ done = gcnew HideOnComplete(ctrl, onComplete);
        AnimationEngine::Animate(1.0f, 0.0f, durationMs, EasingType::EaseInCubic,
            gcnew Action<float>(cb, &OpacityCallback::Apply),
            gcnew Action(done, &HideOnComplete::Run));
    }

    void AnimationPresets::SlideInFromTop(Control^ ctrl, int distancePx, int durationMs) {
        if (ctrl == nullptr) return;
        Point endP = ctrl->Location;
        Point start(endP.X, endP.Y - distancePx);
        ctrl->Location = start;
        LocationCallback^ cb = gcnew LocationCallback(ctrl, start, endP);
        AnimationEngine::Animate(0.0f, 1.0f, durationMs, EasingType::EaseOutCubic,
            gcnew Action<float>(cb, &LocationCallback::Apply));
    }

    void AnimationPresets::SlideInFromBottom(Control^ ctrl, int distancePx, int durationMs) {
        if (ctrl == nullptr) return;
        Point endP = ctrl->Location;
        Point start(endP.X, endP.Y + distancePx);
        ctrl->Location = start;
        LocationCallback^ cb = gcnew LocationCallback(ctrl, start, endP);
        AnimationEngine::Animate(0.0f, 1.0f, durationMs, EasingType::EaseOutCubic,
            gcnew Action<float>(cb, &LocationCallback::Apply));
    }

    void AnimationPresets::SlideInFromLeft(Control^ ctrl, int distancePx, int durationMs) {
        if (ctrl == nullptr) return;
        Point endP = ctrl->Location;
        Point start(endP.X - distancePx, endP.Y);
        ctrl->Location = start;
        LocationCallback^ cb = gcnew LocationCallback(ctrl, start, endP);
        AnimationEngine::Animate(0.0f, 1.0f, durationMs, EasingType::EaseOutCubic,
            gcnew Action<float>(cb, &LocationCallback::Apply));
    }

    void AnimationPresets::SlideInFromRight(Control^ ctrl, int distancePx, int durationMs) {
        if (ctrl == nullptr) return;
        Point endP = ctrl->Location;
        Point start(endP.X + distancePx, endP.Y);
        ctrl->Location = start;
        LocationCallback^ cb = gcnew LocationCallback(ctrl, start, endP);
        AnimationEngine::Animate(0.0f, 1.0f, durationMs, EasingType::EaseOutCubic,
            gcnew Action<float>(cb, &LocationCallback::Apply));
    }

    void AnimationPresets::PulseScale(Control^ /*ctrl*/, float /*minScale*/, float /*maxScale*/, int /*durationMs*/) {
        // Scale контрола в WinForms требует пересчёта Size+Location.
        // Реализуется в наследнике (FluidCard / ModernButton используют
        // внутренний _scale в OnPaint, а не реальный Size). Здесь — стаб.
    }

    void AnimationPresets::Shake(Control^ ctrl, int intensityPx, int durationMs) {
        if (ctrl == nullptr) return;
        ShakeCallback^ cb = gcnew ShakeCallback(ctrl, intensityPx);
        AnimationEngine::Animate(0.0f, 1.0f, durationMs, EasingType::Linear,
            gcnew Action<float>(cb, &ShakeCallback::Apply),
            gcnew Action(cb, &ShakeCallback::Restore));
    }

    void AnimationPresets::Counter(int from, int to, int durationMs, Action<int>^ onUpdate) {
        Counter(from, to, durationMs, EasingType::EaseOutCubic, onUpdate);
    }

    void AnimationPresets::Counter(int from, int to, int durationMs, EasingType easing, Action<int>^ onUpdate) {
        CounterCallback^ cb = gcnew CounterCallback(onUpdate, from, to);
        AnimationEngine::Animate(0.0f, 1.0f, durationMs, easing,
            gcnew Action<float>(cb, &CounterCallback::Apply));
    }

    void AnimationPresets::TypeText(String^ fullText, int durationMs, Action<String^>^ onUpdate) {
        TypeCallback^ cb = gcnew TypeCallback(fullText, onUpdate);
        AnimationEngine::Animate(0.0f, 1.0f, durationMs, EasingType::Linear,
            gcnew Action<float>(cb, &TypeCallback::Apply));
    }
}
