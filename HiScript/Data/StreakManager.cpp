#include "StreakManager.h"
#include "DatabaseManager.h"

namespace HiScript {

    StreakState^ StreakManager::LoadOrDefault() {
        StreakState^ s = gcnew StreakState();
        try {
            // Используем таблицу settings (key/value).
            // Ключи: streak_days, streak_longest, streak_last_active,
            //        streak_freezes, streak_last_freeze, streak_m7, streak_m30, streak_m100.
            String^ days = DatabaseManager::GetSetting("streak_days");
            if (!String::IsNullOrEmpty(days)) s->CurrentDays = Int32::Parse(days);
            String^ longest = DatabaseManager::GetSetting("streak_longest");
            if (!String::IsNullOrEmpty(longest)) s->LongestDays = Int32::Parse(longest);
            String^ last = DatabaseManager::GetSetting("streak_last_active");
            if (!String::IsNullOrEmpty(last)) s->LastActiveDate = DateTime::Parse(last);
            String^ frz = DatabaseManager::GetSetting("streak_freezes");
            if (!String::IsNullOrEmpty(frz)) s->FreezesAvailable = Int32::Parse(frz);
            String^ lastFrz = DatabaseManager::GetSetting("streak_last_freeze");
            if (!String::IsNullOrEmpty(lastFrz)) s->LastFreezeUsed = DateTime::Parse(lastFrz);
            s->Milestone7   = DatabaseManager::GetSetting("streak_m7")   == "1";
            s->Milestone30  = DatabaseManager::GetSetting("streak_m30")  == "1";
            s->Milestone100 = DatabaseManager::GetSetting("streak_m100") == "1";
        } catch (...) {}
        return s;
    }

    void StreakManager::Save(StreakState^ state) {
        if (state == nullptr) return;
        try {
            DatabaseManager::SetSetting("streak_days",        state->CurrentDays.ToString());
            DatabaseManager::SetSetting("streak_longest",     state->LongestDays.ToString());
            DatabaseManager::SetSetting("streak_last_active", state->LastActiveDate.ToString("o"));
            DatabaseManager::SetSetting("streak_freezes",     state->FreezesAvailable.ToString());
            DatabaseManager::SetSetting("streak_last_freeze", state->LastFreezeUsed.ToString("o"));
            DatabaseManager::SetSetting("streak_m7",   state->Milestone7   ? "1" : "0");
            DatabaseManager::SetSetting("streak_m30",  state->Milestone30  ? "1" : "0");
            DatabaseManager::SetSetting("streak_m100", state->Milestone100 ? "1" : "0");
        } catch (...) {}
    }

    bool StreakManager::RegisterDailyLogin(StreakState^ state, Player^ player) {
        if (state == nullptr) return false;
        DateTime today = DateTime::Today;
        if (state->LastActiveDate.Date == today) {
            // Уже залогинен сегодня — без изменений.
            return false;
        }
        TimeSpan gap = today - state->LastActiveDate.Date;
        if (gap.TotalDays <= 1.5) {
            state->CurrentDays++;
        } else if (state->FreezesAvailable > 0 && gap.TotalDays <= 7.0) {
            // Авто-применение заморозки.
            state->FreezesAvailable--;
            state->LastFreezeUsed = DateTime::Now;
            state->CurrentDays++;
        } else {
            state->CurrentDays = 1;
        }
        if (state->CurrentDays > state->LongestDays) state->LongestDays = state->CurrentDays;
        state->LastActiveDate = today;
        if (player != nullptr) player->StreakDays = state->CurrentDays;
        Save(state);
        return true;
    }

    bool StreakManager::UseFreeze(StreakState^ state, Player^ player) {
        if (state == nullptr || state->FreezesAvailable <= 0) return false;
        state->FreezesAvailable--;
        state->LastFreezeUsed = DateTime::Now;
        Save(state);
        return true;
    }

    bool StreakManager::BuyFreeze(StreakState^ state, Player^ player) {
        if (state == nullptr || player == nullptr) return false;
        const int price = 100;
        if (player->Coins < price) return false;
        player->Coins -= price;
        state->FreezesAvailable++;
        Save(state);
        return true;
    }

    double StreakManager::XpMultiplier(StreakState^ state) {
        if (state == nullptr) return 1.0;
        if (state->CurrentDays >= 100) return 3.0;
        if (state->CurrentDays >= 30)  return 2.0;
        if (state->CurrentDays >= 7)   return 1.5;
        if (state->CurrentDays >= 3)   return 1.2;
        return 1.0;
    }

    int StreakManager::CheckMilestone(StreakState^ before, StreakState^ after) {
        if (before == nullptr || after == nullptr) return 0;
        if (!before->Milestone100 && after->CurrentDays >= 100) {
            after->Milestone100 = true; Save(after); return 100;
        }
        if (!before->Milestone30 && after->CurrentDays >= 30) {
            after->Milestone30 = true; Save(after); return 30;
        }
        if (!before->Milestone7 && after->CurrentDays >= 7) {
            after->Milestone7 = true; Save(after); return 7;
        }
        return 0;
    }
}
