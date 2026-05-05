#pragma once
// =============================================================
// Hi Script! — экран практического задания.
// =============================================================

#include "../Data/PlayerProgress.h"
#include "../Models/Language.h"
#include "../Models/Lesson.h"
#include "../Controls/CodeEditor.h"

using namespace System;
using namespace System::Drawing;
using namespace System::Windows::Forms;

namespace HiScript {

    public ref class PracticeForm : public Form {
    public:
        PracticeForm(PlayerProgress^ pp, Language^ lang, Lesson^ lesson);

    private:
        PlayerProgress^ _pp;
        Language^ _lang;
        Lesson^ _lesson;
        CodeEditor^ _editor;
        TextBox^ _output;
        int _hintIndex;
        int _seconds;
        Timer^ _timer;
        Label^ _timerLabel;
        void Build();
        void OnRun(Object^ s, EventArgs^ e);
        void OnHint(Object^ s, EventArgs^ e);
        void OnReset(Object^ s, EventArgs^ e);
        void OnBack(Object^ s, EventArgs^ e);
        void OnTimer(Object^ s, EventArgs^ e);
    };
}
