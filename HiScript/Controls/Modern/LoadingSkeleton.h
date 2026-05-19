#pragma once
// =============================================================
// Hi Script! — Skeleton loader (placeholder для контента, загружающегося из сети).
// Анимированный shimmer эффект.
// =============================================================

using namespace System;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace System::Windows::Forms;

namespace HiScript {

    public enum class SkeletonShape { Rectangle, Circle, Line };

    public ref class LoadingSkeleton : public Control {
    public:
        LoadingSkeleton();

        property SkeletonShape Shape  { SkeletonShape get() { return _shape; } void set(SkeletonShape v) { _shape = v; Invalidate(); } }
        property int   CornerRadius   { int get() { return _radius; } void set(int v) { _radius = v; Invalidate(); } }

    protected:
        void OnPaint(PaintEventArgs^ e) override;
        void OnPaintBackground(PaintEventArgs^ e) override;

    private:
        SkeletonShape _shape;
        int    _radius;
        float  _phase;
        void OnGlobalTick(Object^ sender, EventArgs^ e);
    };
}
