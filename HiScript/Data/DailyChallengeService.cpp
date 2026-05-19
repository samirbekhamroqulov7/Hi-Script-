#include "DailyChallengeService.h"
#include "DatabaseManager.h"

namespace HiScript {

    int DailyChallengeService::HashDate(DateTime d) {
        // Простой стабильный хэш Y*10000 + DOY.
        return d.Year * 1000 + d.DayOfYear;
    }

    List<DailyChallenge^>^ DailyChallengeService::Pool() {
        if (_pool != nullptr) return _pool;
        _pool = gcnew List<DailyChallenge^>();

        array<String^>^ langs = gcnew array<String^> {
            "cpp", "python", "java", "javascript", "typescript",
            "swift", "kotlin", "flutter", "go", "php"
        };

        // 30 заданий: смесь Quiz / Code / Practice.
        for (int i = 0; i < 30; i++) {
            DailyChallenge^ c = gcnew DailyChallenge();
            c->Id = "daily_" + i.ToString("D2");
            c->LanguageId = langs[i % langs->Length];
            switch (i % 3) {
                case 0:
                    c->Kind = DailyChallengeKind::Quiz;
                    c->TitleKey = "daily_quiz_title";
                    c->DescriptionKey = "daily_quiz_desc";
                    c->TaskRef = "quiz_basic_" + c->LanguageId;
                    c->RewardXp = 60; c->RewardCoins = 25;
                    break;
                case 1:
                    c->Kind = DailyChallengeKind::Code;
                    c->TitleKey = "daily_code_title";
                    c->DescriptionKey = "daily_code_desc";
                    c->TaskRef = "practice_intro_" + c->LanguageId;
                    c->RewardXp = 80; c->RewardCoins = 35;
                    c->DurationSeconds = 600;
                    break;
                case 2:
                    c->Kind = DailyChallengeKind::Practice;
                    c->TitleKey = "daily_practice_title";
                    c->DescriptionKey = "daily_practice_desc";
                    c->TaskRef = "practice_advanced_" + c->LanguageId;
                    c->RewardXp = 100; c->RewardCoins = 45;
                    break;
            }
            _pool->Add(c);
        }
        return _pool;
    }

    DailyChallenge^ DailyChallengeService::Today() {
        List<DailyChallenge^>^ p = Pool();
        DateTime today = DateTime::UtcNow.Date;
        int idx = HashDate(today) % p->Count;
        if (idx < 0) idx = -idx;
        DailyChallenge^ c = p[idx];
        DailyChallenge^ daily = gcnew DailyChallenge();
        daily->Id = c->Id;
        daily->Date = today;
        daily->TitleKey = c->TitleKey;
        daily->DescriptionKey = c->DescriptionKey;
        daily->Kind = c->Kind;
        daily->LanguageId = c->LanguageId;
        daily->TaskRef = c->TaskRef;
        daily->RewardXp = c->RewardXp;
        daily->RewardCoins = c->RewardCoins;
        daily->DurationSeconds = c->DurationSeconds;
        // Проверим, не завершено ли сегодня.
        String^ done = DatabaseManager::GetSetting("daily_done_" + today.ToString("yyyy-MM-dd"));
        if (done == "1") {
            daily->Completed = true;
            daily->CompletedAt = DateTime::UtcNow;
        }
        return daily;
    }

    bool DailyChallengeService::IsCompletedToday() {
        DateTime today = DateTime::UtcNow.Date;
        return DatabaseManager::GetSetting("daily_done_" + today.ToString("yyyy-MM-dd")) == "1";
    }

    bool DailyChallengeService::Complete(DailyChallenge^ challenge, Player^ player) {
        if (challenge == nullptr || player == nullptr) return false;
        if (IsCompletedToday()) return false;
        player->AddXp(challenge->RewardXp);
        player->Coins += challenge->RewardCoins;
        DatabaseManager::SetSetting("daily_done_" + challenge->Date.ToString("yyyy-MM-dd"), "1");
        return true;
    }

    List<DailyChallenge^>^ DailyChallengeService::GetHistory(int limit) {
        // Простой обзор: смотрим, какие даты помечены как выполненные.
        List<DailyChallenge^>^ list = gcnew List<DailyChallenge^>();
        DateTime today = DateTime::UtcNow.Date;
        List<DailyChallenge^>^ p = Pool();
        for (int i = 0; i < limit; i++) {
            DateTime d = today.AddDays(-i);
            String^ flag = DatabaseManager::GetSetting("daily_done_" + d.ToString("yyyy-MM-dd"));
            if (flag != "1") continue;
            int idx = HashDate(d) % p->Count;
            if (idx < 0) idx = -idx;
            DailyChallenge^ src = p[idx];
            DailyChallenge^ c = gcnew DailyChallenge();
            c->Id = src->Id;
            c->Date = d;
            c->TitleKey = src->TitleKey;
            c->DescriptionKey = src->DescriptionKey;
            c->Kind = src->Kind;
            c->LanguageId = src->LanguageId;
            c->TaskRef = src->TaskRef;
            c->RewardXp = src->RewardXp;
            c->RewardCoins = src->RewardCoins;
            c->Completed = true;
            c->CompletedAt = d.AddHours(12);
            list->Add(c);
        }
        return list;
    }

    int DailyChallengeService::SecondsUntilNext() {
        DateTime now = DateTime::UtcNow;
        DateTime tomorrow = now.Date.AddDays(1);
        TimeSpan ts = tomorrow - now;
        int s = (int)ts.TotalSeconds;
        if (s < 0) s = 0;
        return s;
    }
}
