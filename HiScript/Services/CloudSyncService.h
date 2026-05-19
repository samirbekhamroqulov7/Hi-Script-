#pragma once
// =============================================================
// Hi Script! — синхронизация прогресса игрока с Firebase Realtime DB.
// Структура:
//   users/{uid}/profile/{name, avatar, level, xp, coins}
//   users/{uid}/progress/{completedLessons[], streak, lastActive}
//   users/{uid}/achievements/{ids[]}
//   leaderboards/global/xp/{uid: {xp, name, avatar}}
// =============================================================

#include "../Models/Player.h"
#include "../Models/StreakState.h"
#include "../Models/LeaderboardEntry.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Threading::Tasks;

namespace HiScript {

    public enum class SyncStatus {
        Idle, Syncing, Success, Error, Offline
    };

    public ref class CloudSyncService abstract sealed {
    public:
        // Текущее состояние синхронизации (для UI индикатора).
        static property SyncStatus Status { SyncStatus get(); }
        static property String^    LastError { String^ get(); }
        static property DateTime   LastSyncAt { DateTime get(); }

        // URL Firebase Realtime DB (settings: "firebase_db_url").
        static property String^ DatabaseUrl { String^ get(); void set(String^ v); }

        // Полная синхронизация: Push profile/progress + Pull leaderboards.
        static Task<bool>^ FullSyncAsync(Player^ player, StreakState^ streak,
                                         HashSet<String^>^ completedLessons,
                                         HashSet<String^>^ unlockedAchievements);

        // Push player profile (XP, level, coins, name, avatar).
        static Task<bool>^ PushProfileAsync(Player^ player);

        // Push прогресса.
        static Task<bool>^ PushProgressAsync(Player^ player, StreakState^ streak,
                                              HashSet<String^>^ completedLessons);

        // Pull leaderboard topN.
        static Task<List<LeaderboardEntry^>^>^ PullLeaderboardAsync(LeaderboardType type, int topN);

        // Push событие Achievement.
        static Task<bool>^ PushAchievementAsync(String^ achievementId);

        // Включить/выключить автосинхронизацию (вызывает FullSyncAsync каждые N минут).
        static property bool   AutoSync   { bool get(); void set(bool v); }
        static property int    SyncIntervalMinutes { int get(); void set(int v); }

        // Запустить таймер автосинхронизации (вызывается в main.cpp при логине).
        static void StartAutoSync(Player^ player, StreakState^ streak,
                                  HashSet<String^>^ completedLessons,
                                  HashSet<String^>^ unlockedAchievements);
        static void StopAutoSync();

    internal:
        // Доступ из внутренних worker-классов в CloudSyncService.cpp.
        static SyncStatus _status;
        static String^    _lastError;
        static DateTime   _lastSyncAt;
        static System::Windows::Forms::Timer^ _autoTimer;
    };
}
