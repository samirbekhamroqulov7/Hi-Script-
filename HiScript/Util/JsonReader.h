#pragma once
// =============================================================
// Hi Script! — минимальный JSON-парсер (managed C++/CLI)
// Используется LocalizationManager и SettingsForm.
// Поддерживает: object, array, string, number, bool, null,
// вложенные объекты. Не поддерживает экспоненциальные числа.
// Все строки UTF-8 / UTF-16; BOM пропускается автоматически.
// Разработчики: Hamroqulov Samirbek, Avezjanov Bobur, Sultonov Husan
// =============================================================

using namespace System;
using namespace System::Collections::Generic;

namespace HiScript {

    public ref class JsonValue {
    public:
        enum class Kind { Null, Bool, Number, String, Array, Object };

        Kind   Type;
        bool   BoolValue;
        double NumValue;
        String^ StrValue;
        List<JsonValue^>^ ArrValue;
        Dictionary<String^, JsonValue^>^ ObjValue;

        JsonValue() {
            Type = Kind::Null;
            BoolValue = false;
            NumValue = 0.0;
            StrValue = nullptr;
            ArrValue = nullptr;
            ObjValue = nullptr;
        }

        bool IsObject() { return Type == Kind::Object; }
        bool IsArray()  { return Type == Kind::Array;  }
        bool IsString() { return Type == Kind::String; }

        String^ AsString(String^ defaultValue) {
            return Type == Kind::String && StrValue != nullptr ? StrValue : defaultValue;
        }

        JsonValue^ Get(String^ key) {
            if (Type == Kind::Object && ObjValue != nullptr && ObjValue->ContainsKey(key))
                return ObjValue[key];
            return nullptr;
        }
    };

    public ref class JsonReader abstract sealed {
    public:
        static JsonValue^ Parse(String^ text);
        static JsonValue^ ParseFile(String^ path);
    };
}
