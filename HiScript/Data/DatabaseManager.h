#pragma once
// =============================================================
// Hi Script! — DatabaseManager
// Хранение данных в JSON-файлах в %AppData%/HiScript/.
// Выбран JSON вместо SQLite, чтобы убрать зависимость
// от нативной sqlite3.dll и работать "из коробки" в любом
// C++/CLI WinForms проекте VS 2022. API сделан таким, чтобы
// в дальнейшем можно было заменить хранилище на SQLite,
// не меняя вызовы из остальных модулей.
// =============================================================

#include "../Models/Player.h"
#include "../Models/LeaderboardEntry.h"

using namespace System;
using namespace System::Collections::Generic;

namespace HiScript {

    public ref class DatabaseManager sealed {
    public:
        static property DatabaseManager^ Instance { DatabaseManager^ get(); }

        // --- Игроки ---
        void SavePlayer(Player^ player);
        Player^ LoadPlayer(String^ name);
        bool    PlayerExists(String^ name);
        List<Player^>^ ListPlayers();

        // --- Прогресс уроков ---
        void SaveLessonProgress(String^ playerId, String^ lessonId, bool completed);
        HashSet<String^>^ LoadCompletedLessons(String^ playerId);

        // --- Результаты тестов ---
        void SaveQuizResult(String^ playerId, String^ quizId, int score, int maxScore, int timeSeconds);
        // --- Результаты практики ---
        void SavePracticeResult(String^ playerId, String^ practiceId, bool success, int timeSeconds, int hintsUsed);

        // --- Рейтинги ---
        List<LeaderboardEntry^>^ GetLeaderboard(LeaderboardType type, String^ period);
        void UpdateLeaderboard(String^ playerId, LeaderboardType type, int value);

        // --- Достижения ---
        void UnlockAchievement(String^ playerId, String^ achievementId);
        HashSet<String^>^ GetUnlockedAchievements(String^ playerId);

        // Корневой каталог хранения (создаётся в %AppData%/HiScript)
        property String^ DataRoot { String^ get(); }

    internal:
        static int CompareAscending(LeaderboardEntry^ a, LeaderboardEntry^ b);
        static int CompareDescending(LeaderboardEntry^ a, LeaderboardEntry^ b);

    private:
        static DatabaseManager^ _instance;
        String^ _root;

        DatabaseManager();
        void EnsureRoot();
        String^ PlayerFile(String^ idOrName);
        String^ ProgressFile(String^ playerId);
        String^ AchievementsFile(String^ playerId);
        String^ LeaderboardFile();
        String^ NormalizeName(String^ s);
    };
}
