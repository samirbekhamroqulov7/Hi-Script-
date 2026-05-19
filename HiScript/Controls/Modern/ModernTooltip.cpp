#include "ModernTooltip.h"
#include "../../Theme.h"
#include "../../Core/Effects/GlassMorphism.h"
#include "../../Core/Utilities/ColorUtils.h"

namespace HiScript {

    ref class ModernTooltipPopup : public Form {
    public:
        ModernTooltipPopup(String^ title, String^ text, Color accent) {
            _title = title;
            _text = text;
            _accent = accent;
            FormBorderStyle = ::FormBorderStyle::None;
            ShowInTaskbar = false;
            TopMost = true;
            BackColor = Color::Magenta;
            TransparencyKey = Color::Magenta;
            DoubleBuffered = true;
            Width = 260;
            Height = 80;
            StartPosition = FormStartPosition::Manual;
            Padding = ::Padding(12);
        }
    protected:
        void OnPaint(PaintEventArgs^ e) override {
            Graphics^ g = e->Graphics;
            g->SmoothingMode = SmoothingMode::AntiAlias;
            Rectangle r(0, 0, Width, Height);
            r.Inflate(-2, -2);
            GlassStyle st = GlassMorphism::Colored(_accent);
            st.CornerRadius = 12;
            st.FillAlpha = 220;
            st.BorderAlpha = 255;
            st.ShadowAlpha = 0;
            GlassMorphism::Draw(g, r, st);

            int y = 8;
            if (!String::IsNullOrEmpty(_title)) {
                System::Drawing::Font^ tf = gcnew System::Drawing::Font("Segoe UI", 10, FontStyle::Bold);
                SolidBrush^ tb = gcnew SolidBrush(_accent);
                g->DrawString(_title, tf, tb, 12.0f, (float)y);
                delete tf; delete tb;
                y += 22;
            }
            if (!String::IsNullOrEmpty(_text)) {
                System::Drawing::Font^ mf = gcnew System::Drawing::Font("Segoe UI", 9);
                SolidBrush^ mb = gcnew SolidBrush(Theme::TextPrimary);
                Rectangle mr(12, y, Width - 24, Height - y - 8);
                g->DrawString(_text, mf, mb, mr);
                delete mf; delete mb;
            }
        }
    private:
        String^ _title;
        String^ _text;
        Color   _accent;
    };

    ModernTooltip::ModernTooltip() {
        _entries = gcnew Dictionary<Control^, Entry^>();
        _accent = Theme::AccentPrimary;
        _delay = 400;
        _hoverTimer = gcnew Timer();
        _hoverTimer->Interval = _delay;
        _hoverTimer->Tick += gcnew EventHandler(this, &ModernTooltip::OnTimerTick);
        _popup = nullptr;
        _pendingCtrl = nullptr;
    }

    void ModernTooltip::SetText(Control^ ctrl, String^ text) {
        SetText(ctrl, nullptr, text);
    }

    void ModernTooltip::SetText(Control^ ctrl, String^ title, String^ text) {
        if (ctrl == nullptr) return;
        Entry^ e = gcnew Entry();
        e->Title = title;
        e->Text = text;
        _entries[ctrl] = e;
        ctrl->MouseEnter += gcnew EventHandler(this, &ModernTooltip::OnEnter);
        ctrl->MouseLeave += gcnew EventHandler(this, &ModernTooltip::OnLeave);
    }

    void ModernTooltip::Remove(Control^ ctrl) {
        if (ctrl == nullptr) return;
        if (_entries->ContainsKey(ctrl)) _entries->Remove(ctrl);
    }

    void ModernTooltip::OnEnter(Object^ sender, EventArgs^ /*e*/) {
        Control^ c = dynamic_cast<Control^>(sender);
        if (c == nullptr) return;
        _pendingCtrl = c;
        _hoverTimer->Stop();
        _hoverTimer->Interval = _delay;
        _hoverTimer->Start();
    }

    void ModernTooltip::OnLeave(Object^ /*sender*/, EventArgs^ /*e*/) {
        _hoverTimer->Stop();
        _pendingCtrl = nullptr;
        HidePopup();
    }

    void ModernTooltip::OnTimerTick(Object^ /*sender*/, EventArgs^ /*e*/) {
        _hoverTimer->Stop();
        if (_pendingCtrl == nullptr) return;
        Entry^ e;
        if (!_entries->TryGetValue(_pendingCtrl, e)) return;
        HidePopup();
        ModernTooltipPopup^ popup = gcnew ModernTooltipPopup(e->Title, e->Text, _accent);
        Point screenPos = _pendingCtrl->PointToScreen(Point(0, _pendingCtrl->Height + 4));
        popup->Location = screenPos;
        popup->Show();
        _popup = popup;
    }

    void ModernTooltip::HidePopup() {
        if (_popup != nullptr) {
            try { _popup->Close(); } catch (...) {}
            _popup = nullptr;
        }
    }
}
