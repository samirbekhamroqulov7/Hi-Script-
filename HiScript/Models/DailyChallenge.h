#pragma once
// =============================================================
// Hi Script! — модель ежедневного задания.
// =============================================================

using namespace System;

namespace HiScript {

    public enum class DailyChallengeKind {
        Code,    // написать код
        Quiz,    // ответить на квиз
        Practice // решить практику
    };

    public ref class DailyChallenge {
    public:
        property String^  Id;
        property DateTime Date;       // дата выдачи
        property String^  TitleKey;   // ключ локализации
        property String^  DescriptionKey;
        property DailyChallengeKind Kind;
        property String^  LanguageId; // язык программирования
        property String^  TaskRef;    // id урока/квиза/практики
        property int      RewardXp;
        property int      RewardCoins;
        property int      DurationSeconds; // ограничение по времени, 0 = без лимита
        property bool     Completed;
        property DateTime CompletedAt;

        DailyChallenge() {
            Id = "";
            Date = DateTime::Today;
            TitleKey = "daily_challenge_default_title";
            DescriptionKey = "daily_challenge_default_description";
            Kind = DailyChallengeKind::Quiz;
            LanguageId = "python";
            TaskRef = "";
            RewardXp = 50;
            RewardCoins = 25;
            DurationSeconds = 0;
            Completed = false;
            CompletedAt = DateTime::MinValue;
        }
    };
}
