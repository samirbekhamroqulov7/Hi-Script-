#pragma once
// =============================================================
// Hi Script! — модель пользователя облака (Firebase Auth).
// =============================================================

using namespace System;

namespace HiScript {

    public enum class AuthProvider {
        Anonymous,
        EmailPassword,
        Google,
        GitHub
    };

    public ref class CloudUser {
    public:
        property String^      Uid;
        property String^      Email;
        property String^      DisplayName;
        property String^      AvatarUrl;
        property String^      IdToken;
        property String^      RefreshToken;
        property DateTime     IssuedAt;
        property DateTime     ExpiresAt;
        property AuthProvider Provider;
        property bool         IsAnonymous;

        CloudUser() {
            Uid = "";
            Email = "";
            DisplayName = "";
            AvatarUrl = "";
            IdToken = "";
            RefreshToken = "";
            IssuedAt = DateTime::MinValue;
            ExpiresAt = DateTime::MinValue;
            Provider = AuthProvider::Anonymous;
            IsAnonymous = true;
        }

        bool IsTokenValid() {
            return !String::IsNullOrEmpty(IdToken) && DateTime::UtcNow < ExpiresAt;
        }
    };
}
