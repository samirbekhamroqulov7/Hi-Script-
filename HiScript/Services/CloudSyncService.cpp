#include "CloudSyncService.h"
#include "AuthService.h"
#include "../Data/DatabaseManager.h"

using namespace System;
using namespace System::IO;
using namespace System::Net;
using namespace System::Net::Http;
using namespace System::Net::Http::Headers;
using namespace System::Text;
using namespace System::Threading::Tasks;
using namespace System::Windows::Forms;

namespace HiScript {

    static String^ JsonStr(String^ s) {
        if (s == nullptr) return "\"\"";
        StringBuilder^ sb = gcnew StringBuilder();
        sb->Append('"');
        for each (wchar_t c in s) {
            switch (c) {
                case L'"':  sb->Append("\\\""); break;
                case L'\\': sb->Append("\\\\"); break;
                case L'\n': sb->Append("\\n");  break;
                case L'\r': sb->Append("\\r");  break;
                default:    sb->Append(c); break;
            }
        }
        sb->Append('"');
        return sb->ToString();
    }

    static bool DoPut(String^ path, String^ json) {
        try {
            String^ base = CloudSyncService::DatabaseUrl;
            CloudUser^ u = AuthService::Current;
            if (String::IsNullOrEmpty(base) || u == nullptr || String::IsNullOrEmpty(u->IdToken)) return false;
            String^ url = String::Format("{0}/{1}.json?auth={2}", base->TrimEnd('/'), path, u->IdToken);
            HttpClient^ http = gcnew HttpClient();
            http->Timeout = TimeSpan::FromSeconds(20);
            StringContent^ content = gcnew StringContent(json, Encoding::UTF8, "application/json");
            HttpRequestMessage^ req = gcnew HttpRequestMessage(HttpMethod::Put, url);
            req->Content = content;
            Task<HttpResponseMessage^>^ t = http->SendAsync(req);
            t->Wait();
            return t->Result->IsSuccessStatusCode;
        } catch (...) { return false; }
    }

    static String^ DoGet(String^ path) {
        try {
            String^ base = CloudSyncService::DatabaseUrl;
            CloudUser^ u = AuthService::Current;
            if (String::IsNullOrEmpty(base) || u == nullptr || String::IsNullOrEmpty(u->IdToken)) return "";
            String^ url = String::Format("{0}/{1}.json?auth={2}", base->TrimEnd('/'), path, u->IdToken);
            HttpClient^ http = gcnew HttpClient();
            http->Timeout = TimeSpan::FromSeconds(20);
            Task<HttpResponseMessage^>^ t = http->GetAsync(url);
            t->Wait();
            HttpResponseMessage^ resp = t->Result;
            if (!resp->IsSuccessStatusCode) return "";
            Task<String^>^ tb = resp->Content->ReadAsStringAsync();
            tb->Wait();
            return tb->Result;
        } catch (...) { return ""; }
    }

    // -- worker classes (объявлены до CloudSyncService методов) --

    private ref class CloudPushProfile {
    public:
        CloudPushProfile(Player^ p) { _p = p; }
        bool Run() {
            if (_p == nullptr) return false;
            CloudUser^ u = AuthService::Current;
            if (u == nullptr) return false;
            StringBuilder^ sb = gcnew StringBuilder();
            sb->Append("{");
            sb->Append("\"name\":");        sb->Append(JsonStr(_p->Name));
            sb->Append(",\"avatar\":");     sb->Append(_p->AvatarId);
            sb->Append(",\"xp\":");         sb->Append(_p->Xp);
            sb->Append(",\"level\":");      sb->Append(_p->Level);
            sb->Append(",\"coins\":");      sb->Append(_p->Coins);
            sb->Append(",\"updatedAt\":");  sb->Append(JsonStr(DateTime::UtcNow.ToString("o")));
            sb->Append("}");
            return DoPut(String::Format("users/{0}/profile", u->Uid), sb->ToString());
        }
    private:
        Player^ _p;
    };

