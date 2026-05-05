#include "JsonReader.h"

using namespace System;
using namespace System::IO;
using namespace System::Text;
using namespace System::Globalization;
using namespace System::Collections::Generic;

namespace HiScript {

    // Внутренний класс-парсер.
    private ref class JsonParser {
    private:
        String^ src;
        int pos;
        int len;

        void Skip() {
            while (pos < len) {
                wchar_t c = src[pos];
                if (c == ' ' || c == '\t' || c == '\r' || c == '\n') { pos++; }
                else break;
            }
        }

        bool Match(wchar_t c) {
            Skip();
            if (pos < len && src[pos] == c) { pos++; return true; }
            return false;
        }

        void Expect(wchar_t c) {
            if (!Match(c)) throw gcnew FormatException(
                String::Format("JSON: ожидался символ '{0}' в позиции {1}", c, pos));
        }

        String^ ParseString() {
            Skip();
            Expect(L'"');
            StringBuilder^ sb = gcnew StringBuilder();
            while (pos < len) {
                wchar_t c = src[pos++];
                if (c == L'"') return sb->ToString();
                if (c == L'\\' && pos < len) {
                    wchar_t e = src[pos++];
                    switch (e) {
                        case L'"':  sb->Append(L'"'); break;
                        case L'\\': sb->Append(L'\\'); break;
                        case L'/':  sb->Append(L'/'); break;
                        case L'b':  sb->Append(L'\b'); break;
                        case L'f':  sb->Append(L'\f'); break;
                        case L'n':  sb->Append(L'\n'); break;
                        case L'r':  sb->Append(L'\r'); break;
                        case L't':  sb->Append(L'\t'); break;
                        case L'u': {
                            if (pos + 4 > len) throw gcnew FormatException("JSON: bad \\u escape");
                            String^ hex = src->Substring(pos, 4);
                            int cp = Int32::Parse(hex, NumberStyles::HexNumber, CultureInfo::InvariantCulture);
                            sb->Append((wchar_t)cp);
                            pos += 4;
                            break;
                        }
                        default: sb->Append(e); break;
                    }
                } else {
                    sb->Append(c);
                }
            }
            throw gcnew FormatException("JSON: незавершённая строка");
        }

        JsonValue^ ParseNumber() {
            Skip();
            int start = pos;
            if (pos < len && (src[pos] == L'-' || src[pos] == L'+')) pos++;
            while (pos < len) {
                wchar_t c = src[pos];
                if ((c >= L'0' && c <= L'9') || c == L'.' || c == L'e' || c == L'E' || c == L'+' || c == L'-') pos++;
                else break;
            }
            String^ num = src->Substring(start, pos - start);
            JsonValue^ v = gcnew JsonValue();
            v->Type = JsonValue::Kind::Number;
            v->NumValue = Double::Parse(num, CultureInfo::InvariantCulture);
            return v;
        }

        JsonValue^ ParseValue() {
            Skip();
            if (pos >= len) throw gcnew FormatException("JSON: преждевременный конец");
            wchar_t c = src[pos];
            if (c == L'{') return ParseObject();
            if (c == L'[') return ParseArray();
            if (c == L'"') {
                JsonValue^ v = gcnew JsonValue();
                v->Type = JsonValue::Kind::String;
                v->StrValue = ParseString();
                return v;
            }
            if (c == L't' || c == L'f') {
                bool tru = (c == L't');
                String^ token = tru ? "true" : "false";
                if (pos + token->Length <= len && src->Substring(pos, token->Length) == token) {
                    pos += token->Length;
                    JsonValue^ v = gcnew JsonValue();
                    v->Type = JsonValue::Kind::Bool;
                    v->BoolValue = tru;
                    return v;
                }
            }
            if (c == L'n') {
                if (pos + 4 <= len && src->Substring(pos, 4) == "null") {
                    pos += 4;
                    return gcnew JsonValue();
                }
            }
            return ParseNumber();
        }

        JsonValue^ ParseObject() {
            Expect(L'{');
            JsonValue^ v = gcnew JsonValue();
            v->Type = JsonValue::Kind::Object;
            v->ObjValue = gcnew Dictionary<String^, JsonValue^>();
            Skip();
            if (Match(L'}')) return v;
            while (true) {
                String^ key = ParseString();
                Expect(L':');
                JsonValue^ value = ParseValue();
                v->ObjValue[key] = value;
                Skip();
                if (Match(L',')) continue;
                Expect(L'}');
                return v;
            }
        }

        JsonValue^ ParseArray() {
            Expect(L'[');
            JsonValue^ v = gcnew JsonValue();
            v->Type = JsonValue::Kind::Array;
            v->ArrValue = gcnew List<JsonValue^>();
            Skip();
            if (Match(L']')) return v;
            while (true) {
                v->ArrValue->Add(ParseValue());
                Skip();
                if (Match(L',')) continue;
                Expect(L']');
                return v;
            }
        }

    public:
        JsonParser(String^ text) {
            // Удаляем BOM, если он есть (на случай, если File::ReadAllText не очистил)
            if (text != nullptr && text->Length > 0 && text[0] == (wchar_t)0xFEFF) {
                text = text->Substring(1);
            }
            src = text;
            pos = 0;
            len = text == nullptr ? 0 : text->Length;
        }

        JsonValue^ ParseRoot() {
            Skip();
            JsonValue^ v = ParseValue();
            return v;
        }
    };

    JsonValue^ JsonReader::Parse(String^ text) {
        if (String::IsNullOrEmpty(text)) return gcnew JsonValue();
        JsonParser^ p = gcnew JsonParser(text);
        return p->ParseRoot();
    }

    JsonValue^ JsonReader::ParseFile(String^ path) {
        if (!File::Exists(path)) return gcnew JsonValue();
        String^ text = File::ReadAllText(path, Encoding::UTF8);
        return Parse(text);
    }
}
