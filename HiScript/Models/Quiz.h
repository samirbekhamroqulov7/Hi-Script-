#pragma once
// =============================================================
// Hi Script! — модель теста (Quiz) и его вопросов
// =============================================================

using namespace System;
using namespace System::Collections::Generic;

namespace HiScript {

    public ref class QuizOption {
    public:
        property String^ Text;
        property bool    IsCorrect;
    };

    public ref class QuizQuestion {
    public:
        property String^ Type;             // multiple_choice | true_false | fill_in | code_output | find_error
        property String^ Text;
        property String^ Code;             // code snippet for code_output/find_error questions
        property String^ Explanation;
        property List<QuizOption^>^ Options;

        QuizQuestion() {
            Options = gcnew List<QuizOption^>();
            Type = "multiple_choice";
        }

        int CorrectIndex() {
            for (int i = 0; i < Options->Count; i++)
                if (Options[i]->IsCorrect) return i;
            return -1;
        }
    };

    public ref class Quiz {
    public:
        property int XpReward;
        property int TimeLimitSeconds;
        property List<QuizQuestion^>^ Questions;

        Quiz() {
            XpReward = 50;
            TimeLimitSeconds = 0;
            Questions = gcnew List<QuizQuestion^>();
        }
    };
}
