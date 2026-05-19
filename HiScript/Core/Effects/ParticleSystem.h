#pragma once
// =============================================================
// Hi Script! — Particle System на GDI+ (fallback пока DirectX
// rendering pipeline не подключён).
// Поддерживает типы: Stars, Dots, Sparks, Confetti.
// Реакция на мышь: отталкивание (опционально).
// =============================================================

using namespace System;
using namespace System::Drawing;
using namespace System::Collections::Generic;

namespace HiScript {

    public enum class ParticleType {
        Stars, Dots, Sparks, Confetti
    };

    private ref class Particle {
    public:
        float X, Y;
        float Vx, Vy;
        float Size;
        float Lifetime;     // оставшееся время жизни (s)
        float MaxLifetime;
        Color Color;
        float Opacity;
        float Rotation;
        float RotationSpeed;
    };

    public ref class ParticleSystem {
    public:
        ParticleSystem(int count, ParticleType type, Rectangle bounds);

        // Цвета для рандомного выбора (gradient).
        property array<Color>^ Palette;

        // Связи между частицами (линии для звёздного неба).
        property bool DrawConnections;
        property int  ConnectionMaxDistance;

        // Реакция на мышь.
        property bool MouseRepel;
        property int  MouseRepelRadius;

        // Скорость частиц (множитель).
        property float SpeedMultiplier;

        // Обновить состояние (вызывается каждый кадр).
        void Update(float deltaSeconds, Point mousePos);

        // Отрисовать в Graphics с учётом bounds.
        void Render(Graphics^ g, Rectangle bounds);

        // Burst эффект: разбросать N частиц от точки origin.
        void Burst(Point origin, int extraCount, Color color);

        // Изменить количество (на лету при смене качества).
        void Resize(int newCount);

    private:
        ParticleType _type;
        Rectangle    _bounds;
        List<Particle^>^ _particles;
        Random^      _rng;
        int          _baseCount;

        Particle^ Spawn(Rectangle b);
        void RenderStars(Graphics^ g);
        void RenderDots(Graphics^ g);
        void RenderSparks(Graphics^ g);
        void RenderConfetti(Graphics^ g);
        void RenderConnections(Graphics^ g);
    };
}
