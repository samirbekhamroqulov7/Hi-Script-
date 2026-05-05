#pragma once
// =============================================================
// Hi Script! — обёртка над DatabaseManager для рейтингов.
// =============================================================

#include "../Models/LeaderboardEntry.h"

using namespace System;
using namespace System::Collections::Generic;

namespace HiScript {

    public ref class LeaderboardManager abstract sealed {
    public:
        // Категории, отображаемые в UI рейтингов.
        static List<LeaderboardType>^ AllCategories();

        // Получить топ-N для типа рейтинга.
        static List<LeaderboardEntry^>^ Top(LeaderboardType type, int limit);

        // Локализованное название типа.
        static String^ TitleKey(LeaderboardType type);
    };
}
