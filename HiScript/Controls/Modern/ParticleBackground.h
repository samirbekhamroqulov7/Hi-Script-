#pragma once
// =============================================================
// Hi Script! — фон с анимированными частицами.
// Заменяет MatrixBackground для модерн-форм.
// =============================================================

#include "../../Core/Effects/ParticleSystem.h"

using namespace System;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace System::Windows::Forms;

namespace HiScript {

    public ref class ParticleBackground : public Control {
    public:
        ParticleBackground();

        property ParticleType ParticleKind { ParticleType get() { return _kind; } void set(ParticleType v); }
        property int    ParticleCount      { int get() { return _count; } void set(int v); }
        property bool   DrawConnections    { bool get() { return _connections; } void set(bool v) { _connections = v; if (_system != nullptr) _system->DrawConnections = v; } }
        property bool   MouseRepel         { bool get() { return _mouseRepel; } void set(bool v) { _mouseRepel = v; if (_system != nullptr) _system->MouseRepel = v; } }
        property Color  GradientStart      { Color get() { return _gradStart; } void set(Color v); }
        property Color  GradientEnd        { Color get() { return _gradEnd; } void set(Color v); }
        property Color  BackgroundTint     { Color get() { return _bgTint; } void set(Color v) { _bgTint = v; Invalidate(); } }
        property bool   AnimateGradient    { bool get() { return _animateGrad; } void set(bool v) { _animateGrad = v; } }

        void Burst(Point origin, int extra, Color color);

    protected:
        void OnPaint(PaintEventArgs^ e) override;
        void OnPaintBackground(PaintEventArgs^ e) override;
        void OnMouseMove(MouseEventArgs^ e) override;
        void OnResize(EventArgs^ e) override;

    private:
        ParticleSystem^ _system;
        ParticleType    _kind;
        int             _count;
        bool            _connections;
        bool            _mouseRepel;
        Color           _gradStart;
        Color           _gradEnd;
        Color           _bgTint;
        bool            _animateGrad;
        Point           _mousePos;
        DateTime        _lastTick;
        float           _gradPhase;
        void OnGlobalTick(Object^ sender, EventArgs^ e);
        void RebuildSystem();
    };
}
