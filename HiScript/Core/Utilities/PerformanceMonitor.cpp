#include "PerformanceMonitor.h"
#include "../../Services/TimerService.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Diagnostics;

namespace HiScript {

    void PerformanceMonitor::Start() {
        if (_running) return;
        _frameTimes = gcnew List<float>(64);
        _lastTick = DateTime::Now;
        _running = true;
        _overlayVisible = false;
        _quality = QualityLevel::High;
        _fpsLimit = 60;
        TimerService::Tick += gcnew EventHandler(&PerformanceMonitor::OnTick);
    }

    void PerformanceMonitor::Stop() {
        _running = false;
        if (_frameTimes != nullptr) _frameTimes->Clear();
    }

    void PerformanceMonitor::OnTick(Object^ /*sender*/, EventArgs^ /*e*/) {
        if (!_running) return;
        DateTime now = DateTime::Now;
        TimeSpan dt = now - _lastTick;
        _lastTick = now;
        float ms = (float)dt.TotalMilliseconds;
        if (ms <= 0) ms = 1.0f;
        _frameTimes->Add(ms);
        if (_frameTimes->Count > 60) _frameTimes->RemoveAt(0);
    }

    float PerformanceMonitor::Fps::get() {
        if (_frameTimes == nullptr || _frameTimes->Count == 0) return 0.0f;
        float sum = 0.0f;
        for each (float v in _frameTimes) sum += v;
        float avgMs = sum / _frameTimes->Count;
        return avgMs > 0 ? 1000.0f / avgMs : 0.0f;
    }

    float PerformanceMonitor::MinFps::get() {
        if (_frameTimes == nullptr || _frameTimes->Count == 0) return 0.0f;
        float maxMs = 0.0f;
        for each (float v in _frameTimes) if (v > maxMs) maxMs = v;
        return maxMs > 0 ? 1000.0f / maxMs : 0.0f;
    }

    float PerformanceMonitor::FrameTimeMs::get() {
        if (_frameTimes == nullptr || _frameTimes->Count == 0) return 0.0f;
        float sum = 0.0f;
        for each (float v in _frameTimes) sum += v;
        return sum / _frameTimes->Count;
    }

    float PerformanceMonitor::MemoryMb::get() {
        try {
            Process^ p = Process::GetCurrentProcess();
            return (float)p->WorkingSet64 / (1024.0f * 1024.0f);
        } catch (...) {
            return 0.0f;
        }
    }

    bool PerformanceMonitor::OverlayVisible::get() { return _overlayVisible; }
    void PerformanceMonitor::OverlayVisible::set(bool v) { _overlayVisible = v; }

    PerformanceMonitor::QualityLevel PerformanceMonitor::Quality::get() { return _quality; }
    void PerformanceMonitor::Quality::set(QualityLevel v) { _quality = v; }

    int PerformanceMonitor::FpsLimit::get() { return _fpsLimit; }
    void PerformanceMonitor::FpsLimit::set(int v) { _fpsLimit = v; }

    int PerformanceMonitor::ParticleCountForQuality() {
        switch (_quality) {
            case QualityLevel::Low:    return 50;
            case QualityLevel::Medium: return 200;
            case QualityLevel::High:   return 350;
            case QualityLevel::Ultra:  return 500;
        }
        return 200;
    }

    int PerformanceMonitor::BlurQualityForQuality() {
        switch (_quality) {
            case QualityLevel::Low:    return 0;
            case QualityLevel::Medium: return 1;
            case QualityLevel::High:   return 2;
            case QualityLevel::Ultra:  return 3;
        }
        return 1;
    }

    void PerformanceMonitor::AutoDetectQuality() {
        try {
            int cores = Environment::ProcessorCount;
            // Простая эвристика: <=2 ядра → Low, 4 ядра → Medium, 8 → High, иначе Ultra.
            if (cores <= 2)      _quality = QualityLevel::Low;
            else if (cores <= 4) _quality = QualityLevel::Medium;
            else if (cores <= 8) _quality = QualityLevel::High;
            else                 _quality = QualityLevel::Ultra;
        } catch (...) {
            _quality = QualityLevel::Medium;
        }
    }
}
