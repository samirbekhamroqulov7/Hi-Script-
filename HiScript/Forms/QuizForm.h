#pragma once
// =============================================================
// Hi Script! — экран теста с таймером и подсчётом баллов.
// =============================================================

#include "../Data/PlayerProgress.h"
#include "../Models/Lesson.h"
#include "../Controls/NeonButton.h"
#include "../Controls/NeonProgressBar.h"

using namespace System;
using namespace System::Drawing;
using namespace System::Windows::Forms;

namespace HiScript {

    public ref class QuizForm : public Form {
    public:
        QuizForm(PlayerProgress^ pp, Lesson^ lesson);

    private:
        PlayerProgress^ _pp;
        Lesson^ _lesson;
        int _idx;
        int _correct;
        int _selected;
        int _seconds;
        Timer^ _timer;
        Label^ _qText;
        Label^ _qNum;
        Label^ _timerLabel;
        NeonProgressBar^ _progress;
        array<NeonButton^>^ _options;
        NeonButton^ _next;
        void Build();
        void ShowQuestion();
        void OnAnswer(Object^ s, EventArgs^ e);
        void OnNext(Object^ s, EventArgs^ e);
        void OnTimer(Object^ s, EventArgs^ e);
        void Finish();
    };
}
