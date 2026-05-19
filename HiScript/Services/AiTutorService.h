#pragma once
// =============================================================
// Hi Script! — AI Tutor service.
// HTTP клиент к OpenAI Chat Completions (или совместимому API).
// При отсутствии API key или ошибке сети использует локальные
// шаблоны-ответы (offline fallback).
// =============================================================

#include "../Models/AiMessage.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Threading::Tasks;

namespace HiScript {

    public ref class AiTutorService abstract sealed {
    public:
        // Текущий API key (или пусто).
        // Хранится в DatabaseManager settings под ключом "openai_key".
        static property String^ ApiKey { String^ get(); void set(String^ v); }

        // Модель (default: "gpt-4o-mini").
        static property String^ Model { String^ get(); void set(String^ v); }

        // Включить/выключить "офлайн режим" (всегда использовать fallback).
        static property bool OfflineMode { bool get(); void set(bool v); }

        // Запрос к AI: возвращает Task<String^>. Контекст — стек сообщений.
        // languageId, lessonId — для построения системного промпта.
        static Task<AiMessage^>^ AskAsync(
            List<AiMessage^>^ history,
            String^ userMessage,
            String^ languageId,
            String^ lessonId);

        // Синхронный fallback (для UI без async).
        static AiMessage^ Ask(
            List<AiMessage^>^ history,
            String^ userMessage,
            String^ languageId,
            String^ lessonId);

        // Сгенерировать системный промпт для урока.
        static String^ BuildSystemPrompt(String^ languageId, String^ lessonId);

        // Проверить доступность API (тестовый запрос).
        static Task<bool>^ HealthCheckAsync();

    private:
        static AiMessage^ FallbackAnswer(String^ userMessage, String^ languageId);
    };
}
