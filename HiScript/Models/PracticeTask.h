#pragma once
// =============================================================
// Hi Script! — модель практического задания
// =============================================================

using namespace System;
using namespace System::Collections::Generic;

namespace HiScript {

    public ref class PracticeTask {
    public:
        property String^ Title;
        property String^ Description;
        property String^ StarterCode;
        property String^ ExpectedOutput;
        property String^ Solution;
        property int     XpReward;
        property int     TimeLimitSeconds;
        property String^ LanguageId;       // cpp, python, ...
        property List<String^>^ Hints;

        PracticeTask() {
            XpReward = 60;
            TimeLimitSeconds = 600;
            Hints = gcnew List<String^>();
        }
    };
}
