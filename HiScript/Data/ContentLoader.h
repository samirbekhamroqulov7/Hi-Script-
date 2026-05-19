#pragma once
// =============================================================
// Hi Script! — загрузка контента уроков и достижений из XML.
// =============================================================

#include "../Models/Language.h"
#include "../Models/Achievement.h"

using namespace System;
using namespace System::Collections::Generic;

namespace HiScript {

    public ref class ContentLoader sealed {
    public:
        // Корневой каталог с XML-файлами контента (Content/).
        static property String^ ContentRoot { String^ get(); void set(String^); }

        // Загрузить язык программирования из файла lessons_<id>.xml.
        static Language^ LoadLanguage(String^ id);

        // Загрузить все 10 языков по умолчанию.
        static List<Language^>^ LoadAllLanguages();

        // Загрузить все достижения из achievements.xml.
        static List<Achievement^>^ LoadAchievements();

    private:
        static String^ _root;
    };
}
