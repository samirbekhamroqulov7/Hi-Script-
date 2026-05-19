#include "SoundService.h"
#include "../Data/DatabaseManager.h"

using namespace System;
using namespace System::IO;
using namespace System::Media;
using namespace System::Text;
using namespace System::Windows::Media;

namespace HiScript {

    static String^ SoundsDir() {
        String^ dir = Path::Combine(DatabaseManager::Instance->DataRoot, "Sounds");
        if (!Directory::Exists(dir)) Directory::CreateDirectory(dir);
        return dir;
    }

    static String^ AppMusicDir() {
        return Path::Combine(AppDomain::CurrentDomain->BaseDirectory, "Sounds", "Music");
    }

    static String^ MusicFileForId(String^ id) {
        String^ fileName = nullptr;
        if (id == "music_planning") fileName = "planning.mp3";
        else if (id == "music_scifi") fileName = "science_fiction.mp3";
        else if (id == "music_tech") fileName = "technologist.mp3";
        if (String::IsNullOrEmpty(fileName)) return "";

        String^ local = Path::Combine(AppMusicDir(), fileName);
        if (File::Exists(local)) return local;
        String^ data = Path::Combine(SoundsDir(), "Music", fileName);
        if (File::Exists(data)) return data;
        return "";
    }

    static void WriteTone(BinaryWriter^ bw, int sampleRate, int durationMs,
                          double freq1, double freq2, double volume) {
        int samples = (int)(sampleRate * durationMs / 1000.0);
        for (int i = 0; i < samples; i++) {
            double t = (double)i / (double)sampleRate;
            double env = 1.0;
            double attack = Math::Min(0.035, durationMs / 5000.0);
            double release = Math::Min(0.055, durationMs / 4000.0);
            if (t < attack) env = t / attack;
            double remaining = (durationMs / 1000.0) - t;
            if (remaining < release) env = Math::Max(0.0, remaining / release);

            double wave = Math::Sin(2.0 * Math::PI * freq1 * t);
            if (freq2 > 0.0) wave = (wave + Math::Sin(2.0 * Math::PI * freq2 * t)) * 0.5;
            short value = (short)(Math::Max(-1.0, Math::Min(1.0, wave * env * volume)) * 32760);
            bw->Write(value);
        }
    }

    static void WriteSilence(BinaryWriter^ bw, int sampleRate, int durationMs) {
        int samples = (int)(sampleRate * durationMs / 1000.0);
        for (int i = 0; i < samples; i++) bw->Write((short)0);
    }

    static void WriteWav(String^ path, array<double>^ freqs, array<int>^ durations, bool loopMood) {
        int sampleRate = 22050;
        int totalSamples = 0;
        for each (int ms in durations) totalSamples += (int)(sampleRate * ms / 1000.0);
        int dataBytes = totalSamples * 2;

        FileStream^ fs = gcnew FileStream(path, FileMode::Create, FileAccess::Write, FileShare::Read);
        BinaryWriter^ bw = gcnew BinaryWriter(fs);
        bw->Write(Encoding::ASCII->GetBytes("RIFF"));
        bw->Write(36 + dataBytes);
        bw->Write(Encoding::ASCII->GetBytes("WAVE"));
        bw->Write(Encoding::ASCII->GetBytes("fmt "));
        bw->Write(16);
        bw->Write((short)1);      // PCM
        bw->Write((short)1);      // mono
        bw->Write(sampleRate);
        bw->Write(sampleRate * 2);
        bw->Write((short)2);
        bw->Write((short)16);
        bw->Write(Encoding::ASCII->GetBytes("data"));
        bw->Write(dataBytes);

        for (int i = 0; i < durations->Length; i++) {
            double f1 = freqs[Math::Min(i, freqs->Length - 1)];
            double f2 = loopMood ? f1 * 1.5 : 0.0;
            if (f1 <= 0.0) WriteSilence(bw, sampleRate, durations[i]);
            else WriteTone(bw, sampleRate, durations[i], f1, f2, loopMood ? 0.16 : 0.34);
        }

        bw->Close();
        fs->Close();
    }

    static String^ EnsureSoundFile(String^ name) {
        String^ file = Path::Combine(SoundsDir(), name + ".wav");
        if (File::Exists(file)) return file;

        try {
            if (name == "click") {
                WriteWav(file, gcnew array<double> { 720.0, 0.0 }, gcnew array<int> { 55, 20 }, false);
            } else if (name == "success") {
                WriteWav(file, gcnew array<double> { 523.25, 659.25, 783.99 }, gcnew array<int> { 90, 90, 140 }, false);
            } else if (name == "error") {
                WriteWav(file, gcnew array<double> { 220.0, 164.81 }, gcnew array<int> { 110, 180 }, false);
            } else if (name == "achievement") {
                WriteWav(file, gcnew array<double> { 659.25, 783.99, 987.77, 1318.51 }, gcnew array<int> { 90, 90, 90, 220 }, false);
            } else if (name == "beep") {
                WriteWav(file, gcnew array<double> { 440.0 }, gcnew array<int> { 120 }, false);
            } else if (name == "bg_soft") {
                WriteWav(file, gcnew array<double> { 261.63, 0.0, 329.63, 0.0, 392.0, 0.0, 329.63, 0.0 },
                         gcnew array<int> { 700, 120, 700, 120, 700, 120, 900, 180 }, true);
            } else if (name == "bg_synth") {
                WriteWav(file, gcnew array<double> { 196.0, 246.94, 293.66, 392.0, 293.66, 246.94 },
                         gcnew array<int> { 420, 420, 420, 650, 420, 700 }, true);
            } else if (name == "bg_rain") {
                WriteWav(file, gcnew array<double> { 174.61, 0.0, 185.0, 0.0, 196.0, 0.0, 207.65, 0.0 },
                         gcnew array<int> { 280, 90, 260, 120, 300, 100, 360, 130 }, true);
            } else if (name == "bg_focus") {
                WriteWav(file, gcnew array<double> { 110.0, 164.81, 220.0, 329.63, 220.0, 164.81 },
                         gcnew array<int> { 520, 520, 520, 760, 520, 760 }, true);
            } else {
                WriteWav(file, gcnew array<double> { 440.0 }, gcnew array<int> { 120 }, false);
            }
        } catch (Exception^) {
            return "";
        }
        return file;
    }

