#pragma once
// =============================================================
// Hi Script! — сервис ежедневных заданий.
// Содержит пул заданий и отдает Today() — задание на текущий день
// (детерминированно по дате, так что у всех пользователей одно и то же).
// =============================================================

#include "../Models/DailyChallenge.h"
#include "../Models/Player.h"

using namespace System;
using namespace System::Collections::Generic;

namespace HiScript {

    public ref class DailyChallengeService abstract sealed {
    public:
        // Сегодняшнее задание (детерминированное по дате).
        static DailyChallenge^ Today();

        // Завершить задание (начислить XP/coins, пометить выполненным).
        // Возвращает true если задание было выполнено впервые (награды начислены).
        static bool Complete(DailyChallenge^ challenge, Player^ player);

        // Уже выполнено сегодня?
        static bool IsCompletedToday();

        // История выполненных заданий (последние N).
        static List<DailyChallenge^>^ GetHistory(int limit);

        // Сколько секунд до следующего задания (полночь UTC).
        static int SecondsUntilNext();

    private:
        static List<DailyChallenge^>^ Pool();
        static List<DailyChallenge^>^ _pool;
        static int    HashDate(DateTime d);
    };
}
