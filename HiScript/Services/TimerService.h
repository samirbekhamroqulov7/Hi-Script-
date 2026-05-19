#pragma once
// =============================================================
// Hi Script! — глобальный таймер для анимаций (~60 FPS).
// Любой контрол может подписаться на событие Tick.
// =============================================================

using namespace System;
using namespace System::Windows::Forms;

namespace HiScript {

    public ref class TimerService abstract sealed {
    public:
        // Глобальный таймер с интервалом 16мс (~60 FPS).
        static event EventHandler^ Tick;

        // Запустить (вызывается при старте приложения).
        static void Start();
        static void Stop();

        // Доступно ли запущенное состояние таймера.
        static property bool IsRunning { bool get(); }

    private:
        static Timer^ _timer = nullptr;
        static void OnTick(Object^ sender, EventArgs^ e);
    };
}
