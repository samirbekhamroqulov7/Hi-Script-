#include "RippleEffect.h"
#include "../Utilities/ColorUtils.h"
#include "../Animation/Easing.h"

namespace HiScript {

    void RippleLayer::Spawn(Point origin, Color color, int durationMs, int maxRadius) {
        Ripple^ r = gcnew Ripple();
        r->Origin = origin;
        r->Color = color;
        r->DurationMs = durationMs;
        r->MaxRadius = maxRadius;
        r->StartTime = DateTime::Now;
        _ripples->Add(r);
    }

    void RippleLayer::Render(Graphics^ g, Rectangle clientRect) {
        if (_ripples->Count == 0) return;
        DateTime now = DateTime::Now;
        SmoothingMode prev = g->SmoothingMode;
        g->SmoothingMode = SmoothingMode::AntiAlias;

        Region^ savedClip = g->Clip;
        Region^ clip = gcnew Region(clientRect);
        g->Clip = clip;

        for (int i = _ripples->Count - 1; i >= 0; i--) {
            Ripple^ r = _ripples[i];
            if (!r->IsAlive(now)) {
                _ripples->RemoveAt(i);
                continue;
            }
            float t = r->Progress(now);
            float eased = Easing::OutQuad(t);
            int radius = (int)(eased * r->MaxRadius);
            int alpha = (int)((1.0f - t) * r->Color.A);
            if (alpha <= 0) continue;
            SolidBrush^ b = gcnew SolidBrush(ColorUtils::WithAlpha(r->Color, alpha));
            g->FillEllipse(b,
                r->Origin.X - radius, r->Origin.Y - radius,
                radius * 2, radius * 2);
            delete b;
        }
        g->Clip = savedClip;
        delete clip;
        g->SmoothingMode = prev;
    }

    bool RippleLayer::HasActive() {
        if (_ripples == nullptr) return false;
        DateTime now = DateTime::Now;
        for each (Ripple^ r in _ripples) {
            if (r->IsAlive(now)) return true;
        }
        return false;
    }
}
