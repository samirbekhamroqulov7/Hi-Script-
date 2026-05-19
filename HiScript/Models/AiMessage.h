#pragma once
// =============================================================
// Hi Script! — модель сообщения в AI Tutor.
// =============================================================

using namespace System;

namespace HiScript {

    public enum class AiRole {
        System, User, Assistant
    };

    public ref class AiMessage {
    public:
        property AiRole   Role;
        property String^  Content;
        property DateTime CreatedAt;
        property bool     IsError;

        AiMessage() {
            Role = AiRole::User;
            Content = "";
            CreatedAt = DateTime::Now;
            IsError = false;
        }
    };
}
