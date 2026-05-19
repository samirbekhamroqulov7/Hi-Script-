#pragma once
// =============================================================
// Hi Script! — модель языка программирования
// =============================================================

#include "Chapter.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;

namespace HiScript {

    public ref class Language {
    public:
        property String^ Id;          // "cpp", "python", ...
        property String^ Name;        // "C++"
        property String^ IconFile;    // имя файла иконки
        property String^ ColorHex;    // HEX акцентного цвета
        property String^ DescriptionKey; // i18n ключ описания
        property List<Chapter^>^ Chapters;

        Language() {
            Chapters = gcnew List<Chapter^>();
        }

        Color AccentColor();

        // Сколько глав уже завершено для данного игрока?
        int CompletedChapterCount(System::Collections::Generic::HashSet<String^>^ completedLessonIds);
    };
}
