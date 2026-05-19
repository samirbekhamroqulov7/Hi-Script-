#pragma once
// =============================================================
// Hi Script! — современное поле ввода.
// Floating label, animated underline, validation, error shake,
// иконка, кнопка очистки.
// =============================================================

using namespace System;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace System::Windows::Forms;
using namespace System::Text::RegularExpressions;

namespace HiScript {

    public ref class ModernTextBox : public Control {
    public:
        ModernTextBox();

        property String^ Placeholder       { String^ get() { return _placeholder; } void set(String^ v) { _placeholder = v; Invalidate(); } }
        property String^ FloatingLabel     { String^ get() { return _floatingLabel; } void set(String^ v) { _floatingLabel = v; Invalidate(); } }
        property String^ Icon              { String^ get() { return _icon; } void set(String^ v) { _icon = v; LayoutInner(); Invalidate(); } }
        property Color   AccentColor       { Color get() { return _accent; } void set(Color v) { _accent = v; Invalidate(); } }
        property String^ ErrorMessage      { String^ get() { return _errorMsg; } void set(String^ v) { _errorMsg = v; Invalidate(); } }
        property bool    IsPassword        { bool get() { return _password; } void set(bool v) { _password = v; if (_inner != nullptr) _inner->UseSystemPasswordChar = v; } }
        property int     MaxLength         { int get() { return _maxLength; } void set(int v) { _maxLength = v; if (_inner != nullptr) _inner->MaxLength = v; } }
        property String^ ValidationPattern { String^ get() { return _pattern; } void set(String^ v) { _pattern = v; Validate(); } }
        property String^ Value             { String^ get() { return _inner == nullptr ? "" : _inner->Text; } void set(String^ v) { if (_inner != nullptr) _inner->Text = v; } }
        property bool    IsValid           { bool get() { return _isValid; } }

        event EventHandler^ ValueChanged;
        event EventHandler^ Submitted;

        // Программно вызвать shake (для ошибки извне).
        void ShakeError();

    protected:
        void OnPaint(PaintEventArgs^ e) override;
        void OnPaintBackground(PaintEventArgs^ e) override;
        void OnResize(EventArgs^ e) override;

    private:
        TextBox^ _inner;
        Label^   _clearButton;
        String^  _placeholder;
        String^  _floatingLabel;
        String^  _icon;
        Color    _accent;
        String^  _errorMsg;
        bool     _password;
        int      _maxLength;
        String^  _pattern;
        bool     _isValid;
        bool     _focused;
        float    _focusProgress;
        float    _labelProgress;

        void OnInnerEnter(Object^ sender, EventArgs^ e);
        void OnInnerLeave(Object^ sender, EventArgs^ e);
        void OnInnerChanged(Object^ sender, EventArgs^ e);
        void OnInnerKey(Object^ sender, KeyEventArgs^ e);
        void OnClearClicked(Object^ sender, EventArgs^ e);
        void OnGlobalTick(Object^ sender, EventArgs^ e);
        void Validate();
        void LayoutInner();
    };
}
