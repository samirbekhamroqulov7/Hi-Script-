#include "LoadingSkeleton.h"
#include "../../Services/TimerService.h"
#include "../../Core/Utilities/ColorUtils.h"

namespace HiScript {

    LoadingSkeleton::LoadingSkeleton() {
        _shape = SkeletonShape::Rectangle;
        _radius = 8;
        _phase = 0.0f;
        SetStyle(ControlStyles::AllPaintingInWmPaint
               | ControlStyles::UserPaint
               | ControlStyles::OptimizedDoubleBuffer
               | ControlStyles::ResizeRedraw
               | ControlStyles::SupportsTransparentBackColor, true);
        BackColor = Color::Transparent;
        Width = 200; Height = 18;
        TimerService::Tick += gcnew EventHandler(this, &LoadingSkeleton::OnGlobalTick);
    }

    void LoadingSkeleton::OnGlobalTick(Object^ /*sender*/, EventArgs^ /*e*/) {
        _phase += 0.02f;
        if (_phase > 2.0f) _phase = 0.0f;
        if (Visible && Created) Invalidate();
    }

    void LoadingSkeleton::OnPaintBackground(PaintEventArgs^ /*e*/) {}

    void LoadingSkeleton::OnPaint(PaintEventArgs^ e) {
        Graphics^ g = e->Graphics;
        g->SmoothingMode = SmoothingMode::AntiAlias;
        Rectangle r = ClientRectangle;
        if (r.Width <= 0 || r.Height <= 0) return;

        Color baseColor = Color::FromArgb(30, 40, 60);
        Color shimmer   = Color::FromArgb(60, 80, 110);

        if (_shape == SkeletonShape::Rectangle || _shape == SkeletonShape::Line) {
            int radius = _shape == SkeletonShape::Line ? r.Height / 2 : _radius;
            GraphicsPath^ path = gcnew GraphicsPath();
            int d = radius * 2;
            if (d <= 0) { path->AddRectangle(r); }
            else {
                if (d > r.Width) d = r.Width;
                if (d > r.Height) d = r.Height;
                path->AddArc(r.X, r.Y, d, d, 180, 90);
                path->AddArc(r.Right - d, r.Y, d, d, 270, 90);
                path->AddArc(r.Right - d, r.Bottom - d, d, d, 0, 90);
                path->AddArc(r.X, r.Bottom - d, d, d, 90, 90);
                path->CloseFigure();
            }
            // Базовая заливка
            SolidBrush^ bb = gcnew SolidBrush(baseColor);
            g->FillPath(bb, path);
            delete bb;
            // Shimmer
            float shimmerX = _phase * (r.Width + 80) - 80.0f;
            Rectangle sr((int)shimmerX, r.Y, 80, r.Height);
            LinearGradientBrush^ grad = gcnew LinearGradientBrush(sr, baseColor, shimmer, 0.0f);
            ColorBlend^ blend = gcnew ColorBlend();
            array<Color>^ cols = gcnew array<Color> { baseColor, shimmer, baseColor };
            array<float>^ pos = gcnew array<float>  { 0.0f, 0.5f, 1.0f };
            blend->Colors = cols;
            blend->Positions = pos;
            grad->InterpolationColors = blend;
            System::Drawing::Region^ saved = g->Clip;
            g->Clip = gcnew System::Drawing::Region(path);
            g->FillRectangle(grad, sr);
            g->Clip = saved;
            delete grad; delete path;
        } else {
            // Circle
            int sz = Math::Min(r.Width, r.Height);
            Rectangle cr(r.X + (r.Width - sz) / 2, r.Y + (r.Height - sz) / 2, sz, sz);
            SolidBrush^ bb = gcnew SolidBrush(baseColor);
            g->FillEllipse(bb, cr);
            delete bb;
        }
    }
}
