#include "ParticleSystem.h"
#include "../Utilities/ColorUtils.h"
#include "../Utilities/MathUtils.h"

using namespace System::Drawing::Drawing2D;

namespace HiScript {

    ParticleSystem::ParticleSystem(int count, ParticleType type, Rectangle bounds) {
        _type = type;
        _bounds = bounds;
        _baseCount = count;
        _rng = gcnew Random();
        _particles = gcnew List<Particle^>(count);
        DrawConnections = (type == ParticleType::Stars);
        ConnectionMaxDistance = 110;
        MouseRepel = (type == ParticleType::Stars);
        MouseRepelRadius = 80;
        SpeedMultiplier = 1.0f;
        // Дефолтная палитра — cyan → purple.
        array<Color>^ pal = gcnew array<Color>(2);
        pal[0] = Color::FromArgb(0, 255, 255);
        pal[1] = Color::FromArgb(157, 78, 221);
        Palette = pal;
        for (int i = 0; i < count; i++) {
            _particles->Add(Spawn(bounds));
        }
    }

    Particle^ ParticleSystem::Spawn(Rectangle b) {
        Particle^ p = gcnew Particle();
        p->X = MathUtils::RandRange(_rng, (float)b.X, (float)b.Right);
        p->Y = MathUtils::RandRange(_rng, (float)b.Y, (float)b.Bottom);
        switch (_type) {
            case ParticleType::Stars:
                p->Size = MathUtils::RandRange(_rng, 2.0f, 6.0f);
                p->Vx = MathUtils::RandRange(_rng, -0.4f, 0.4f);
                p->Vy = MathUtils::RandRange(_rng, -0.4f, 0.4f);
                p->MaxLifetime = MathUtils::RandRange(_rng, 8.0f, 16.0f);
                break;
            case ParticleType::Dots:
                p->Size = MathUtils::RandRange(_rng, 1.0f, 3.0f);
                p->Vx = MathUtils::RandRange(_rng, -0.2f, 0.2f);
                p->Vy = MathUtils::RandRange(_rng, -0.2f, 0.2f);
                p->MaxLifetime = MathUtils::RandRange(_rng, 6.0f, 12.0f);
                break;
            case ParticleType::Sparks:
                p->Size = MathUtils::RandRange(_rng, 1.0f, 4.0f);
                p->Vx = MathUtils::RandRange(_rng, -2.0f, 2.0f);
                p->Vy = MathUtils::RandRange(_rng, -2.0f, 2.0f);
                p->MaxLifetime = MathUtils::RandRange(_rng, 0.5f, 1.5f);
                break;
            case ParticleType::Confetti:
                p->Size = MathUtils::RandRange(_rng, 4.0f, 9.0f);
                p->Vx = MathUtils::RandRange(_rng, -1.5f, 1.5f);
                p->Vy = MathUtils::RandRange(_rng, 1.0f, 3.5f);
                p->MaxLifetime = MathUtils::RandRange(_rng, 2.0f, 4.0f);
                break;
        }
        p->Lifetime = p->MaxLifetime;
        p->Opacity = MathUtils::RandRange(_rng, 0.4f, 1.0f);
        p->Rotation = MathUtils::RandRange(_rng, 0, 6.28f);
        p->RotationSpeed = MathUtils::RandRange(_rng, -3.0f, 3.0f);
        if (Palette != nullptr && Palette->Length > 0) {
            p->Color = Palette[_rng->Next(Palette->Length)];
        } else {
            p->Color = Color::White;
        }
        return p;
    }

    void ParticleSystem::Update(float deltaSeconds, Point mousePos) {
        if (deltaSeconds <= 0) return;
        if (deltaSeconds > 0.1f) deltaSeconds = 0.1f;
        for (int i = _particles->Count - 1; i >= 0; i--) {
            Particle^ p = _particles[i];
            // Движение
            p->X += p->Vx * SpeedMultiplier;
            p->Y += p->Vy * SpeedMultiplier;
            p->Rotation += p->RotationSpeed * deltaSeconds;
            // Mouse repel
            if (MouseRepel) {
                float dx = p->X - mousePos.X;
                float dy = p->Y - mousePos.Y;
                float d2 = dx * dx + dy * dy;
                if (d2 < (float)(MouseRepelRadius * MouseRepelRadius) && d2 > 0.5f) {
                    float d = (float)Math::Sqrt(d2);
                    float force = (1.0f - d / MouseRepelRadius) * 0.6f;
                    p->X += (dx / d) * force;
                    p->Y += (dy / d) * force;
                }
            }
            // Bounce off bounds (для Stars/Dots).
            if (_type == ParticleType::Stars || _type == ParticleType::Dots) {
                if (p->X < _bounds.X)     { p->X = (float)_bounds.X; p->Vx = -p->Vx; }
                if (p->X > _bounds.Right) { p->X = (float)_bounds.Right; p->Vx = -p->Vx; }
                if (p->Y < _bounds.Y)     { p->Y = (float)_bounds.Y; p->Vy = -p->Vy; }
                if (p->Y > _bounds.Bottom){ p->Y = (float)_bounds.Bottom; p->Vy = -p->Vy; }
            }
            // Lifetime
            p->Lifetime -= deltaSeconds;
            if (p->Lifetime <= 0) {
                _particles->RemoveAt(i);
                if (_type == ParticleType::Stars || _type == ParticleType::Dots) {
                    _particles->Add(Spawn(_bounds));
                }
            }
        }
    }

