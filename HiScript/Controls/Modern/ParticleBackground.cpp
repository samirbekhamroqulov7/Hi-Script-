#include "ParticleBackground.h"
#include "../../Theme.h"
#include "../../Services/TimerService.h"
#include "../../Core/Utilities/ColorUtils.h"
#include "../../Core/Utilities/PerformanceMonitor.h"

namespace HiScript {

    ParticleBackground::ParticleBackground() {
        _kind = ParticleType::Stars;
        _count = 200;
        _connections = true;
        _mouseRepel = true;
        _gradStart = Theme::Background;
        _gradEnd = Theme::BackgroundAlt;
        _bgTint = Color::Empty;
        _animateGrad = true;
        _mousePos = Point(-1000, -1000);
        _lastTick = DateTime::Now;
        _gradPhase = 0;

        SetStyle(ControlStyles::AllPaintingInWmPaint
               | ControlStyles::UserPaint
               | ControlStyles::OptimizedDoubleBuffer
               | ControlStyles::ResizeRedraw, true);
        BackColor = Theme::Background;
        Dock = DockStyle::Fill;
        Width = 800; Height = 600;

        RebuildSystem();
        TimerService::Tick += gcnew EventHandler(this, &ParticleBackground::OnGlobalTick);
    }

    void ParticleBackground::ParticleKind::set(ParticleType v) { _kind = v; RebuildSystem(); }
    void ParticleBackground::ParticleCount::set(int v) { _count = v; if (_system != nullptr) _system->Resize(v); }
    void ParticleBackground::GradientStart::set(Color v) { _gradStart = v; Invalidate(); }
    void ParticleBackground::GradientEnd::set(Color v)   { _gradEnd = v; Invalidate(); }

    void ParticleBackground::RebuildSystem() {
        Rectangle b = Rectangle(0, 0, Math::Max(1, Width), Math::Max(1, Height));
        _system = gcnew ParticleSystem(_count, _kind, b);
        _system->DrawConnections = _connections;
        _system->MouseRepel = _mouseRepel;
        // Палитра по умолчанию (cyan → primary).
        array<Color>^ pal = gcnew array<Color>(2);
        pal[0] = Theme::AccentPrimary;
        pal[1] = Color::FromArgb(0, 220, 255);
        _system->Palette = pal;
    }

    void ParticleBackground::OnGlobalTick(Object^ /*sender*/, EventArgs^ /*e*/) {
        if (_system == nullptr) return;
        DateTime now = DateTime::Now;
        float dt = (float)((now - _lastTick).TotalSeconds);
        _lastTick = now;
        _system->Update(dt, _mousePos);
        if (_animateGrad) _gradPhase += dt * 0.05f;
        if (Visible && Created) Invalidate();
    }

    void ParticleBackground::OnPaintBackground(PaintEventArgs^ /*e*/) {}

    void ParticleBackground::OnPaint(PaintEventArgs^ e) {
        Graphics^ g = e->Graphics;
        Rectangle r(0, 0, Width, Height);

        // Анимированный gradient
        Color a = _gradStart;
        Color b = _gradEnd;
        if (_animateGrad) {
            float t = (float)(0.5 + 0.5 * Math::Sin(_gradPhase));
            a = ColorUtils::Lerp(_gradStart, _gradEnd, t);
            b = ColorUtils::Lerp(_gradEnd, _gradStart, t);
        }
        LinearGradientBrush^ grad = gcnew LinearGradientBrush(r, a, b, 90.0f);
        g->FillRectangle(grad, r);
        delete grad;

        if (_bgTint.A > 0) {
            SolidBrush^ tint = gcnew SolidBrush(_bgTint);
            g->FillRectangle(tint, r);
            delete tint;
        }

        if (_system != nullptr) {
            _system->Render(g, r);
        }
    }

    void ParticleBackground::OnMouseMove(MouseEventArgs^ e) {
        Control::OnMouseMove(e);
        _mousePos = e->Location;
    }

    void ParticleBackground::OnResize(EventArgs^ e) {
        Control::OnResize(e);
        RebuildSystem();
        Invalidate();
    }

    void ParticleBackground::Burst(Point origin, int extra, Color color) {
        if (_system != nullptr) _system->Burst(origin, extra, color);
    }
}
