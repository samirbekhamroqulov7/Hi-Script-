#pragma once
// =============================================================
// Hi Script! — модель урока
// =============================================================

#include "Quiz.h"
#include "PracticeTask.h"
#include "MiniGame.h"

using namespace System;
using namespace System::Collections::Generic;

namespace HiScript {

    public ref class Lesson {
    public:
        property String^ Id;
        property String^ Title;
        property String^ TheoryHtml;       // HTML/RTF с подсветкой
        property String^ YouTubeVideoId;
        property String^ YouTubeTitle;
        property Quiz^ Quiz;
        property PracticeTask^ Practice;
        property MiniGame^ MiniGame;
        property int OrderIndex;

        Lesson() {
            OrderIndex = 0;
        }
    };
}
