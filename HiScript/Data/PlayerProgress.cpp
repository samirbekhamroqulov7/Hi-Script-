#include "PlayerProgress.h"
#include "DatabaseManager.h"
#include "../Models/Lesson.h"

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

    bool PlayerProgress::IsLessonUnlocked(String^ lessonId, System::Collections::Generic::List<Lesson^>^ allLessons) {
        if (allLessons == nullptr || allLessons->Count == 0) return true;
        // First lesson is always unlocked
        if (allLessons[0]->Id == lessonId) return true;
        // Find this lesson and check if previous is completed
        for (int i = 1; i < allLessons->Count; i++) {
            if (allLessons[i]->Id == lessonId) {
                return CompletedLessons->Contains(allLessons[i - 1]->Id);
            }
        }
        return false;
    }

    int PlayerProgress::GetLessonStars(String^ lessonId) {
        int stars = 0;
        if (LessonStars->TryGetValue(lessonId, stars)) return stars;
        return 0;
    }

    void PlayerProgress::SetLessonStars(String^ lessonId, int stars) {
        if (LessonStars->ContainsKey(lessonId)) {
            if (stars > LessonStars[lessonId])
                LessonStars[lessonId] = stars;
        } else {
            LessonStars->Add(lessonId, stars);
        }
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
        // 1 жизнь каждые ~5 часов (полное восстановление за 24 часа при 5 жизнях)
        int regen = (int)(since.TotalHours / 4.8);
        if (regen <= 0) return;
        Hero->Lives = Math::Min(Hero->MaxLives, Hero->Lives + regen);
    }
}
