#include "AuthService.h"
#include "../Data/DatabaseManager.h"

using namespace System;
using namespace System::IO;
using namespace System::Net;
using namespace System::Net::Http;
using namespace System::Net::Http::Headers;
using namespace System::Text;
using namespace System::Threading::Tasks;

namespace HiScript {

    CloudUser^ AuthService::Current::get() {
        if (_current == nullptr) _current = LoadPersisted();
        return _current;
    }

    String^ AuthService::FirebaseApiKey::get() {
        return DatabaseManager::GetSetting("firebase_api_key", "");
    }
    void AuthService::FirebaseApiKey::set(String^ v) {
        DatabaseManager::SetSetting("firebase_api_key", v == nullptr ? "" : v);
    }

    static String^ EscapeJson(String^ s) {
        if (s == nullptr) return "";
        StringBuilder^ sb = gcnew StringBuilder();
        for each (wchar_t c in s) {
            switch (c) {
                case L'"':  sb->Append("\\\""); break;
                case L'\\': sb->Append("\\\\"); break;
                case L'\n': sb->Append("\\n");  break;
                case L'\r': sb->Append("\\r");  break;
                case L'\t': sb->Append("\\t");  break;
                default: sb->Append(c); break;
            }
        }
        return sb->ToString();
    }

    static String^ FindJsonString(String^ json, String^ key) {
        if (String::IsNullOrEmpty(json) || String::IsNullOrEmpty(key)) return "";
        String^ pattern = "\"" + key + "\":\"";
        int idx = json->IndexOf(pattern);
        if (idx < 0) return "";
        int start = idx + pattern->Length;
        StringBuilder^ sb = gcnew StringBuilder();
        for (int i = start; i < json->Length; i++) {
            wchar_t c = json[i];
            if (c == L'\\' && i + 1 < json->Length) {
                wchar_t n = json[i + 1];
                if (n == L'"') sb->Append('"');
                else if (n == L'n') sb->Append('\n');
                else if (n == L'\\') sb->Append('\\');
                else sb->Append(n);
                i++;
            } else if (c == L'"') {
                return sb->ToString();
            } else {
                sb->Append(c);
            }
        }
        return sb->ToString();
    }

    private ref class FirebaseAuthRequest {
    public:
        FirebaseAuthRequest(String^ endpoint, String^ body, AuthProvider provider) {
            _endpoint = endpoint;
            _body = body;
            _provider = provider;
        }

        AuthResult^ Run() {
            AuthResult^ r = gcnew AuthResult();
            try {
                String^ key = AuthService::FirebaseApiKey;
                if (String::IsNullOrEmpty(key)) {
                    r->ErrorCode = "NO_API_KEY";
                    r->ErrorMessage = "Не задан Firebase API key (Настройки → Cloud).";
                    return r;
                }
                HttpClient^ http = gcnew HttpClient();
                http->Timeout = TimeSpan::FromSeconds(20);
                String^ url = _endpoint + "?key=" + key;
                StringContent^ content = gcnew StringContent(_body, Encoding::UTF8, "application/json");
                Task<HttpResponseMessage^>^ t = http->PostAsync(url, content);
                t->Wait();
                HttpResponseMessage^ resp = t->Result;
                Task<String^>^ tBody = resp->Content->ReadAsStringAsync();
                tBody->Wait();
                String^ json = tBody->Result;
                if (!resp->IsSuccessStatusCode) {
                    r->ErrorCode = ((int)resp->StatusCode).ToString();
                    r->ErrorMessage = FindJsonString(json, "message");
                    if (String::IsNullOrEmpty(r->ErrorMessage)) r->ErrorMessage = json;
                    return r;
                }
                CloudUser^ u = gcnew CloudUser();
                u->IdToken = FindJsonString(json, "idToken");
                u->RefreshToken = FindJsonString(json, "refreshToken");
                u->Uid = FindJsonString(json, "localId");
                u->Email = FindJsonString(json, "email");
                u->DisplayName = FindJsonString(json, "displayName");
                u->Provider = _provider;
                u->IsAnonymous = (_provider == AuthProvider::Anonymous);
                u->IssuedAt = DateTime::UtcNow;
                String^ expiresInStr = FindJsonString(json, "expiresIn");
                int expiresIn = 3600;
                if (!String::IsNullOrEmpty(expiresInStr)) {
                    Int32::TryParse(expiresInStr, expiresIn);
                }
                u->ExpiresAt = DateTime::UtcNow.AddSeconds(expiresIn);
                r->User = u;
                r->Success = !String::IsNullOrEmpty(u->IdToken);
                if (r->Success) AuthService::Persist(u);
                return r;
            } catch (Exception^ ex) {
                r->ErrorCode = "EXCEPTION";
                r->ErrorMessage = ex->Message;
                return r;
            }
        }

    private:
        String^ _endpoint;
        String^ _body;
        AuthProvider _provider;
    };

