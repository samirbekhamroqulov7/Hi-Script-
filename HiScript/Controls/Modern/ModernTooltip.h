#pragma once
// =============================================================
// Hi Script! — современная подсказка (glass tooltip).
// Усиленная альтернатива стандартному ToolTip.
// =============================================================

using namespace System;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace System::Windows::Forms;
using namespace System::Collections::Generic;

namespace HiScript {

    public ref class ModernTooltip {
    public:
        ModernTooltip();

        // Зарегистрировать tooltip для контрола.
        void SetText(Control^ ctrl, String^ text);
        void SetText(Control^ ctrl, String^ title, String^ text);
        void Remove(Control^ ctrl);

        property Color   AccentColor { Color get() { return _accent; } void set(Color v) { _accent = v; } }
        property int     ShowDelayMs { int get() { return _delay; } void set(int v) { _delay = v; } }

    private:
        ref class Entry {
        public:
            String^ Title;
            String^ Text;
        };
        Dictionary<Control^, Entry^>^ _entries;
        Form^   _popup;
        Color   _accent;
        int     _delay;
        Timer^  _hoverTimer;
        Control^ _pendingCtrl;

        void OnEnter(Object^ sender, EventArgs^ e);
        void OnLeave(Object^ sender, EventArgs^ e);
        void OnTimerTick(Object^ sender, EventArgs^ e);
        void HidePopup();
    };
}
