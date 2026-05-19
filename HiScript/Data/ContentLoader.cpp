#include "ContentLoader.h"
#include "../Localization/LocalizationManager.h"

using namespace System;
using namespace System::IO;
using namespace System::Xml;
using namespace System::Xml::Linq;
using namespace System::Linq;
using namespace System::Collections::Generic;
using namespace System::Globalization;

namespace HiScript {

    // Статические managed-поля инициализируются значением по умолчанию (nullptr) автоматически в CLR.
    // Внешнее определение (String^ ContentLoader::_root = nullptr;) не совместимо с v145.

    String^ ContentLoader::ContentRoot::get() {
        if (String::IsNullOrEmpty(_root)) {
            String^ exe = System::AppDomain::CurrentDomain->BaseDirectory;
            _root = Path::Combine(exe, "Content");
        }
        return _root;
    }
    void ContentLoader::ContentRoot::set(String^ v) { _root = v; }

    static String^ AttrOrEmpty(XElement^ e, String^ name) {
        if (e == nullptr) return "";
        XAttribute^ a = e->Attribute(name);
        return a == nullptr ? "" : a->Value;
    }

    static int AttrInt(XElement^ e, String^ name, int def) {
        XAttribute^ a = e->Attribute(name);
        if (a == nullptr) return def;
        int v = def;
        if (Int32::TryParse(a->Value, NumberStyles::Integer, CultureInfo::InvariantCulture, v))
            return v;
        return def;
    }

    static String^ ResolveLocalizedLessonFile(String^ root, String^ id) {
        String^ fileName = "lessons_" + id + ".xml";
        String^ code = LocalizationManager::CurrentCode;
        if (!String::IsNullOrEmpty(code)) {
            String^ exact = Path::Combine(root, code, fileName);
            if (File::Exists(exact)) return exact;
            int dash = code->IndexOf('-');
            if (dash > 0) {
                String^ parent = code->Substring(0, dash);
                String^ parentFile = Path::Combine(root, parent, fileName);
                if (File::Exists(parentFile)) return parentFile;
            }
        }
        String^ rootFile = Path::Combine(root, fileName);
        if (!String::IsNullOrEmpty(code) && code->StartsWith("ru", StringComparison::OrdinalIgnoreCase)) {
            if (File::Exists(rootFile)) return rootFile;
        }
        String^ en = Path::Combine(root, "en", fileName);
        if (File::Exists(en)) return en;
        return rootFile;
    }

