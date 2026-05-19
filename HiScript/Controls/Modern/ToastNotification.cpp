#include "ToastNotification.h"
#include "../../Theme.h"
#include "../../Services/TimerService.h"
#include "../../Core/Effects/GlassMorphism.h"
#include "../../Core/Effects/GlowEffect.h"
#include "../../Core/Utilities/ColorUtils.h"

namespace HiScript {

    ToastNotification::ToastNotification() {
        _title = "";
        _message = "";
        _type = ToastType::Info;
        _durationMs = 4000;
        _createdAt = DateTime::Now;
        _opacity = 0.0f;
        _slideOffset = 30.0f;
        _disposing = false;
        SetStyle(ControlStyles::AllPaintingInWmPaint
               | ControlStyles::UserPaint
               | ControlStyles::OptimizedDoubleBuffer
               | ControlStyles::ResizeRedraw
               | ControlStyles::SupportsTransparentBackColor, true);
        BackColor = Color::Transparent;
        Width = 340;
        Height = 76;
        Font = gcnew System::Drawing::Font("Segoe UI", 10);
        TimerService::Tick += gcnew EventHandler(this, &ToastNotification::OnGlobalTick);
    }

    Color ToastNotification::GetAccentColor() {
        switch (_type) {
            case ToastType::Info:    return Theme::AccentBlue;
            case ToastType::Success: return Theme::AccentPrimary;
            case ToastType::Warning: return Theme::AccentGold;
            case ToastType::Error:   return Theme::AccentDanger;
        }
        return Theme::AccentBlue;
    }

    void ToastNotification::OnGlobalTick(Object^ /*sender*/, EventArgs^ /*e*/) {
        if (_disposing) return;
        float age = (float)(DateTime::Now - _createdAt).TotalMilliseconds;

        if (age < 300) {
            float t = age / 300.0f;
            _opacity = t;
            _slideOffset = 30.0f * (1.0f - t);
        } else if (age < _durationMs - 300) {
            _opacity = 1.0f;
            _slideOffset = 0.0f;
        } else if (age < _durationMs) {
            float t = 1.0f - (age - (_durationMs - 300)) / 300.0f;
            _opacity = t;
            _slideOffset = 30.0f * (1.0f - t);
        } else {
            Dismiss();
            return;
        }
        if (Visible && Created) Invalidate();
    }

    void ToastNotification::Dismiss() {
        _disposing = true;
        try {
            if (_host != nullptr) {
                _host->Controls->Remove(this);
            }
            if (_active != nullptr) {
                _active->Remove(this);
                // Перерасставить оставшиеся toast'ы.
                int y = _host == nullptr ? 0 : _host->ClientSize.Height - 16;
                for (int i = _active->Count - 1; i >= 0; i--) {
                    ToastNotification^ t = _active[i];
                    if (t->_host != nullptr) {
                        y -= t->Height + 8;
                        t->Location = Point(t->_host->ClientSize.Width - t->Width - 16, y);
                    }
                }
            }
        } catch (...) {}
    }

    void ToastNotification::OnPaintBackground(PaintEventArgs^ /*e*/) {}

    void ToastNotification::OnPaint(PaintEventArgs^ e) {
        Graphics^ g = e->Graphics;
        g->SmoothingMode = SmoothingMode::AntiAlias;

        int alpha = (int)(_opacity * 255.0f);
        if (alpha <= 0) return;

        Rectangle r(0, (int)_slideOffset, Width, Height - 6);
        Color accent = GetAccentColor();

        GlassStyle st = GlassMorphism::Colored(accent);
        st.CornerRadius = 14;
        st.FillAlpha = (int)(60 * _opacity);
        st.BorderAlpha = (int)(160 * _opacity);
        st.ShadowAlpha = (int)(110 * _opacity);
        st.ShadowOffsetY = 6;
        GlassMorphism::Draw(g, r, st);

        // Левая акцентная полоска.
        Rectangle bar(r.X + 8, r.Y + 14, 4, r.Height - 28);
        SolidBrush^ b = gcnew SolidBrush(ColorUtils::WithAlpha(accent, alpha));
        g->FillRectangle(b, bar);
        delete b;

        // Title
        System::Drawing::Font^ tf = gcnew System::Drawing::Font("Segoe UI", 11, FontStyle::Bold);
        SolidBrush^ tb = gcnew SolidBrush(ColorUtils::WithAlpha(Theme::TextPrimary, alpha));
        if (!String::IsNullOrEmpty(_title)) {
            g->DrawString(_title, tf, tb, (float)(r.X + 22), (float)(r.Y + 10));
        }
        // Message
        System::Drawing::Font^ mf = gcnew System::Drawing::Font("Segoe UI", 9);
        SolidBrush^ mb = gcnew SolidBrush(ColorUtils::WithAlpha(Theme::TextSecondary, alpha));
        if (!String::IsNullOrEmpty(_message)) {
            Rectangle mr(r.X + 22, r.Y + (String::IsNullOrEmpty(_title) ? 16 : 32), r.Width - 32, r.Height - 36);
            g->DrawString(_message, mf, mb, mr);
        }
        delete tf; delete tb; delete mf; delete mb;
    }

    void ToastNotification::Show(Form^ host, String^ title, String^ message, ToastType type) {
        Show(host, title, message, type, 4000);
    }

    void ToastNotification::Show(Form^ host, String^ title, String^ message, ToastType type, int durationMs) {
        if (host == nullptr) return;
        if (_active == nullptr) _active = gcnew List<ToastNotification^>();

        ToastNotification^ t = gcnew ToastNotification();
        t->_title = title;
        t->_message = message;
        t->_type = type;
        t->_durationMs = durationMs;
        t->_createdAt = DateTime::Now;
        t->_host = host;

        host->Controls->Add(t);
        host->Controls->SetChildIndex(t, 0);

        // Размещаем в правом нижнем углу, над уже существующими.
        int y = host->ClientSize.Height - t->Height - 16;
        for each (ToastNotification^ existing in _active) {
            y -= existing->Height + 8;
        }
        t->Location = Point(host->ClientSize.Width - t->Width - 16, y);
        _active->Add(t);
    }
}