    void ParticleSystem::Render(Graphics^ g, Rectangle bounds) {
        if (g == nullptr || _particles->Count == 0) return;
        _bounds = bounds;
        SmoothingMode prev = g->SmoothingMode;
        g->SmoothingMode = SmoothingMode::AntiAlias;

        if (DrawConnections) RenderConnections(g);

        switch (_type) {
            case ParticleType::Stars:    RenderStars(g);    break;
            case ParticleType::Dots:     RenderDots(g);     break;
            case ParticleType::Sparks:   RenderSparks(g);   break;
            case ParticleType::Confetti: RenderConfetti(g); break;
        }

        g->SmoothingMode = prev;
    }

    void ParticleSystem::RenderStars(Graphics^ g) {
        for each (Particle^ p in _particles) {
            int alpha = (int)(p->Opacity * 220.0f * (p->Lifetime / p->MaxLifetime));
            if (alpha <= 0) continue;
            // Glow
            for (int i = 3; i >= 1; i--) {
                int a = alpha / (i + 1) / 2;
                SolidBrush^ b = gcnew SolidBrush(ColorUtils::WithAlpha(p->Color, a));
                float r = p->Size * (1.0f + i * 0.6f);
                g->FillEllipse(b, p->X - r, p->Y - r, r * 2, r * 2);
                delete b;
            }
            SolidBrush^ core = gcnew SolidBrush(ColorUtils::WithAlpha(p->Color, alpha));
            g->FillEllipse(core, p->X - p->Size, p->Y - p->Size, p->Size * 2, p->Size * 2);
            delete core;
        }
    }

    void ParticleSystem::RenderDots(Graphics^ g) {
        for each (Particle^ p in _particles) {
            int alpha = (int)(p->Opacity * 80.0f);
            if (alpha <= 0) continue;
            SolidBrush^ b = gcnew SolidBrush(ColorUtils::WithAlpha(p->Color, alpha));
            g->FillEllipse(b, p->X - p->Size, p->Y - p->Size, p->Size * 2, p->Size * 2);
            delete b;
        }
    }

    void ParticleSystem::RenderSparks(Graphics^ g) {
        for each (Particle^ p in _particles) {
            int alpha = (int)(p->Opacity * 220.0f * (p->Lifetime / p->MaxLifetime));
            if (alpha <= 0) continue;
            Pen^ pen = gcnew Pen(ColorUtils::WithAlpha(p->Color, alpha), p->Size);
            float dx = p->Vx * 4.0f;
            float dy = p->Vy * 4.0f;
            g->DrawLine(pen, p->X, p->Y, p->X - dx, p->Y - dy);
            delete pen;
        }
    }

    void ParticleSystem::RenderConfetti(Graphics^ g) {
        for each (Particle^ p in _particles) {
            int alpha = (int)(p->Opacity * 220.0f * (p->Lifetime / p->MaxLifetime));
            if (alpha <= 0) continue;
            // Маленький повернутый прямоугольник.
            GraphicsState^ s = g->Save();
            g->TranslateTransform(p->X, p->Y);
            g->RotateTransform(MathUtils::RadToDeg(p->Rotation));
            SolidBrush^ b = gcnew SolidBrush(ColorUtils::WithAlpha(p->Color, alpha));
            g->FillRectangle(b, -p->Size / 2, -p->Size / 2, p->Size, p->Size * 0.6f);
            delete b;
            g->Restore(s);
        }
    }

    void ParticleSystem::RenderConnections(Graphics^ g) {
        int maxD = ConnectionMaxDistance;
        int maxD2 = maxD * maxD;
        Color line = (Palette != nullptr && Palette->Length > 0) ? Palette[0] : Color::White;
        for (int i = 0; i < _particles->Count; i++) {
            Particle^ a = _particles[i];
            for (int j = i + 1; j < _particles->Count; j++) {
                Particle^ b = _particles[j];
                float dx = a->X - b->X;
                float dy = a->Y - b->Y;
                float d2 = dx * dx + dy * dy;
                if (d2 > maxD2) continue;
                float d = (float)Math::Sqrt(d2);
                int alpha = (int)((1.0f - d / maxD) * 60.0f);
                if (alpha <= 0) continue;
                Pen^ pen = gcnew Pen(ColorUtils::WithAlpha(line, alpha), 1.0f);
                g->DrawLine(pen, a->X, a->Y, b->X, b->Y);
                delete pen;
            }
        }
    }

    void ParticleSystem::Burst(Point origin, int extraCount, Color color) {
        for (int i = 0; i < extraCount; i++) {
            Particle^ p = gcnew Particle();
            p->X = (float)origin.X;
            p->Y = (float)origin.Y;
            float angle = MathUtils::RandRange(_rng, 0, 6.28f);
            float speed = MathUtils::RandRange(_rng, 1.5f, 5.0f);
            p->Vx = (float)Math::Cos(angle) * speed;
            p->Vy = (float)Math::Sin(angle) * speed;
            p->Size = MathUtils::RandRange(_rng, 2.0f, 5.0f);
            p->MaxLifetime = MathUtils::RandRange(_rng, 0.6f, 1.4f);
            p->Lifetime = p->MaxLifetime;
            p->Opacity = 1.0f;
            p->Rotation = 0;
            p->RotationSpeed = MathUtils::RandRange(_rng, -5.0f, 5.0f);
            p->Color = color;
            _particles->Add(p);
        }
    }

    void ParticleSystem::Resize(int newCount) {
        if (newCount <= 0) {
            _particles->Clear();
            return;
        }
        while (_particles->Count > newCount) {
            _particles->RemoveAt(_particles->Count - 1);
        }
        while (_particles->Count < newCount) {
            _particles->Add(Spawn(_bounds));
        }
        _baseCount = newCount;
    }
}
