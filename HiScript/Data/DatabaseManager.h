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
        Player^ LoadPlayerByIdOrName(String^ idOrName);
        bool    PlayerExists(String^ name);
        bool    IsValidNickname(String^ name, String^% errorKey);
        // Проверка уникальности никнейма (регистро-независимо).
        // Если exceptCurrentName != nullptr, файл с этим именем игнорируется
        // (используется при редактировании текущего профиля — иначе игрок
        // не сможет сохранить тот же ник).
        bool    IsNicknameTaken(String^ name);
        bool    IsNicknameTaken(String^ name, String^ exceptCurrentName);
        // Переименовать игрока: переносит файлы players/<old>.json,
        // .progress.json, .achievements.json в новые имена, обновляет name
        // в JSON и в leaderboard.json. Возвращает true при успехе.
        bool    RenamePlayer(String^ oldName, String^ newName);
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

        // --- Настройки (key/value) ---
        // Универсальный key/value стор в settings.json. Используется
        // StreakManager, DailyChallengeService, AuthService и пр. для
        // хранения конфигурации без дополнительных таблиц.
        static String^ GetSetting(String^ key);
        static String^ GetSetting(String^ key, String^ defaultValue);
        static void    SetSetting(String^ key, String^ value);
        static bool    HasSetting(String^ key);
        static void    DeleteSetting(String^ key);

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
