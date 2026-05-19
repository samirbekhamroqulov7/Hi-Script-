#include "AiTutorService.h"
#include "../Data/DatabaseManager.h"

using namespace System;
using namespace System::IO;
using namespace System::Net;
using namespace System::Net::Http;
using namespace System::Net::Http::Headers;
using namespace System::Text;
using namespace System::Threading;
using namespace System::Threading::Tasks;

namespace HiScript {

    // -- Внутренний request worker (объявлен ВЫШЕ, чтобы методы AiTutorService могли его использовать) --

    private ref class AiTutorRequest {
    public:
        AiTutorRequest(List<AiMessage^>^ hist, String^ user, String^ lang, String^ lesson) {
            _hist = hist;
            _user = user;
            _lang = lang;
            _lesson = lesson;
        }

        AiMessage^ Run() {
            AiMessage^ result = gcnew AiMessage();
            result->Role = AiRole::Assistant;
            result->CreatedAt = DateTime::Now;
            try {
                String^ key = AiTutorService::ApiKey;
                String^ model = AiTutorService::Model;
                if (String::IsNullOrEmpty(key)) {
                    result->Content = "Не настроен ключ OpenAI. Открой Настройки → AI Tutor.";
                    result->IsError = true;
                    return result;
                }

                StringBuilder^ body = gcnew StringBuilder();
                body->Append("{\"model\":\"");
                body->Append(model);
                body->Append("\",\"messages\":[");
                body->Append("{\"role\":\"system\",\"content\":\"");
                body->Append(JsonEscape(AiTutorService::BuildSystemPrompt(_lang, _lesson)));
                body->Append("\"}");
                if (_hist != nullptr) {
                    for each (AiMessage^ m in _hist) {
                        if (m == nullptr) continue;
                        body->Append(",{\"role\":\"");
                        body->Append(m->Role == AiRole::User ? "user" : (m->Role == AiRole::Assistant ? "assistant" : "system"));
                        body->Append("\",\"content\":\"");
                        body->Append(JsonEscape(m->Content));
                        body->Append("\"}");
                    }
                }
                body->Append(",{\"role\":\"user\",\"content\":\"");
                body->Append(JsonEscape(_user));
                body->Append("\"}],\"temperature\":0.7,\"max_tokens\":600}");

                HttpClient^ http = gcnew HttpClient();
                http->Timeout = TimeSpan::FromSeconds(30);
                http->DefaultRequestHeaders->Authorization =
                    gcnew AuthenticationHeaderValue("Bearer", key);
                StringContent^ content = gcnew StringContent(body->ToString(), Encoding::UTF8, "application/json");
                Task<HttpResponseMessage^>^ tResp = http->PostAsync("https://api.openai.com/v1/chat/completions", content);
                tResp->Wait();
                HttpResponseMessage^ resp = tResp->Result;
                if (!resp->IsSuccessStatusCode) {
                    result->Content = String::Format("AI API вернул ошибку: {0}", (int)resp->StatusCode);
                    result->IsError = true;
                    return result;
                }
                Task<String^>^ tBody = resp->Content->ReadAsStringAsync();
                tBody->Wait();
                String^ json = tBody->Result;
                String^ contentText = ExtractContent(json);
                if (String::IsNullOrEmpty(contentText)) {
                    result->Content = "Пустой ответ от AI.";
                    result->IsError = true;
                } else {
                    result->Content = contentText;
                }
                return result;
            } catch (Exception^ ex) {
                result->Content = String::Format("Сбой запроса к AI: {0}", ex->Message);
                result->IsError = true;
                return result;
            }
        }

        static bool HealthCheck() {
            try {
                String^ key = AiTutorService::ApiKey;
                if (String::IsNullOrEmpty(key)) return false;
                HttpClient^ http = gcnew HttpClient();
                http->Timeout = TimeSpan::FromSeconds(10);
                http->DefaultRequestHeaders->Authorization =
                    gcnew AuthenticationHeaderValue("Bearer", key);
                Task<HttpResponseMessage^>^ t = http->GetAsync("https://api.openai.com/v1/models");
                t->Wait();
                return t->Result->IsSuccessStatusCode;
            } catch (...) { return false; }
        }

    private:
        List<AiMessage^>^ _hist;
        String^ _user;
        String^ _lang;
        String^ _lesson;

        static String^ JsonEscape(String^ s) {
            if (s == nullptr) return "";
            StringBuilder^ sb = gcnew StringBuilder();
            for each (wchar_t c in s) {
                switch (c) {
                    case L'"':  sb->Append("\\\""); break;
                    case L'\\': sb->Append("\\\\"); break;
                    case L'\n': sb->Append("\\n");  break;
                    case L'\r': sb->Append("\\r");  break;
                    case L'\t': sb->Append("\\t");  break;
                    default:
                        if (c < 0x20) sb->AppendFormat("\\u{0:X4}", (int)c);
                        else sb->Append(c);
                        break;
                }
            }
            return sb->ToString();
        }

        static String^ ExtractContent(String^ json) {
            if (String::IsNullOrEmpty(json)) return "";
            int idx = json->IndexOf("\"content\":\"");
            if (idx < 0) return "";
            int start = idx + 11;
            StringBuilder^ sb = gcnew StringBuilder();
            for (int i = start; i < json->Length; i++) {
                wchar_t c = json[i];
                if (c == L'\\' && i + 1 < json->Length) {
                    wchar_t n = json[i + 1];
                    if (n == L'n') sb->Append('\n');
                    else if (n == L't') sb->Append('\t');
                    else if (n == L'r') sb->Append('\r');
                    else if (n == L'"') sb->Append('"');
                    else if (n == L'\\') sb->Append('\\');
                    else if (n == L'u' && i + 5 < json->Length) {
                        int code = Convert::ToInt32(json->Substring(i + 2, 4), 16);
                        sb->Append((wchar_t)code);
                        i += 4;
                    }
                    i++;
                } else if (c == L'"') {
                    return sb->ToString();
                } else {
                    sb->Append(c);
                }
            }
            return sb->ToString();
        }
    };

