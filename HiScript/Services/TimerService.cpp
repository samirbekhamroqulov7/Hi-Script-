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
        _timer->Dispose();
        _timer = nullptr;
    }

    bool TimerService::IsRunning::get() {
        return _timer != nullptr && _timer->Enabled;
    }

    void TimerService::OnTick(Object^ sender, EventArgs^ e) {
        Tick(sender, e);
    }
}
