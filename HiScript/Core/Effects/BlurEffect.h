#pragma once
// =============================================================
// Hi Script! — простой box-blur эффект для Bitmap.
// Используется как fallback пока SkiaSharp не подключён.
// Качество настраивается через PerformanceMonitor::BlurQualityForQuality.
// =============================================================

using namespace System;
using namespace System::Drawing;
using namespace System::Drawing::Imaging;

namespace HiScript {

    public ref class BlurEffect abstract sealed {
    public:
        // Применяет box blur к Bitmap. radius — радиус ядра в пикселях.
        // qualityLevel — 0=off, 1=fast (1 проход), 2=medium (2 прохода), 3=high (3 прохода).
        // Возвращает новый Bitmap.
        static Bitmap^ Apply(Bitmap^ src, int radius, int qualityLevel);

        // Применить blur к области внутри Bitmap (in-place ROI).
        static void ApplyInPlace(Bitmap^ src, Rectangle region, int radius);

        // Бэкграунд для GlassPanel: затемнение + blur.
        static Bitmap^ GlassBackground(Bitmap^ src, Rectangle region, int radius, int darkenAlpha);
    };
}