    // ---- AiTutorService impl ----

    String^ AiTutorService::ApiKey::get() {
        return DatabaseManager::GetSetting("openai_key", "");
    }
    void AiTutorService::ApiKey::set(String^ v) {
        DatabaseManager::SetSetting("openai_key", v == nullptr ? "" : v);
    }

    String^ AiTutorService::Model::get() {
        String^ v = DatabaseManager::GetSetting("openai_model", "");
        return String::IsNullOrEmpty(v) ? "gpt-4o-mini" : v;
    }
    void AiTutorService::Model::set(String^ v) {
        DatabaseManager::SetSetting("openai_model", v == nullptr ? "gpt-4o-mini" : v);
    }

    bool AiTutorService::OfflineMode::get() {
        return DatabaseManager::GetSetting("ai_offline", "0") == "1";
    }
    void AiTutorService::OfflineMode::set(bool v) {
        DatabaseManager::SetSetting("ai_offline", v ? "1" : "0");
    }

    String^ AiTutorService::BuildSystemPrompt(String^ languageId, String^ lessonId) {
        String^ langName = languageId == nullptr ? "программирование" : languageId;
        StringBuilder^ sb = gcnew StringBuilder();
        sb->Append("Ты — дружелюбный AI-наставник в обучающем приложении Hi Script! ");
        sb->Append("Помогаешь начинающим разработчикам разобраться с языком ");
        sb->Append(langName);
        sb->Append(". ");
        if (!String::IsNullOrEmpty(lessonId)) {
            sb->Append("Текущий урок: ");
            sb->Append(lessonId);
            sb->Append(". ");
        }
        sb->Append("Объясняй просто и кратко, давай рабочие примеры кода. ");
        sb->Append("Не давай сразу ответы на упражнения — сперва наводящие подсказки. ");
        sb->Append("Отвечай на том же языке, на котором задан вопрос (русский, английский и т.д.).");
        return sb->ToString();
    }

