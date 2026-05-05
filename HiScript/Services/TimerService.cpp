#include "TimerService.h"

using namespace System;
using namespace System::Windows::Forms;

namespace HiScript {

    void TimerService::Start() {
        if (_timer != nullptr) return;
        _timer = gcnew Timer();
        _timer->Interval = 16;
        _timer->Tick += gcnew EventHandler(&TimerService::OnTick);
        _timer->Start();
    }

    void TimerService::Stop() {
        if (_timer == nullptr) return;
        _timer->Stop();
<<<<<<< HEAD
        // В C++/CLI идиома вызова Dispose() — через оператор delete.
        // _timer->Dispose() напрямую не компилируется в v145, т.к. Dispose — метод IDisposable.
        delete _timer;
=======
        _timer->Dispose();
>>>>>>> ba1e3b6f8d92d0022b5b6204cae1de1e3a807cd0
        _timer = nullptr;
    }

    bool TimerService::IsRunning::get() {
        return _timer != nullptr && _timer->Enabled;
    }

    void TimerService::OnTick(Object^ sender, EventArgs^ e) {
        Tick(sender, e);
    }
}
