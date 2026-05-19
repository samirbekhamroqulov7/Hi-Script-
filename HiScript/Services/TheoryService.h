#pragma once
// =============================================================
// Hi Script! — расширенная теория для каждого урока.
// Формирует две версии объяснения: профессиональную и простым языком.
// Текст зависит от текущей локали интерфейса.
// =============================================================

#include "../Models/Language.h"
#include "../Models/Chapter.h"
#include "../Models/Lesson.h"
#include "../Localization/LocalizationManager.h"

using namespace System;
using namespace System::Text;

namespace HiScript {

    public ref class TheoryService abstract sealed {
    public:
        static String^ BuildTheory(Language^ lang, Chapter^ chapter, Lesson^ lesson, bool simpleOnly) {
            bool ru = LocalizationManager::CurrentCode == nullptr ||
                LocalizationManager::CurrentCode->StartsWith("ru", StringComparison::OrdinalIgnoreCase);

            String^ langName = lang == nullptr ? "Programming" : lang->Name;
            String^ chapterTitle = chapter == nullptr ? "Topic" : chapter->Title;
            String^ lessonTitle = lesson == nullptr ? "Lesson" : lesson->Title;
            String^ original = lesson == nullptr || String::IsNullOrEmpty(lesson->TheoryHtml)
                ? "" : lesson->TheoryHtml;

            StringBuilder^ sb = gcnew StringBuilder();
            if (ru) {
                sb->AppendLine("📘 ТЕОРИЯ УРОКА");
                sb->AppendLine("Язык: " + langName);
                sb->AppendLine("Раздел: " + chapterTitle);
                sb->AppendLine("Тема: " + lessonTitle);
                sb->AppendLine();

                if (!simpleOnly) {
                    sb->AppendLine("1) Объяснение с профессиональными терминами");
                    sb->AppendLine("В этой теме важно понимать не только готовую команду, но и модель выполнения программы: исходный код проходит через интерпретацию или компиляцию, затем рантайм выполняет инструкции в заданном порядке. Каждая инструкция должна соответствовать грамматике языка: ключевые слова, идентификаторы, литералы, операторы, разделители и блоки кода образуют синтаксическую структуру программы.");
                    sb->AppendLine();
                    sb->AppendLine("Для " + langName + " особенно важны: типы данных, область видимости переменных, порядок вычисления выражений, правила вызова функций, обработка ошибок и формат стандартного ввода/вывода. Если код выглядит правильным, но не работает, анализируй его по уровням: лексика → синтаксис → семантика → выполнение → тестовый результат.");
                    sb->AppendLine();
                    sb->AppendLine("Профессиональный подход: формулируй ожидаемый результат, проверяй инварианты, запускай минимальный пример, сравнивай фактический вывод с ожидаемым, а затем исправляй первопричину, а не симптом.");
                    sb->AppendLine();
                }

                sb->AppendLine("2) Объяснение человеческим языком");
                sb->AppendLine("Представь программу как рецепт. Компьютер делает ровно то, что написано, шаг за шагом. Если забыть скобку, кавычку, точку с запятой или отступ, компьютер не угадает смысл — он остановится или выдаст неправильный результат.");
                sb->AppendLine();
                sb->AppendLine("Главная идея темы «" + lessonTitle + "»: научиться видеть маленькую задачу, писать короткий понятный код и проверять результат. Не нужно запоминать всё сразу. Нужно понять, какой кусочек кода отвечает за ввод, какой — за обработку, а какой — за вывод.");
                sb->AppendLine();
                sb->AppendLine("3) Как изучать эту тему");
                sb->AppendLine("• прочитай пример и попробуй объяснить его одной фразой;\n• измени одно число или строку и посмотри, что поменялось;\n• сломай пример специально, чтобы увидеть ошибку;\n• исправь ошибку и запомни причину;\n• пройди тест и практику без подсказок.");
                sb->AppendLine();
                sb->AppendLine("4) Частые ошибки");
                sb->AppendLine("• копировать код без понимания;\n• не читать сообщение об ошибке;\n• менять сразу много строк;\n• путать = и ==, >= и =>;\n• забывать кавычки, скобки, отступы или разделители;\n• не сравнивать вывод с ExpectedOutput.");
                sb->AppendLine();
            } else {
                sb->AppendLine("📘 LESSON THEORY");
                sb->AppendLine("Language: " + langName);
                sb->AppendLine("Section: " + chapterTitle);
                sb->AppendLine("Topic: " + lessonTitle);
                sb->AppendLine();

                if (!simpleOnly) {
                    sb->AppendLine("1) Professional explanation");
                    sb->AppendLine("This topic is about understanding the execution model, not only memorizing a single command. Source code is interpreted or compiled, then the runtime executes instructions in order. Every instruction must match the language grammar: keywords, identifiers, literals, operators, separators and code blocks form the syntactic structure of a program.");
                    sb->AppendLine();
                    sb->AppendLine("For " + langName + ", pay attention to data types, variable scope, expression evaluation order, function calls, error handling and standard input/output. Debug by layers: lexical form → syntax → semantics → execution → test result.");
                    sb->AppendLine();
                }

                sb->AppendLine("2) Human explanation");
                sb->AppendLine("Think of a program as a recipe. The computer follows the steps exactly. If a bracket, quote, semicolon or indentation is wrong, the computer cannot guess your intention.");
                sb->AppendLine();
                sb->AppendLine("The main idea of '" + lessonTitle + "' is to write a small clear piece of code and check its result. Understand which line receives data, which line processes it and which line outputs the answer.");
                sb->AppendLine();
                sb->AppendLine("3) Study plan");
                sb->AppendLine("• read the example and explain it in one sentence;\n• change one value and observe the result;\n• intentionally break the code and read the error;\n• fix the root cause;\n• finish the quiz and practice without hints.");
                sb->AppendLine();
            }

            if (!String::IsNullOrEmpty(original)) {
                sb->AppendLine();
                sb->AppendLine(ru ? "5) Материал из урока" : "5) Lesson material");
                sb->AppendLine(original);
            }

            return sb->ToString();
        }
    };
}
