#pragma once
// =============================================================
// Hi Script! — модель достижения
// =============================================================

using namespace System;

namespace HiScript {

    public ref class Achievement {
    public:
        property String^ Id;
        property String^ TitleKey;     // i18n ключ
        property String^ DescKey;      // i18n ключ
        property String^ Icon;         // эмодзи / имя файла иконки
        property int     XpReward;
        property int     CoinReward;
        property bool    Secret;       // скрытое достижение
        property String^ Category;     // first_steps, speed, accuracy, streak, language, level, social, secret
    };
}
