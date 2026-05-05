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
        pp->Hero = p;
        pp->CompletedLessons = db->LoadCompletedLessons(p->Id);
        pp->UnlockedAchievements = db->GetUnlockedAchievements(p->Id);
        pp->UpdateStreak();
        pp->RegenerateLives();
        return pp;
    }

    void PlayerProgress::Save() {
        DatabaseManager^ db = DatabaseManager::Instance;
        db->SavePlayer(Hero);
    }

    bool PlayerProgress::MarkLessonComplete(String^ lessonId) {
        if (CompletedLessons->Contains(lessonId)) return false;
        CompletedLessons->Add(lessonId);
        DatabaseManager::Instance->SaveLessonProgress(Hero->Id, lessonId, true);
        Hero->LessonsCompleted++;
        return true;
    }

    bool PlayerProgress::UnlockAchievement(String^ achievementId) {
        if (UnlockedAchievements->Contains(achievementId)) return false;
        UnlockedAchievements->Add(achievementId);
        DatabaseManager::Instance->UnlockAchievement(Hero->Id, achievementId);
        return true;
    }

    void PlayerProgress::UpdateStreak() {
        DateTime today = DateTime::Today;
        DateTime last = Hero->LastLogin.Date;
        TimeSpan diff = today - last;
        if (diff.Days == 1) {
            Hero->StreakDays++;
        } else if (diff.Days > 1) {
            Hero->StreakDays = 1;
        }
        Hero->LastLogin = DateTime::Now;
    }

    void PlayerProgress::RegenerateLives() {
        if (Hero->Lives >= Hero->MaxLives) return;
        TimeSpan since = DateTime::Now - Hero->LastLogin;
        int regen = (int)(since.TotalMinutes / 30.0);
        if (regen <= 0) return;
        Hero->Lives = Math::Min(Hero->MaxLives, Hero->Lives + regen);
    }
}