    Language^ ContentLoader::LoadLanguage(String^ id) {
        String^ file = ResolveLocalizedLessonFile(ContentRoot, id);
        if (!File::Exists(file)) return nullptr;

        using System::Text::Encoding;
        String^ text = File::ReadAllText(file, Encoding::UTF8);
        text = text->TrimStart(); // удаляет ведущие пробелы/переводы строки
        XDocument^ doc = XDocument::Parse(text);

        XElement^ root = doc->Root;
        if (root == nullptr) return nullptr;

        Language^ lang = gcnew Language();
        lang->Id = AttrOrEmpty(root, "id");
        lang->Name = AttrOrEmpty(root, "name");
        lang->IconFile = AttrOrEmpty(root, "icon");
        lang->ColorHex = AttrOrEmpty(root, "color");
        lang->DescriptionKey = "lang_" + id + "_desc";

        int chapterIndex = 0;
        for each (XElement^ chEl in root->Elements("Chapter")) {
            Chapter^ ch = gcnew Chapter();
            ch->Id = AttrOrEmpty(chEl, "id");
            ch->Title = AttrOrEmpty(chEl, "title");
            ch->Icon = AttrOrEmpty(chEl, "icon");
            ch->XpReward = AttrInt(chEl, "xpReward", 100);
            ch->OrderIndex = chapterIndex++;

            int lessonIndex = 0;
            for each (XElement^ lEl in chEl->Elements("Lesson")) {
                Lesson^ lesson = gcnew Lesson();
                lesson->Id = AttrOrEmpty(lEl, "id");
                lesson->Title = AttrOrEmpty(lEl, "title");
                lesson->OrderIndex = lessonIndex++;

                XElement^ theory = lEl->Element("Theory");
                if (theory != nullptr) lesson->TheoryHtml = theory->Value;

                XElement^ video = lEl->Element("YouTubeVideo");
                if (video != nullptr) {
                    lesson->YouTubeVideoId = AttrOrEmpty(video, "id");
                    lesson->YouTubeTitle = AttrOrEmpty(video, "title");
                }

                // Quiz
                XElement^ quizEl = lEl->Element("Quiz");
                if (quizEl != nullptr) {
                    Quiz^ q = gcnew Quiz();
                    q->XpReward = AttrInt(quizEl, "xpReward", 50);
                    q->TimeLimitSeconds = AttrInt(quizEl, "timeLimit", 0);
                    for each (XElement^ qEl in quizEl->Elements("Question")) {
                        QuizQuestion^ qq = gcnew QuizQuestion();
                        qq->Type = AttrOrEmpty(qEl, "type");
                        if (String::IsNullOrEmpty(qq->Type)) qq->Type = "multiple_choice";
                        XElement^ tx = qEl->Element("Text");
                        if (tx != nullptr) qq->Text = tx->Value;
                        XElement^ codeEl = qEl->Element("Code");
                        if (codeEl != nullptr) qq->Code = codeEl->Value;
                        XElement^ ex = qEl->Element("Explanation");
                        if (ex != nullptr) qq->Explanation = ex->Value;
                        XElement^ opts = qEl->Element("Options");
                        if (opts != nullptr) {
                            for each (XElement^ optEl in opts->Elements("Option")) {
                                QuizOption^ qo = gcnew QuizOption();
                                qo->Text = optEl->Value;
                                XAttribute^ corr = optEl->Attribute("correct");
                                qo->IsCorrect = (corr != nullptr && String::Equals(corr->Value, "true",
                                    StringComparison::OrdinalIgnoreCase));
                                qq->Options->Add(qo);
                            }
                        }
                        q->Questions->Add(qq);
                    }
                    lesson->Quiz = q;
                }

                // Practice
                XElement^ pracEl = lEl->Element("Practice");
                if (pracEl != nullptr) {
                    PracticeTask^ pt = gcnew PracticeTask();
                    pt->XpReward = AttrInt(pracEl, "xpReward", 60);
                    pt->TimeLimitSeconds = AttrInt(pracEl, "timeLimit", 600);
                    pt->LanguageId = id;
                    XElement^ tt = pracEl->Element("Title");        if (tt != nullptr) pt->Title = tt->Value;
                    XElement^ dd = pracEl->Element("Description");  if (dd != nullptr) pt->Description = dd->Value;
                    XElement^ sc = pracEl->Element("StarterCode");  if (sc != nullptr) pt->StarterCode = sc->Value;
                    XElement^ eo = pracEl->Element("ExpectedOutput");if (eo != nullptr) pt->ExpectedOutput = eo->Value;
                    XElement^ sl = pracEl->Element("Solution");     if (sl != nullptr) pt->Solution = sl->Value;
                    XElement^ hh = pracEl->Element("Hints");
                    if (hh != nullptr) {
                        for each (XElement^ h in hh->Elements("Hint")) pt->Hints->Add(h->Value);
                    }
                    lesson->Practice = pt;
                }

                // MiniGame
                XElement^ mgEl = lEl->Element("MiniGame");
                if (mgEl != nullptr) {
                    MiniGame^ mg = gcnew MiniGame();
                    mg->Type = AttrOrEmpty(mgEl, "type");
                    XElement^ mgCode = mgEl->Element("Code");   if (mgCode != nullptr) mg->Code = mgCode->Value;
                    XElement^ mgBlank = mgEl->Element("Blank");  if (mgBlank != nullptr) mg->Blank = mgBlank->Value;
                    XElement^ mgOpts = mgEl->Element("Options");
                    if (mgOpts != nullptr) {
                        for each (XElement^ o in mgOpts->Elements("Option")) mg->Options->Add(o->Value);
                    }
                    lesson->MiniGame = mg;
                }

                ch->Lessons->Add(lesson);
            }
            lang->Chapters->Add(ch);
        }
        return lang;
    }

    List<Language^>^ ContentLoader::LoadAllLanguages() {
        List<Language^>^ list = gcnew List<Language^>();
        array<String^>^ ids = gcnew array<String^> {
            "cpp", "python", "java", "javascript", "typescript",
            "swift", "kotlin", "flutter", "go", "php"
        };
        for each (String^ id in ids) {
            Language^ l = LoadLanguage(id);
            if (l != nullptr) list->Add(l);
        }
        return list;
    }

    List<Achievement^>^ ContentLoader::LoadAchievements() {
        List<Achievement^>^ list = gcnew List<Achievement^>();
        String^ file = Path::Combine(ContentRoot, "achievements.xml");
        if (!File::Exists(file)) return list;
        XDocument^ doc = XDocument::Load(file);
        XElement^ root = doc->Root;
        if (root == nullptr) return list;
        for each (XElement^ aEl in root->Elements("Achievement")) {
            Achievement^ a = gcnew Achievement();
            a->Id = AttrOrEmpty(aEl, "id");
            a->TitleKey = "ach_" + a->Id + "_title";
            a->DescKey  = "ach_" + a->Id + "_desc";
            a->Icon = AttrOrEmpty(aEl, "icon");
            a->XpReward = AttrInt(aEl, "xp", 0);
            a->CoinReward = AttrInt(aEl, "coins", 0);
            a->Category = AttrOrEmpty(aEl, "category");
            XAttribute^ secret = aEl->Attribute("secret");
            a->Secret = (secret != nullptr && String::Equals(secret->Value, "true",
                StringComparison::OrdinalIgnoreCase));
            list->Add(a);
        }
        return list;
    }
}