    bool SoundService::Enabled::get() { return _enabled; }
    void SoundService::Enabled::set(bool v) {
        _enabled = v;
        DatabaseManager::SetSetting("sound.effects", v ? "true" : "false");
    }

    String^ SoundService::BackgroundId::get() { return _backgroundId; }

    array<String^>^ SoundService::BackgroundIds() {
        return gcnew array<String^> { "none", "music_planning", "music_scifi", "music_tech", "soft", "synth", "rain", "focus" };
    }

    String^ SoundService::BackgroundDisplayName(String^ id) {
        id = NormalizeBackgroundId(id);
        if (id == "music_planning") return "Planning — CC0 Music Pack";
        if (id == "music_scifi")    return "Science Fiction — CC0 Music Pack";
        if (id == "music_tech")     return "Technologist — CC0 Music Pack";
        if (id == "soft")           return "Soft Lo-Fi";
        if (id == "synth")          return "Cyber Synth";
        if (id == "rain")           return "Rainy Focus";
        if (id == "focus")          return "Deep Focus";
        return "No background";
    }

    String^ SoundService::NormalizeBackgroundId(String^ id) {
        if (String::IsNullOrEmpty(id)) return "none";
        String^ s = id->Trim()->ToLowerInvariant();
        for each (String^ known in BackgroundIds()) {
            if (s == known) return s;
        }
        return "none";
    }

    void SoundService::LoadSettings() {
        String^ effects = DatabaseManager::GetSetting("sound.effects", "true");
        _enabled = !String::Equals(effects, "false", StringComparison::OrdinalIgnoreCase);
        _backgroundId = NormalizeBackgroundId(DatabaseManager::GetSetting("sound.background", "none"));
    }

    void SoundService::SaveSettings() {
        DatabaseManager::SetSetting("sound.effects", _enabled ? "true" : "false");
        DatabaseManager::SetSetting("sound.background", _backgroundId);
    }

    void SoundService::SetBackground(String^ id) {
        String^ normalized = NormalizeBackgroundId(id);
        if (_backgroundId == normalized && _backgroundPlayer != nullptr) return;
        StopBackground();
        _backgroundId = normalized;
        DatabaseManager::SetSetting("sound.background", _backgroundId);
        StartBackground();
    }

    void SoundService::StartBackground() {
        StopBackground();
        if (_backgroundId == "none") return;

        if (_backgroundId->StartsWith("music_", StringComparison::OrdinalIgnoreCase)) {
            String^ file = MusicFileForId(_backgroundId);
            if (String::IsNullOrEmpty(file) || !File::Exists(file)) return;
            try {
                _musicPlayer = gcnew MediaPlayer();
                _musicPlayer->Open(gcnew Uri(file, UriKind::Absolute));
                _musicPlayer->Volume = 0.22;
                _musicPlayer->MediaEnded += gcnew EventHandler(&SoundService::OnMusicEnded);
                _musicPlayer->Play();
            } catch (Exception^) {
                _musicPlayer = nullptr;
            }
            return;
        }

        String^ soundName = "bg_" + _backgroundId;
        String^ file = EnsureSoundFile(soundName);
        if (String::IsNullOrEmpty(file) || !File::Exists(file)) return;

        try {
            _backgroundPlayer = gcnew SoundPlayer(file);
            _backgroundPlayer->LoadAsync();
            _backgroundPlayer->PlayLooping();
        } catch (Exception^) {
            _backgroundPlayer = nullptr;
        }
    }

    void SoundService::StopBackground() {
        try {
            if (_backgroundPlayer != nullptr) {
                _backgroundPlayer->Stop();
                delete _backgroundPlayer;
            }
        } catch (Exception^) {}
        _backgroundPlayer = nullptr;

        try {
            if (_musicPlayer != nullptr) {
                _musicPlayer->Stop();
                _musicPlayer->Close();
            }
        } catch (Exception^) {}
        _musicPlayer = nullptr;
    }

    void SoundService::Play(String^ name) {
        if (!_enabled || String::IsNullOrEmpty(name)) return;
        try {
            String^ file = Path::Combine(SoundsDir(), name + ".wav");
            if (!File::Exists(file)) file = EnsureSoundFile(name);
            if (File::Exists(file)) {
                SoundPlayer^ sp = gcnew SoundPlayer(file);
                sp->Play();
            } else {
                SystemSounds::Asterisk->Play();
            }
        } catch (Exception^) {
            try { SystemSounds::Asterisk->Play(); } catch (Exception^) {}
        }
    }

    void SoundService::OnMusicEnded(Object^ /*sender*/, EventArgs^ /*e*/) {
        try {
            if (_musicPlayer != nullptr) {
                _musicPlayer->Position = TimeSpan::Zero;
                _musicPlayer->Play();
            }
        } catch (Exception^) {}
    }

    void SoundService::Beep()        { Play("beep"); }
    void SoundService::Click()       { Play("click"); }
    void SoundService::Success()     { Play("success"); }
    void SoundService::Error()       { Play("error"); }
    void SoundService::Achievement() { Play("achievement"); }
}
