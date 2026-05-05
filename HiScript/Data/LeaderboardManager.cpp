#include "LeaderboardManager.h"
#include "DatabaseManager.h"

using namespace System;
using namespace System::Collections::Generic;

namespace HiScript {

    List<LeaderboardType>^ LeaderboardManager::AllCategories() {
        List<LeaderboardType>^ list = gcnew List<LeaderboardType>();
        list->Add(LeaderboardType::GLOBAL_XP);
        list->Add(LeaderboardType::SPEED_QUIZ);
        list->Add(LeaderboardType::SPEED_PRACTICE);
        list->Add(LeaderboardType::PERFECT_SCORES);
        list->Add(LeaderboardType::STREAK_DAYS);
        list->Add(LeaderboardType::CPP_MASTERS);
        list->Add(LeaderboardType::PYTHON_MASTERS);
        list->Add(LeaderboardType::JAVA_MASTERS);
        list->Add(LeaderboardType::JAVASCRIPT_MASTERS);
        list->Add(LeaderboardType::TYPESCRIPT_MASTERS);
        list->Add(LeaderboardType::SWIFT_MASTERS);
        list->Add(LeaderboardType::KOTLIN_MASTERS);
        list->Add(LeaderboardType::FLUTTER_MASTERS);
        list->Add(LeaderboardType::GO_MASTERS);
        list->Add(LeaderboardType::PHP_MASTERS);
        return list;
    }

    List<LeaderboardEntry^>^ LeaderboardManager::Top(LeaderboardType type, int limit) {
        List<LeaderboardEntry^>^ all = DatabaseManager::Instance->GetLeaderboard(type, "all");
        if (all->Count <= limit) return all;
        List<LeaderboardEntry^>^ trimmed = gcnew List<LeaderboardEntry^>();
        for (int i = 0; i < limit; i++) trimmed->Add(all[i]);
        return trimmed;
    }

    String^ LeaderboardManager::TitleKey(LeaderboardType type) {
        switch (type) {
            case LeaderboardType::GLOBAL_XP:          return "lb_global_xp";
            case LeaderboardType::SPEED_QUIZ:         return "lb_speed_quiz";
            case LeaderboardType::SPEED_PRACTICE:     return "lb_speed_practice";
            case LeaderboardType::PERFECT_SCORES:     return "lb_perfect_scores";
            case LeaderboardType::STREAK_DAYS:        return "lb_streak_days";
            case LeaderboardType::CPP_MASTERS:        return "lb_cpp_masters";
            case LeaderboardType::PYTHON_MASTERS:     return "lb_python_masters";
            case LeaderboardType::JAVA_MASTERS:       return "lb_java_masters";
            case LeaderboardType::JAVASCRIPT_MASTERS: return "lb_javascript_masters";
            case LeaderboardType::TYPESCRIPT_MASTERS: return "lb_typescript_masters";
            case LeaderboardType::SWIFT_MASTERS:      return "lb_swift_masters";
            case LeaderboardType::KOTLIN_MASTERS:     return "lb_kotlin_masters";
            case LeaderboardType::FLUTTER_MASTERS:    return "lb_flutter_masters";
            case LeaderboardType::GO_MASTERS:         return "lb_go_masters";
            case LeaderboardType::PHP_MASTERS:        return "lb_php_masters";
        }
        return "lb_global_xp";
    }
}
