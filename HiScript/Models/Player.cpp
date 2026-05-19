#include "Player.h"

using namespace System;

namespace HiScript {

    Player::Player() {
        Id = Guid::NewGuid().ToString();
        Name = "Player";
        AvatarId = 0;
        AvatarPath = "";
        PreferredLocale = "ru";
        FavoriteLanguage = "cpp";
        Xp = 0;
        Level = 1;
        Coins = 100;
        Lives = 5;
        MaxLives = 5;
        StreakDays = 0;
        LastLogin = DateTime::Now;
        CreatedAt = DateTime::Now;
        LessonsCompleted = 0;
        QuizzesCompleted = 0;
        PracticesCompleted = 0;
        PerfectScores = 0;
        TotalSecondsPlayed = 0;
    }

    array<int>^ Player::XpThresholds() {
        return gcnew array<int> {
            0, 150, 400, 800, 1500, 2500, 4000, 6000, 9000, 13000
        };
    }

    array<String^>^ Player::LevelTitleKeys() {
        return gcnew array<String^> {
            "level_1_title", "level_2_title", "level_3_title", "level_4_title",
            "level_5_title", "level_6_title", "level_7_title", "level_8_title",
            "level_9_title", "level_10_title"
        };
    }

    void Player::RecomputeLevel() {
        array<int>^ th = XpThresholds();
        int lvl = 1;
        for (int i = 0; i < th->Length; i++) {
            if (Xp >= th[i]) lvl = i + 1;
        }
        Level = lvl;
    }

    double Player::StreakMultiplier() {
        if (StreakDays >= 30) return 2.0;
        if (StreakDays >= 7)  return 1.5;
        if (StreakDays >= 3)  return 1.2;
        return 1.0;
    }

    int Player::AddXp(int baseAmount) {
        int gained = (int)(baseAmount * StreakMultiplier());
        Xp += gained;
        RecomputeLevel();
        return gained;
    }

    int Player::XpToNextLevel() {
        array<int>^ th = XpThresholds();
        if (Level >= th->Length) return 0;
        return th[Level] - Xp;
    }

    int Player::XpInCurrentLevel() {
        array<int>^ th = XpThresholds();
        int idx = Level - 1;
        if (idx < 0) idx = 0;
        if (idx >= th->Length) return 0;
        return Xp - th[idx];
    }
}
