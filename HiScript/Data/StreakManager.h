#pragma once
// =============================================================
// Hi Script! — управление streak'ом игрока.
// Считает дни подряд, награждает за вехи (7/30/100), поддерживает
// заморозки (1/неделя за 100 монет).
// Сериализуется в SQLite через DatabaseManager.
// =============================================================

#include "../Models/StreakState.h"
#include "../Models/Player.h"

using namespace System;

namespace HiScript {

    public ref class StreakManager abstract sealed {
    public:
        // Загрузить из БД (или создать дефолт).
        static StreakState^ LoadOrDefault();

        // Сохранить состояние в БД.
        static void Save(StreakState^ state);

        // Зарегистрировать вход в приложение (вызывается из main.cpp).
        // Возвращает true если streak увеличился (для toast-уведомления).
        static bool RegisterDailyLogin(StreakState^ state, Player^ player);

        // Использовать заморозку (если есть). Возвращает true в случае успеха.
        static bool UseFreeze(StreakState^ state, Player^ player);

        // Купить заморозку за монеты (100). Возвращает true если успех.
        static bool BuyFreeze(StreakState^ state, Player^ player);

        // Множитель XP для текущего streak.
        static double XpMultiplier(StreakState^ state);

        // Какие вехи достигнуты в этом обновлении (для уведомлений).
        // Возвращает 0 если нет, 7/30/100 — соответствующая веха.
        static int CheckMilestone(StreakState^ before, StreakState^ after);
    };
}
