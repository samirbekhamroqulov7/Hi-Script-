#pragma once
// =============================================================
// Hi Script! — модель игрока
// =============================================================

using namespace System;
using namespace System::Collections::Generic;

namespace HiScript {

    public ref class Player {
    public:
        // Идентификация
        property String^ Id;
        property String^ Name;
        property int     AvatarId;          // 0..7 — пиксельные аватары
        property String^ AvatarPath;        // путь к пользовательской картинке аватара
                                            // (относительно %AppData%/HiScript/avatars/);
                                            // если не пусто — имеет приоритет над AvatarId.
        property String^ PreferredLocale;   // BCP-47 код локали интерфейса
        property String^ FavoriteLanguage;  // id языка программирования

        // Прогресс
        property int     Xp;
        property int     Level;
        property int     Coins;
        property int     Lives;
        property int     MaxLives;
        property int     StreakDays;
        property DateTime LastLogin;
        property DateTime CreatedAt;

        // Статистика
        property int LessonsCompleted;
        property int QuizzesCompleted;
        property int PracticesCompleted;
        property int PerfectScores;
        property int TotalSecondsPlayed;

        Player();

        // Лестница уровней (XP пороги).
        static array<int>^ XpThresholds();

        // Названия уровней (i18n ключи: level_1 .. level_10).
        static array<String^>^ LevelTitleKeys();

        // Пересчитать уровень из текущего XP.
        void RecomputeLevel();

        // Прибавить XP с учётом текущего streak-множителя.
        // Возвращает фактически начисленный XP (после множителя).
        int AddXp(int baseAmount);

        // Множитель XP в зависимости от streak.
        double StreakMultiplier();

        // Сколько XP до следующего уровня (для прогресс-бара).
        int XpToNextLevel();
        int XpInCurrentLevel();
    };
}