    AiMessage^ AiTutorService::FallbackAnswer(String^ userMessage, String^ languageId) {
        AiMessage^ m = gcnew AiMessage();
        m->Role = AiRole::Assistant;
        m->CreatedAt = DateTime::Now;
        if (String::IsNullOrEmpty(userMessage)) {
            m->Content = "Я готов помочь! Расскажи, какой код или концепция вызывает у тебя трудности.";
            return m;
        }
        String^ q = userMessage->ToLowerInvariant();
        if (q->Contains("ошибк") || q->Contains("error") || q->Contains("exception")) {
            m->Content = "Похоже, у тебя возникла ошибка. Покажи, пожалуйста, точный текст ошибки и кусок кода вокруг неё. "
                          "Чаще всего проблема — в опечатках, отсутствии точки с запятой, или несоответствии типов. "
                          "Внимательно прочитай сообщение об ошибке: оно почти всегда указывает на номер строки и причину.";
        } else if (q->Contains("цикл") || q->Contains("loop") || q->Contains("for") || q->Contains("while")) {
            m->Content = "Циклы повторяют блок кода нужное число раз. for(i=0; i<n; i++) обходит индексы; "
                          "while(condition) — крутится пока условие истинно. "
                          "Попробуй: цикл от 1 до 10, выводящий каждое число.";
        } else if (q->Contains("функц") || q->Contains("function") || q->Contains("def ") || q->Contains("метод")) {
            m->Content = "Функция — это именованный блок кода с входными параметрами и (опционально) возвращаемым значением. "
                          "Создавай функции, когда повторяешь логику или хочешь сделать код понятнее. "
                          "Имена функций — глаголы: calculateSum, parseInput, isValidEmail.";
        } else if (q->Contains("масс") || q->Contains("array") || q->Contains("список") || q->Contains("list")) {
            m->Content = "Массив (или список) — это упорядоченный набор элементов. Доступ по индексу: arr[0]. "
                          "Длина: arr.length / len(arr). Перебор обычно через цикл for.";
        } else {
            m->Content = String::Format(
                "(Офлайн-режим) Отличный вопрос про {0}! Чтобы я помог точнее, попробуй сформулировать его конкретнее: "
                "что ты хочешь сделать, что пробовал, какой результат? "
                "Или подключи API-ключ OpenAI в настройках, чтобы получить полный AI-ответ.",
                languageId == nullptr ? "программирование" : languageId);
        }
        return m;
    }

    Task<AiMessage^>^ AiTutorService::AskAsync(
        List<AiMessage^>^ history,
        String^ userMessage,
        String^ languageId,
        String^ lessonId)
    {
        if (OfflineMode || String::IsNullOrEmpty(ApiKey)) {
            return Task::FromResult(FallbackAnswer(userMessage, languageId));
        }
        AiTutorRequest^ req = gcnew AiTutorRequest(history, userMessage, languageId, lessonId);
        return Task::Run<AiMessage^>(gcnew Func<AiMessage^>(req, &AiTutorRequest::Run));
    }

    AiMessage^ AiTutorService::Ask(
        List<AiMessage^>^ history,
        String^ userMessage,
        String^ languageId,
        String^ lessonId)
    {
        if (OfflineMode || String::IsNullOrEmpty(ApiKey)) {
            return FallbackAnswer(userMessage, languageId);
        }
        try {
            AiTutorRequest^ req = gcnew AiTutorRequest(history, userMessage, languageId, lessonId);
            return req->Run();
        } catch (...) {
            return FallbackAnswer(userMessage, languageId);
        }
    }

    Task<bool>^ AiTutorService::HealthCheckAsync() {
        if (String::IsNullOrEmpty(ApiKey)) return Task::FromResult(false);
        return Task::Run<bool>(gcnew Func<bool>(&AiTutorRequest::HealthCheck));
    }
}
