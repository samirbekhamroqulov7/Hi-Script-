#pragma once
// =============================================================
// Hi Script! — редактор кода с подсветкой синтаксиса.
// Базируется на RichTextBox; ключевые слова/строки/числа/комментарии
// подсвечиваются по таймеру с задержкой ~250 мс после последнего ввода.
// =============================================================

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Windows::Forms;

namespace HiScript {

    public ref class CodeEditor : public RichTextBox {
    public:
        CodeEditor();

        property String^ LanguageId { String^ get() { return _lang; } void set(String^ v); }

    protected:
        void OnTextChanged(EventArgs^ e) override;

    private:
        String^ _lang;
        bool _highlighting;
        Timer^ _debounce;
        Dictionary<String^, array<String^>^>^ _keywords;
        void OnDebounce(Object^ sender, EventArgs^ e);
        void Highlight();
        void HighlightPattern(String^ pattern, Color color, bool wholeWord);
        void LoadKeywords();
    };
}
