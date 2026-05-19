#pragma once
// =============================================================
// Hi Script! — мониторинг FPS / frame time / памяти.
// Подключается к глобальному TimerService и считает кадры.
// Включается клавишей F3 (см. PerformanceMonitor.cpp).
// =============================================================

using namespace System;
using namespace System::Collections::Generic;

namespace HiScript {

    public ref class PerformanceMonitor abstract sealed {
    public:
        // Глобальный счётчик FPS (включается на старте, см. main.cpp).
        static void Start();
        static void Stop();

        // Текущее значение FPS (среднее за последние 60 кадров).
        static property float Fps { float get(); }

        // Минимальный FPS за последние N кадров.
        static property float MinFps { float get(); }

        // Среднее frame time, мс.
        static property float FrameTimeMs { float get(); }

        // Текущее использование памяти процессом, MB.
        static property float MemoryMb { float get(); }

        // Видна ли сейчас overlay-панель (тогл по F3).
        static property bool OverlayVisible { bool get(); void set(bool v); }

        // Применяемые настройки качества.
        enum class QualityLevel { Low, Medium, High, Ultra };
        static property QualityLevel Quality {
            QualityLevel get();
            void set(QualityLevel v);
        }

        // Лимит FPS: 30/60/120/0 (без лимита). 0 = без лимита.
        static property int FpsLimit { int get(); void set(int v); }

        // Желаемое количество частиц (для ParticleBackground).
        static int ParticleCountForQuality();

        // Желаемое качество blur (0=off, 1..3).
        static int BlurQualityForQuality();

        // Автоопределение настроек по характеристикам ПК (CPU cores, RAM).
        static void AutoDetectQuality();

    private:
        static List<float>^ _frameTimes;
        static DateTime _lastTick;
        static bool _running;
        static bool _overlayVisible;
        static QualityLevel _quality;
        static int _fpsLimit;
        static void OnTick(Object^ sender, EventArgs^ e);
    };
}