    private ref class CloudPushProgress {
    public:
        CloudPushProgress(Player^ p, StreakState^ s, HashSet<String^>^ ls) { _p = p; _s = s; _ls = ls; }
        bool Run() {
            if (_p == nullptr) return false;
            CloudUser^ u = AuthService::Current;
            if (u == nullptr) return false;
            StringBuilder^ sb = gcnew StringBuilder();
            sb->Append("{\"completedLessons\":[");
            bool first = true;
            if (_ls != nullptr) {
                for each (String^ id in _ls) {
                    if (!first) sb->Append(",");
                    sb->Append(JsonStr(id));
                    first = false;
                }
            }
            sb->Append("],\"streakDays\":");      sb->Append(_s == nullptr ? 0 : _s->CurrentDays);
            sb->Append(",\"longestStreak\":");    sb->Append(_s == nullptr ? 0 : _s->LongestDays);
            sb->Append(",\"lastActive\":");       sb->Append(JsonStr(DateTime::UtcNow.ToString("o")));
            sb->Append("}");
            return DoPut(String::Format("users/{0}/progress", u->Uid), sb->ToString());
        }
    private:
        Player^ _p;
        StreakState^ _s;
        HashSet<String^>^ _ls;
    };

    private ref class CloudPushAchievement {
    public:
        CloudPushAchievement(String^ id) { _id = id; }
        bool Run() {
            CloudUser^ u = AuthService::Current;
            if (u == nullptr) return false;
            return DoPut(String::Format("users/{0}/achievements/{1}", u->Uid, _id), "true");
        }
    private:
        String^ _id;
    };

    private ref class CloudPullLeaderboard {
    public:
        CloudPullLeaderboard(LeaderboardType t, int n) { _t = t; _n = n; }
        List<LeaderboardEntry^>^ Run() {
            // Чтение глобального leaderboard и парсинг в LeaderboardEntry.
            // В Phase 1 — упрощённый stub, возвращает пустой список если нет данных.
            return gcnew List<LeaderboardEntry^>();
        }
    private:
        LeaderboardType _t;
        int _n;
    };

    private ref class CloudFullSync {
    public:
        CloudFullSync(Player^ p, StreakState^ s, HashSet<String^>^ ls, HashSet<String^>^ ach) {
            _p = p; _s = s; _ls = ls; _ach = ach;
        }
        bool Run() {
            CloudSyncService::_status = SyncStatus::Syncing;
            try {
                bool ok = true;
                CloudPushProfile^ p = gcnew CloudPushProfile(_p);
                ok = ok && p->Run();
                CloudPushProgress^ pr = gcnew CloudPushProgress(_p, _s, _ls);
                ok = ok && pr->Run();
                if (_ach != nullptr) {
                    for each (String^ id in _ach) {
                        CloudPushAchievement^ a = gcnew CloudPushAchievement(id);
                        a->Run();
                    }
                }
                CloudSyncService::_status = ok ? SyncStatus::Success : SyncStatus::Error;
                CloudSyncService::_lastSyncAt = DateTime::Now;
                return ok;
            } catch (Exception^ ex) {
                CloudSyncService::_status = SyncStatus::Error;
                CloudSyncService::_lastError = ex->Message;
                return false;
            }
        }
    private:
        Player^ _p;
        StreakState^ _s;
        HashSet<String^>^ _ls;
        HashSet<String^>^ _ach;
    };

    private ref class AutoSyncTick {
    public:
        AutoSyncTick(Player^ p, StreakState^ s, HashSet<String^>^ ls, HashSet<String^>^ ach) {
            _p = p; _s = s; _ls = ls; _ach = ach;
        }
        void Run(Object^ /*sender*/, EventArgs^ /*e*/) {
            CloudFullSync^ f = gcnew CloudFullSync(_p, _s, _ls, _ach);
            f->Run();
        }
    private:
        Player^ _p;
        StreakState^ _s;
        HashSet<String^>^ _ls;
        HashSet<String^>^ _ach;
    };

