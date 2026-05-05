#include "SoundService.h"

using namespace System;
using namespace System::IO;
using namespace System::Media;

namespace HiScript {

    bool SoundService::Enabled::get() { return _enabled; }
    void SoundService::Enabled::set(bool v) { _enabled = v; }

    void SoundService::Play(String^ name) {
        if (!_enabled || String::IsNullOrEmpty(name)) return;
        try {
            String^ baseDir = AppDomain::CurrentDomain->BaseDirectory;
            String^ file = Path::Combine(baseDir, "Sounds", name + ".wav");
            if (File::Exists(file)) {
                SoundPlayer^ sp = gcnew SoundPlayer(file);
                sp->Play();
            } else {
                Console::Beep();
            }
        } catch (Exception^) {
            // молча проглатываем — звук вторичен
        }
    }

    void SoundService::Beep()        { Play("beep"); }
    void SoundService::Success()     { Play("success"); }
    void SoundService::Error()       { Play("error"); }
    void SoundService::Achievement() { Play("achievement"); }
}
