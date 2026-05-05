#include "CodeEditor.h"
#include "../Theme.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text::RegularExpressions;
using namespace System::Windows::Forms;

namespace HiScript {

    CodeEditor::CodeEditor() {
        _lang = "cpp";
        _highlighting = false;
        BackColor = Theme::BackgroundAlt;
        ForeColor = Theme::TextPrimary;
        Font = gcnew System::Drawing::Font("Cascadia Code", 11);
        BorderStyle = ::BorderStyle::FixedSingle;
        AcceptsTab = true;
        Multiline = true;
        ScrollBars = ::RichTextBoxScrollBars::Both;
        WordWrap = false;
        DetectUrls = false;
        _debounce = gcnew Timer();
        _debounce->Interval = 250;
        _debounce->Tick += gcnew EventHandler(this, &CodeEditor::OnDebounce);
        LoadKeywords();
    }

    void CodeEditor::LanguageId::set(String^ v) {
        _lang = String::IsNullOrEmpty(v) ? "cpp" : v->ToLowerInvariant();
        Highlight();
    }

    void CodeEditor::OnTextChanged(EventArgs^ e) {
        RichTextBox::OnTextChanged(e);
        if (_highlighting) return;
        _debounce->Stop();
        _debounce->Start();
    }

    void CodeEditor::OnDebounce(Object^ /*s*/, EventArgs^ /*e*/) {
        _debounce->Stop();
        Highlight();
    }

    void CodeEditor::HighlightPattern(String^ pattern, Color color, bool wholeWord) {
        Regex^ rx = gcnew Regex(wholeWord ? ("\\b" + Regex::Escape(pattern) + "\\b") : pattern);
        for each (Match^ m in rx->Matches(Text)) {
            Select(m->Index, m->Length);
            SelectionColor = color;
        }
    }

    void CodeEditor::Highlight() {
        if (Text == nullptr) return;
        _highlighting = true;
        int caret = SelectionStart;
        int sel = SelectionLength;

        SuspendLayout();
        Select(0, Text->Length);
        SelectionColor = Theme::TextPrimary;

        // комментарии //
        HighlightPattern("//.*", Color::FromArgb(106, 153, 85), false);
        // комментарии /* ... */
        HighlightPattern("/\\*[\\s\\S]*?\\*/", Color::FromArgb(106, 153, 85), false);
        // # комментарии (Python/PHP/Bash)
        if (_lang == "python" || _lang == "php" || _lang == "go" || _lang == "ruby")
            HighlightPattern("#[^\\n]*", Color::FromArgb(106, 153, 85), false);
        // строки
        HighlightPattern("\"[^\"\\n]*\"", Color::FromArgb(206, 145, 120), false);
        HighlightPattern("'[^'\\n]*'",   Color::FromArgb(206, 145, 120), false);
        // числа
        HighlightPattern("\\b\\d+(?:\\.\\d+)?\\b", Color::FromArgb(181, 206, 168), false);
        // ключевые слова
        if (_keywords->ContainsKey(_lang)) {
            for each (String^ kw in _keywords[_lang]) {
                HighlightPattern(kw, Color::FromArgb(86, 156, 214), true);
            }
        }

        Select(caret, sel);
        SelectionColor = Theme::TextPrimary;
        ResumeLayout();
        _highlighting = false;
    }

    void CodeEditor::LoadKeywords() {
        _keywords = gcnew Dictionary<String^, array<String^>^>();

        _keywords["cpp"] = gcnew array<String^> {
            "int", "float", "double", "char", "bool", "void", "string", "wstring",
            "auto", "const", "static", "constexpr", "if", "else", "for", "while", "do",
            "switch", "case", "break", "continue", "return", "class", "struct",
            "public", "private", "protected", "new", "delete", "this", "virtual",
            "override", "final", "namespace", "using", "template", "typename",
            "include", "define", "true", "false", "nullptr", "std", "cout", "cin", "endl"
        };
        _keywords["python"] = gcnew array<String^> {
            "def", "class", "if", "elif", "else", "for", "while", "in",
            "return", "import", "from", "as", "True", "False", "None",
            "and", "or", "not", "is", "pass", "break", "continue", "lambda",
            "with", "try", "except", "finally", "raise", "yield", "async", "await", "self"
        };
        _keywords["java"] = gcnew array<String^> {
            "public", "private", "protected", "static", "final", "abstract", "class",
            "interface", "extends", "implements", "void", "int", "long", "double",
            "float", "boolean", "char", "String", "if", "else", "for", "while", "do",
            "switch", "case", "break", "continue", "return", "new", "this", "super",
            "true", "false", "null", "package", "import", "throw", "throws", "try",
            "catch", "finally"
        };
        _keywords["javascript"] = gcnew array<String^> {
            "var", "let", "const", "function", "return", "if", "else", "for", "while",
            "do", "switch", "case", "break", "continue", "class", "extends", "new",
            "this", "typeof", "instanceof", "null", "undefined", "true", "false",
            "async", "await", "import", "export", "from", "of", "in", "try", "catch",
            "finally", "throw"
        };
        _keywords["typescript"] = gcnew array<String^> {
            "var", "let", "const", "function", "return", "if", "else", "for", "while",
            "interface", "type", "class", "extends", "implements", "new", "this",
            "public", "private", "protected", "readonly", "abstract", "async", "await",
            "import", "export", "from", "of", "in", "any", "unknown", "never", "void",
            "string", "number", "boolean", "true", "false", "null", "undefined",
            "try", "catch", "finally", "throw"
        };
        _keywords["swift"] = gcnew array<String^> {
            "func", "var", "let", "if", "else", "for", "while", "in", "return",
            "class", "struct", "enum", "protocol", "extension", "import", "guard",
            "switch", "case", "default", "break", "continue", "true", "false", "nil",
            "self", "Self", "init", "deinit", "throws", "throw", "do", "catch", "try",
            "static", "public", "private", "internal", "fileprivate", "open"
        };
        _keywords["kotlin"] = gcnew array<String^> {
            "fun", "val", "var", "if", "else", "when", "for", "while", "do", "in",
            "return", "class", "object", "interface", "data", "abstract", "open",
            "override", "private", "public", "protected", "internal", "true", "false",
            "null", "this", "super", "import", "package", "throw", "try", "catch",
            "finally", "as", "is", "Unit"
        };
        _keywords["flutter"] = gcnew array<String^> {
            "void", "int", "double", "bool", "String", "var", "final", "const",
            "if", "else", "for", "while", "do", "switch", "case", "break", "continue",
            "return", "class", "extends", "implements", "with", "new", "this", "super",
            "true", "false", "null", "import", "as", "library", "part", "async", "await",
            "Widget", "StatelessWidget", "StatefulWidget", "BuildContext"
        };
        _keywords["go"] = gcnew array<String^> {
            "func", "var", "const", "type", "struct", "interface", "package", "import",
            "if", "else", "for", "range", "return", "switch", "case", "default", "break",
            "continue", "go", "defer", "chan", "select", "map", "true", "false", "nil"
        };
        _keywords["php"] = gcnew array<String^> {
            "function", "class", "public", "private", "protected", "static", "abstract",
            "interface", "extends", "implements", "if", "else", "elseif", "for", "while",
            "do", "foreach", "as", "switch", "case", "break", "continue", "return", "new",
            "this", "true", "false", "null", "echo", "print", "namespace", "use", "try",
            "catch", "finally", "throw"
        };
    }
}
