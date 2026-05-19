#pragma once
// =============================================================
// Hi Script! — модальное окно с эффектами (glass + backdrop blur).
// Используется для подтверждений, инфо-окон, наград.
// =============================================================

using namespace System;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace System::Windows::Forms;

namespace HiScript {

    public enum class ModalType { Info, Confirm, Reward, Custom };

    public ref class ModernModal : public Form {
    public:
        ModernModal();

        property ModalType Type        { ModalType get() { return _type; } void set(ModalType v) { _type = v; Invalidate(); } }
        property Color   AccentColor   { Color get() { return _accent; } void set(Color v) { _accent = v; Invalidate(); } }
        property String^ TitleText     { String^ get() { return _titleText; } void set(String^ v) { _titleText = v; Invalidate(); } }
        property String^ MessageText   { String^ get() { return _msg; } void set(String^ v) { _msg = v; Invalidate(); } }
        property String^ ConfirmText   { String^ get() { return _confirmText; } void set(String^ v) { _confirmText = v; } }
        property String^ CancelText    { String^ get() { return _cancelText; } void set(String^ v) { _cancelText = v; } }

        // Создать и показать info-модал. Возвращает DialogResult.
        static System::Windows::Forms::DialogResult Info(Form^ owner, String^ title, String^ message);

        // Confirm: показывает 2 кнопки — Confirm и Cancel.
        static System::Windows::Forms::DialogResult Confirm(Form^ owner, String^ title, String^ message,
                                          String^ confirmText, String^ cancelText);

        // Reward модал с confetti-эффектом и AnimatedCounter.
        static void Reward(Form^ owner, String^ title, int xp, int coins);

    protected:
        void OnPaint(PaintEventArgs^ e) override;
        void OnPaintBackground(PaintEventArgs^ e) override;
        void OnLoad(EventArgs^ e) override;

    private:
        ModalType _type;
        Color     _accent;
        String^   _titleText;
        String^   _msg;
        String^   _confirmText;
        String^   _cancelText;
        float     _opacity;
        void OnGlobalTick(Object^ sender, EventArgs^ e);
        void BuildUI();
    };
}
