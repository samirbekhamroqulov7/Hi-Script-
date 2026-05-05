#include "PlayerProgress.h"
#include "DatabaseManager.h"

using namespace System;

namespace HiScript {

    PlayerProgress^ PlayerProgress::Load(String^ playerName) {
        DatabaseManager^ db = DatabaseManager::Instance;
        Player^ p = db->LoadPlayer(playerName);
        if (p == nullptr) {
            p = gcnew HiScript::Player();
            p->Name = playerName;
        }
        PlayerProgress^ pp = gcnew PlayerProgress();
        pp->Player = p;
        pp->CompletedLessons = db->LoadCompletedLessons(p->Id);
        pp->UnlockedAchievements = db->GetUnlockedAchievements(p->Id);
        pp->UpdateStreak();
        pp->RegenerateLives();
        return pp;
    }

    void PlayerProgress::Save() {
        DatabaseManager^ db = DatabaseManager::Instance;
        db->SavePlayer(Player);
    }

    bool PlayerProgress::MarkLessonComplete(String^ lessonId) {
        if (CompletedLessons->Contains(lessonId)) return false;
        CompletedLessons->Add(lessonId);
        DatabaseManager::Instance->SaveLessonProgress(Player->Id, lessonId, true);
        Player->LessonsCompleted++;
        return true;
    }

    bool PlayerProgress::UnlockAchievement(String^ achievementId) {
        if (UnlockedAchievements->Contains(achievementId)) return false;
        UnlockedAchievements->Add(achievementId);
        DatabaseManager::Instance->UnlockAchievement(Player->Id, achievementId);
        return true;
    }

    void PlayerProgress::UpdateStreak() {
        DateTime today = DateTime::Today;
        DateTime last = Player->LastLogin.Date;
        TimeSpan diff = today - last;
        if (diff.Days == 1) {
            Player->StreakDays++;
        } else if (diff.Days > 1) {
            Player->StreakDays = 1;
        }
        Player->LastLogin = DateTime::Now;
    }

    void PlayerProgress::RegenerateLives() {
        if (Player->Lives >= Player->MaxLives) return;
        TimeSpan since = DateTime::Now - Player->LastLogin;
        int regen = (int)(since.TotalMinutes / 30.0);
        if (regen <= 0) return;
        Player->Lives = Math::Min(Player->MaxLives, Player->Lives + regen);
    }
}