    Task<AuthResult^>^ AuthService::SignUpEmailAsync(String^ email, String^ password, String^ displayName) {
        String^ body = String::Format(
            "{{\"email\":\"{0}\",\"password\":\"{1}\",\"displayName\":\"{2}\",\"returnSecureToken\":true}}",
            EscapeJson(email), EscapeJson(password), EscapeJson(displayName));
        FirebaseAuthRequest^ req = gcnew FirebaseAuthRequest(
            "https://identitytoolkit.googleapis.com/v1/accounts:signUp",
            body, AuthProvider::EmailPassword);
        return Task::Run<AuthResult^>(gcnew Func<AuthResult^>(req, &FirebaseAuthRequest::Run));
    }

    Task<AuthResult^>^ AuthService::SignInEmailAsync(String^ email, String^ password) {
        String^ body = String::Format(
            "{{\"email\":\"{0}\",\"password\":\"{1}\",\"returnSecureToken\":true}}",
            EscapeJson(email), EscapeJson(password));
        FirebaseAuthRequest^ req = gcnew FirebaseAuthRequest(
            "https://identitytoolkit.googleapis.com/v1/accounts:signInWithPassword",
            body, AuthProvider::EmailPassword);
        return Task::Run<AuthResult^>(gcnew Func<AuthResult^>(req, &FirebaseAuthRequest::Run));
    }

    Task<AuthResult^>^ AuthService::SignInAnonymousAsync() {
        String^ body = "{\"returnSecureToken\":true}";
        FirebaseAuthRequest^ req = gcnew FirebaseAuthRequest(
            "https://identitytoolkit.googleapis.com/v1/accounts:signUp",
            body, AuthProvider::Anonymous);
        return Task::Run<AuthResult^>(gcnew Func<AuthResult^>(req, &FirebaseAuthRequest::Run));
    }

    Task<AuthResult^>^ AuthService::SignInGoogleAsync() {
        // Заглушка: полноценный OAuth flow требует встроенного браузера или WebView2.
        // Реализуется в Phase 2 после подключения WebView2.
        AuthResult^ r = gcnew AuthResult();
        r->ErrorCode = "NOT_IMPLEMENTED";
        r->ErrorMessage = "Google OAuth требует WebView2 (запланирован в Phase 2).";
        return Task::FromResult(r);
    }

    Task<AuthResult^>^ AuthService::SignInGitHubAsync() {
        AuthResult^ r = gcnew AuthResult();
        r->ErrorCode = "NOT_IMPLEMENTED";
        r->ErrorMessage = "GitHub OAuth требует WebView2 (запланирован в Phase 2).";
        return Task::FromResult(r);
    }

    void AuthService::SignOut() {
        _current = nullptr;
        DatabaseManager::DeleteSetting("auth_uid");
        DatabaseManager::DeleteSetting("auth_email");
        DatabaseManager::DeleteSetting("auth_id_token");
        DatabaseManager::DeleteSetting("auth_refresh_token");
        DatabaseManager::DeleteSetting("auth_expires_at");
        DatabaseManager::DeleteSetting("auth_provider");
    }

    Task<bool>^ AuthService::RefreshTokenAsync() {
        if (_current == nullptr || String::IsNullOrEmpty(_current->RefreshToken))
            return Task::FromResult(false);
        // Реализация через securetoken.googleapis.com.
        // Для упрощения, в Phase 1 — возвращаем false (потребуется в Phase 2).
        return Task::FromResult(false);
    }

    void AuthService::Persist(CloudUser^ user) {
        if (user == nullptr) return;
        _current = user;
        DatabaseManager::SetSetting("auth_uid", user->Uid);
        DatabaseManager::SetSetting("auth_email", user->Email);
        DatabaseManager::SetSetting("auth_display_name", user->DisplayName);
        DatabaseManager::SetSetting("auth_id_token", user->IdToken);
        DatabaseManager::SetSetting("auth_refresh_token", user->RefreshToken);
        DatabaseManager::SetSetting("auth_expires_at", user->ExpiresAt.ToString("o"));
        DatabaseManager::SetSetting("auth_provider", ((int)user->Provider).ToString());
    }

    CloudUser^ AuthService::LoadPersisted() {
        String^ uid = DatabaseManager::GetSetting("auth_uid", "");
        if (String::IsNullOrEmpty(uid)) return nullptr;
        CloudUser^ u = gcnew CloudUser();
        u->Uid = uid;
        u->Email = DatabaseManager::GetSetting("auth_email", "");
        u->DisplayName = DatabaseManager::GetSetting("auth_display_name", "");
        u->IdToken = DatabaseManager::GetSetting("auth_id_token", "");
        u->RefreshToken = DatabaseManager::GetSetting("auth_refresh_token", "");
        try {
            String^ exp = DatabaseManager::GetSetting("auth_expires_at", "");
            if (!String::IsNullOrEmpty(exp)) u->ExpiresAt = DateTime::Parse(exp);
        } catch (...) {}
        try {
            int p = Int32::Parse(DatabaseManager::GetSetting("auth_provider", "0"));
            u->Provider = (AuthProvider)p;
            u->IsAnonymous = (u->Provider == AuthProvider::Anonymous);
        } catch (...) {
            u->Provider = AuthProvider::Anonymous;
            u->IsAnonymous = true;
        }
        return u;
    }
}
