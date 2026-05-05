#pragma once
// =============================================================
// Hi Script! — звуковые эффекты через winmm (PlaySound).
// =============================================================

using namespace System;

namespace HiScript {

    public ref class SoundService abstract sealed {
    public:
        // Включить/выключить звук глобально (читается из настроек).
        static property bool Enabled { bool get(); void set(bool); }

        // Воспроизвести WAV-файл из подкаталога /Sounds/.
        static void Play(String^ name);

        // Системные beep'ы — fallback, если файлы звуков отсутствуют.
        static void Beep();
        static void Success();
        static void Error();
        static void Achievement();

    private:
        static bool _enabled = true;
    };
}
