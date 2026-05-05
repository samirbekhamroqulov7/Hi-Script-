#pragma once
// =============================================================
// Hi Script! — экран теории урока.
// =============================================================

#include "../Data/PlayerProgress.h"
#include "../Models/Language.h"
#include "../Models/Chapter.h"
#include "../Models/Lesson.h"

using namespace System;
using namespace System::Drawing;
using namespace System::Windows::Forms;

namespace HiScript {

    public ref class LessonForm : public Form {
    public:
        LessonForm(PlayerProgress^ pp, Language^ lang, Chapter^ chapter, Lesson^ lesson);

    private:
        PlayerProgress^ _pp;
        Language^ _lang;
        Chapter^ _chapter;
        Lesson^ _lesson;
        RichTextBox^ _theory;
        void Build();
        void OnVideo(Object^ s, EventArgs^ e);
        void OnQuiz(Object^ s, EventArgs^ e);
        void OnPractice(Object^ s, EventArgs^ e);
        void OnBack(Object^ s, EventArgs^ e);
    };
}
