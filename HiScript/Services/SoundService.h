#pragma once
// =============================================================
// Hi Script! — звуковые эффекты и настраиваемый фоновый звук.
// Если WAV-файлов нет, сервис сам создаёт небольшие встроенные тоны.
// =============================================================

using namespace System;

namespace HiScript {

    public ref class SoundService abstract sealed {
    public:
        // Включить/выключить звуковые эффекты глобально.
        static property bool Enabled { bool get(); void set(bool); }

        // Текущий фоновый звук/музыка: none, встроенные WAV-тоны или MP3-треки.
        static property String^ BackgroundId { String^ get(); }

        static array<String^>^ BackgroundIds();
        static String^ BackgroundDisplayName(String^ id);

        // Загрузить/сохранить настройки звука из settings.json.
        static void LoadSettings();
        static void SaveSettings();

        // Настроить и запустить/остановить фоновый звук.
        static void SetBackground(String^ id);
        static void StartBackground();
        static void StopBackground();

        // Воспроизвести WAV-файл из Sounds или встроенный сгенерированный звук.
        static void Play(String^ name);

        // Системные звуки UI.
        static void Beep();
        static void Click();
        static void Success();
        static void Error();
        static void Achievement();

    private:
        static bool _enabled = true;
        static String^ _backgroundId = "none";
        static System::Media::SoundPlayer^ _backgroundPlayer = nullptr;
        static System::Windows::Media::MediaPlayer^ _musicPlayer = nullptr;

        static String^ NormalizeBackgroundId(String^ id);
        static void OnMusicEnded(System::Object^ sender, System::EventArgs^ e);
    };
}
