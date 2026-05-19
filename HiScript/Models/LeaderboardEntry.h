#pragma once
// =============================================================
// Hi Script! — модель строки рейтинга (Leaderboard)
// =============================================================

using namespace System;

namespace HiScript {

    public enum class LeaderboardType {
        GLOBAL_XP,
        SPEED_QUIZ,
        SPEED_PRACTICE,
        PERFECT_SCORES,
        STREAK_DAYS,
        CPP_MASTERS,
        PYTHON_MASTERS,
        JAVA_MASTERS,
        JAVASCRIPT_MASTERS,
        TYPESCRIPT_MASTERS,
        SWIFT_MASTERS,
        KOTLIN_MASTERS,
        FLUTTER_MASTERS,
        GO_MASTERS,
        PHP_MASTERS
    };

    public ref class LeaderboardEntry {
    public:
        property String^ PlayerId;
        property String^ PlayerName;
        property int     AvatarId;
        property String^ AvatarPath;
        property int     Rank;
        property int     Value;        // XP, секунды, штуки 100% и т.д.
        property int     Level;
        property String^ Badge;        // спец-значок (gold/silver/bronze/none)
        property DateTime Timestamp;
    };
}
