#pragma once
// =============================================================
// Hi Script! — сервис авторизации (Firebase Auth REST API).
// Поддерживает: Email/Password, Anonymous, Google OAuth, GitHub OAuth.
// Хранит токены в DatabaseManager settings.
// При первом запуске без логина — анонимный пользователь.
// =============================================================

#include "../Models/CloudUser.h"

using namespace System;
using namespace System::Threading::Tasks;

namespace HiScript {

    // Результат авторизации.
    public ref class AuthResult {
    public:
        property bool       Success;
        property CloudUser^ User;
        property String^    ErrorMessage;
        property String^    ErrorCode;
        AuthResult() {
            Success = false;
            User = nullptr;
            ErrorMessage = "";
            ErrorCode = "";
        }
    };

    public ref class AuthService abstract sealed {
    public:
        // Текущий авторизованный пользователь (или nullptr если не залогинен).
        static property CloudUser^ Current { CloudUser^ get(); }

        // Firebase API key (хранится в settings под "firebase_api_key").
        static property String^ FirebaseApiKey { String^ get(); void set(String^ v); }

        // Регистрация с email/password.
        static Task<AuthResult^>^ SignUpEmailAsync(String^ email, String^ password, String^ displayName);

        // Логин с email/password.
        static Task<AuthResult^>^ SignInEmailAsync(String^ email, String^ password);

        // Анонимный логин (получает временный uid).
        static Task<AuthResult^>^ SignInAnonymousAsync();

        // Google OAuth (открывает браузер для consent flow).
        // Реализация будет требовать Web auth flow + redirect URI handler.
        static Task<AuthResult^>^ SignInGoogleAsync();

        // GitHub OAuth.
        static Task<AuthResult^>^ SignInGitHubAsync();

        // Выход.
        static void SignOut();

        // Обновить ID-токен через refresh_token.
        static Task<bool>^ RefreshTokenAsync();

        // Сохранить текущего пользователя в settings.
        static void Persist(CloudUser^ user);

        // Загрузить сохранённого пользователя из settings (вызывается при старте приложения).
        static CloudUser^ LoadPersisted();

    private:
        static CloudUser^ _current;
    };
}
