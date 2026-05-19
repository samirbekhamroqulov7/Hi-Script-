#pragma once
// =============================================================
// Hi Script! — единый "контекст" сессии игрока:
// игрок + завершённые уроки + разблокированные достижения.
// Используется формами для упрощения работы с прогрессом.
// =============================================================

#include "../Models/Player.h"

using namespace System;
using namespace System::Collections::Generic;

namespace HiScript {
    ref class Lesson;  // forward declaration

    public ref class PlayerProgress sealed {
    public:
        // Переименовано с "Player" на "Hero", чтобы избежать коллизии имени
        // свойства с именем типа (Player) в namespace HiScript — v145 строгий.
        property Player^                  Hero;
        property HashSet<String^>^        CompletedLessons;
        property HashSet<String^>^        UnlockedAchievements;
        property Dictionary<String^, int>^ LessonStars;

        PlayerProgress() {
            CompletedLessons = gcnew HashSet<String^>();
            UnlockedAchievements = gcnew HashSet<String^>();
            LessonStars = gcnew Dictionary<String^, int>();
        }

        // Загрузка прогресса игрока из БД.
        static PlayerProgress^ Load(String^ playerName);

        // Сохранение прогресса (Player + completed lessons + achievements).
        void Save();

        // Отметить урок как завершённый. Возвращает true, если это первое прохождение.
        bool MarkLessonComplete(String^ lessonId);

        // Проверить, разблокирован ли урок (предыдущий пройден или это первый урок).
        bool IsLessonUnlocked(String^ lessonId, System::Collections::Generic::List<HiScript::Lesson^>^ allLessons);

        // Получить количество звёзд за урок (0-3) на основе результата квиза.
        int GetLessonStars(String^ lessonId);

        // Сохранить звёзды за урок.
        void SetLessonStars(String^ lessonId, int stars);

        // Разблокировать достижение, если оно ещё не открыто.
        // Возвращает true, если действительно открыто впервые.
        bool UnlockAchievement(String^ achievementId);

        // Обновить streak в зависимости от LastLogin.
        void UpdateStreak();

        // Восстановление жизней по таймеру (1 жизнь / 30 минут).
        void RegenerateLives();
    };
}
