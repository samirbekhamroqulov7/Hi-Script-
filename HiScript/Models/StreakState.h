#pragma once
// =============================================================
// Hi Script! — состояние streak (серии дней) игрока.
// =============================================================

using namespace System;
using namespace System::Collections::Generic;

namespace HiScript {

    public ref class StreakState {
    public:
        property int        CurrentDays;    // текущая серия
        property int        LongestDays;    // лучшая серия за всё время
        property DateTime   LastActiveDate; // последний день активности (UTC)
        property int        FreezesAvailable; // заморозок осталось
        property DateTime   LastFreezeUsed; // когда последний раз использовалась заморозка
        property bool       Milestone7;     // достигнута веха 7 дней
        property bool       Milestone30;
        property bool       Milestone100;

        StreakState() {
            CurrentDays = 0;
            LongestDays = 0;
            LastActiveDate = DateTime::MinValue;
            FreezesAvailable = 0;
            LastFreezeUsed = DateTime::MinValue;
            Milestone7 = false;
            Milestone30 = false;
            Milestone100 = false;
        }
    };
}
