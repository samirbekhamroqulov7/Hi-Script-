#pragma once
// =============================================================
// Hi Script! — Toast уведомление (всплывающая карточка снизу).
// Автоисчезновение через DurationMs.
// Стили: Info, Success, Warning, Error.
// =============================================================

using namespace System;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace System::Windows::Forms;
using namespace System::Collections::Generic;

namespace HiScript {

    public enum class ToastType { Info, Success, Warning, Error };

    public ref class ToastNotification : public Control {
    public:
        ToastNotification();

        property String^   Title       { String^ get() { return _title; } void set(String^ v) { _title = v; Invalidate(); } }
        property String^   Message     { String^ get() { return _message; } void set(String^ v) { _message = v; Invalidate(); } }
        property ToastType Type        { ToastType get() { return _type; } void set(ToastType v) { _type = v; Invalidate(); } }
        property int       DurationMs  { int get() { return _durationMs; } void set(int v) { _durationMs = v; } }

        // Показать toast в forme. Сам располагается в правом нижнем углу.
        // Несколько toast'ов стекаются вверх.
        static void Show(Form^ host, String^ title, String^ message, ToastType type);
        static void Show(Form^ host, String^ title, String^ message, ToastType type, int durationMs);

    protected:
        void OnPaint(PaintEventArgs^ e) override;
        void OnPaintBackground(PaintEventArgs^ e) override;

    private:
        String^   _title;
        String^   _message;
        ToastType _type;
        int       _durationMs;
        DateTime  _createdAt;
        float     _opacity;
        float     _slideOffset;
        bool      _disposing;
        Form^     _host;

        static List<ToastNotification^>^ _active = gcnew List<ToastNotification^>();

        void OnGlobalTick(Object^ sender, EventArgs^ e);
        Color GetAccentColor();
        void  Dismiss();
    };
}