    // -- CloudSyncService impl --

    SyncStatus CloudSyncService::Status::get() { return _status; }
    String^    CloudSyncService::LastError::get() { return _lastError == nullptr ? "" : _lastError; }
    DateTime   CloudSyncService::LastSyncAt::get() { return _lastSyncAt; }

    String^ CloudSyncService::DatabaseUrl::get() {
        return DatabaseManager::GetSetting("firebase_db_url", "");
    }
    void CloudSyncService::DatabaseUrl::set(String^ v) {
        DatabaseManager::SetSetting("firebase_db_url", v == nullptr ? "" : v);
    }

    bool CloudSyncService::AutoSync::get() {
        return DatabaseManager::GetSetting("cloud_autosync", "1") == "1";
    }
    void CloudSyncService::AutoSync::set(bool v) {
        DatabaseManager::SetSetting("cloud_autosync", v ? "1" : "0");
    }

    int CloudSyncService::SyncIntervalMinutes::get() {
        String^ v = DatabaseManager::GetSetting("cloud_sync_interval", "5");
        int i;
        return Int32::TryParse(v, i) ? Math::Max(1, i) : 5;
    }
    void CloudSyncService::SyncIntervalMinutes::set(int v) {
        DatabaseManager::SetSetting("cloud_sync_interval", Math::Max(1, v).ToString());
    }

    Task<bool>^ CloudSyncService::PushProfileAsync(Player^ player) {
        CloudPushProfile^ w = gcnew CloudPushProfile(player);
        return Task::Run<bool>(gcnew Func<bool>(w, &CloudPushProfile::Run));
    }

    Task<bool>^ CloudSyncService::PushProgressAsync(Player^ player, StreakState^ streak,
                                                     HashSet<String^>^ completedLessons) {
        CloudPushProgress^ w = gcnew CloudPushProgress(player, streak, completedLessons);
        return Task::Run<bool>(gcnew Func<bool>(w, &CloudPushProgress::Run));
    }

    Task<bool>^ CloudSyncService::PushAchievementAsync(String^ achievementId) {
        CloudPushAchievement^ w = gcnew CloudPushAchievement(achievementId);
        return Task::Run<bool>(gcnew Func<bool>(w, &CloudPushAchievement::Run));
    }

    Task<List<LeaderboardEntry^>^>^ CloudSyncService::PullLeaderboardAsync(LeaderboardType type, int topN) {
        CloudPullLeaderboard^ w = gcnew CloudPullLeaderboard(type, topN);
        return Task::Run<List<LeaderboardEntry^>^>(gcnew Func<List<LeaderboardEntry^>^>(w, &CloudPullLeaderboard::Run));
    }

    Task<bool>^ CloudSyncService::FullSyncAsync(Player^ player, StreakState^ streak,
                                                 HashSet<String^>^ completedLessons,
                                                 HashSet<String^>^ unlockedAchievements) {
        CloudFullSync^ w = gcnew CloudFullSync(player, streak, completedLessons, unlockedAchievements);
        return Task::Run<bool>(gcnew Func<bool>(w, &CloudFullSync::Run));
    }

    void CloudSyncService::StartAutoSync(Player^ player, StreakState^ streak,
                                          HashSet<String^>^ completedLessons,
                                          HashSet<String^>^ unlockedAchievements) {
        StopAutoSync();
        if (!AutoSync) return;
        Timer^ t = gcnew Timer();
        t->Interval = SyncIntervalMinutes * 60 * 1000;
        AutoSyncTick^ tick = gcnew AutoSyncTick(player, streak, completedLessons, unlockedAchievements);
        t->Tick += gcnew EventHandler(tick, &AutoSyncTick::Run);
        t->Start();
        _autoTimer = t;
    }

    void CloudSyncService::StopAutoSync() {
        if (_autoTimer != nullptr) {
            try { _autoTimer->Stop(); delete _autoTimer; } catch (...) {}
            _autoTimer = nullptr;
        }
    }
}
