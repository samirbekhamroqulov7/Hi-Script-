#pragma once
// =============================================================
// Hi Script! — Генератор контента мирового уровня
// Создает 700+ заданий для каждого языка программирования
// с поддержкой 170+ языков интерфейса
// Разработчики: Hamroqulov Samirbek, Avezjanov Bobur, Sultonov Husan
// =============================================================

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Text;
using namespace System::IO;

namespace HiScript {

    // Уровни сложности заданий
    public enum class DifficultyLevel {
        Beginner,      // 1-100: Основы
        Elementary,    // 101-200: Базовые концепции
        Intermediate,  // 201-400: Средний уровень
        Advanced,      // 401-600: Продвинутый
        Expert         // 601-700: Эксперт
    };

    // Типы заданий
    public enum class TaskType {
        Theory,        // Теоретический урок
        Quiz,          // Тест с вопросами
        Practice,      // Практическое задание
        Challenge,     // Сложная задача
        Project        // Мини-проект
    };

    // Категории тем программирования
    public ref class TopicCategory {
    public:
        String^ Id;
        String^ Name;
        array<String^>^ Subtopics;
        int MinLevel;
        int MaxLevel;
    };

    // Шаблон задания
    public ref class TaskTemplate {
    public:
        String^ Id;
        String^ Title;
        String^ Category;
        DifficultyLevel Difficulty;
        TaskType Type;
        int XpReward;
        String^ TheoryContent;
        List<String^>^ QuizQuestions;
        String^ PracticeDescription;
        String^ StarterCode;
        String^ Solution;
        List<String^>^ Hints;
        String^ VideoId;
    };

    // Генератор контента
    public ref class ContentGenerator abstract sealed {
    public:
        // Генерация полного курса для языка (700+ заданий)
        static void GenerateFullCourse(String^ languageId, String^ languageName, String^ outputPath);

        // Генерация конкретной категории заданий
        static List<TaskTemplate^>^ GenerateCategory(String^ languageId, TopicCategory^ category, int startIndex);

        // Генерация теоретического урока
        static TaskTemplate^ GenerateTheoryLesson(String^ languageId, String^ topic, int index, DifficultyLevel difficulty);

        // Генерация теста
        static TaskTemplate^ GenerateQuiz(String^ languageId, String^ topic, int index, DifficultyLevel difficulty);

        // Генерация практического задания
        static TaskTemplate^ GeneratePractice(String^ languageId, String^ topic, int index, DifficultyLevel difficulty);

        // Генерация сложной задачи
        static TaskTemplate^ GenerateChallenge(String^ languageId, String^ topic, int index, DifficultyLevel difficulty);

        // Генерация мини-проекта
        static TaskTemplate^ GenerateProject(String^ languageId, String^ topic, int index);

        // Получить все категории тем для языка
        static List<TopicCategory^>^ GetTopicCategories(String^ languageId);

        // Сохранить курс в XML
        static void SaveCourseToXml(String^ languageId, String^ languageName, List<TaskTemplate^>^ tasks, String^ outputPath);

        // Генерация ключей локализации для всех 170+ языков
        static void GenerateLocalizationKeys(List<TaskTemplate^>^ tasks, String^ localizationPath);

    private:
        // Получить стартовый код для языка
        static String^ GetStarterCodeTemplate(String^ languageId, String^ taskType);

        // Получить примеры кода для темы
        static String^ GetCodeExample(String^ languageId, String^ topic, DifficultyLevel difficulty);

        // Генерация вопросов для теста
        static List<String^>^ GenerateQuizQuestions(String^ languageId, String^ topic, int count);

        // Генерация подсказок
        static List<String^>^ GenerateHints(String^ languageId, String^ topic, int count);

        // Получить YouTube видео ID для темы
        static String^ GetVideoId(String^ languageId, String^ topic);
    };

    // Определения тем для каждого языка программирования
    public ref class LanguageTopics abstract sealed {
    public:
        // C++ темы (70 категорий × 10 заданий = 700+)
        static List<TopicCategory^>^ GetCppTopics();

        // Python темы
        static List<TopicCategory^>^ GetPythonTopics();

        // Java темы
        static List<TopicCategory^>^ GetJavaTopics();

        // JavaScript темы
        static List<TopicCategory^>^ GetJavaScriptTopics();

        // TypeScript темы
        static List<TopicCategory^>^ GetTypeScriptTopics();

        // Go темы
        static List<TopicCategory^>^ GetGoTopics();

        // Swift темы
        static List<TopicCategory^>^ GetSwiftTopics();

        // Kotlin темы
        static List<TopicCategory^>^ GetKotlinTopics();

        // PHP темы
        static List<TopicCategory^>^ GetPhpTopics();

        // Flutter темы
        static List<TopicCategory^>^ GetFlutterTopics();
    };
}
