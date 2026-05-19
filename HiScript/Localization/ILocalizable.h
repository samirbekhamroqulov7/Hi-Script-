#pragma once
// =============================================================
// Hi Script! — интерфейс для форм с поддержкой локализации
// Разработчики: Hamroqulov Samirbek, Avezjanov Bobur, Sultonov Husan
// =============================================================

namespace HiScript {

    /// <summary>
    /// Интерфейс для форм, которые поддерживают автоматическое обновление локализации
    /// </summary>
    public interface class ILocalizable {
    public:
        /// <summary>
        /// Обновить все текстовые строки на форме
        /// </summary>
        void UpdateTexts();
    };
}
