#pragma once
// =============================================================
// Hi Script! — модель главы
// =============================================================

#include "Lesson.h"

using namespace System;
using namespace System::Collections::Generic;

namespace HiScript {

    public ref class Chapter {
    public:
        property String^ Id;
        property String^ Title;
        property String^ Icon;
        property int     XpReward;
        property int     OrderIndex;
        property List<Lesson^>^ Lessons;

        Chapter() {
            Lessons = gcnew List<Lesson^>();
            XpReward = 100;
            OrderIndex = 0;
        }

        bool IsCompleted(HashSet<String^>^ completedLessons) {
            if (Lessons == nullptr || Lessons->Count == 0) return false;
            for each (Lesson^ l in Lessons) {
                if (!completedLessons->Contains(l->Id)) return false;
            }
            return true;
        }

        int CompletedLessonCount(HashSet<String^>^ completedLessons) {
            int n = 0;
            for each (Lesson^ l in Lessons) {
                if (completedLessons->Contains(l->Id)) n++;
            }
            return n;
        }

        double Progress(HashSet<String^>^ completedLessons) {
            if (Lessons == nullptr || Lessons->Count == 0) return 0.0;
            return (double)CompletedLessonCount(completedLessons) / (double)Lessons->Count;
        }
    };
}
