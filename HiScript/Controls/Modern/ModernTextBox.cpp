#include "ModernTextBox.h"
#include "../../Theme.h"
#include "../../Services/TimerService.h"
#include "../../Core/Animation/AnimationPresets.h"
#include "../../Core/Utilities/ColorUtils.h"

namespace HiScript {

    ModernTextBox::ModernTextBox() {
        _placeholder = "";
        _floatingLabel = "";
        _icon = "";
        _accent = Theme::AccentPrimary;
        _errorMsg = nullptr;
        _password = false;
        _maxLength = 100;
        _pattern = nullptr;
        _isValid = true;
        _focused = false;
        _focusProgress = 0.0f;
        _labelProgress = 0.0f;

        SetStyle(ControlStyles::AllPaintingInWmPaint
               | ControlStyles::UserPaint
               | ControlStyles::OptimizedDoubleBuffer
               | ControlStyles::ResizeRedraw
               | ControlStyles::SupportsTransparentBackColor, true);
        BackColor = Color::Transparent;
        ForeColor = Theme::TextPrimary;
        Width = 280; Height = 56;
        Font = gcnew System::Drawing::Font("Segoe UI", 12);

        _inner = gcnew TextBox();
        _inner->BorderStyle = BorderStyle::None;
        _inner->BackColor = Color::FromArgb(20, 28, 46);
        _inner->ForeColor = Theme::TextPrimary;
        _inner->Font = Font;
        _inner->MaxLength = _maxLength;
        _inner->Enter += gcnew EventHandler(this, &ModernTextBox::OnInnerEnter);
        _inner->Leave += gcnew EventHandler(this, &ModernTextBox::OnInnerLeave);
        _inner->TextChanged += gcnew EventHandler(this, &ModernTextBox::OnInnerChanged);
        _inner->KeyDown += gcnew KeyEventHandler(this, &ModernTextBox::OnInnerKey);
        Controls->Add(_inner);

        _clearButton = gcnew Label();
        _clearButton->Text = L"×";
        _clearButton->Font = gcnew System::Drawing::Font("Segoe UI", 14, FontStyle::Bold);
        _clearButton->ForeColor = Theme::TextSecondary;
        _clearButton->Cursor = Cursors::Hand;
        _clearButton->BackColor = Color::Transparent;
        _clearButton->TextAlign = ContentAlignment::MiddleCenter;
        _clearButton->Visible = false;
        _clearButton->Click += gcnew EventHandler(this, &ModernTextBox::OnClearClicked);
        Controls->Add(_clearButton);

        TimerService::Tick += gcnew EventHandler(this, &ModernTextBox::OnGlobalTick);
        LayoutInner();
    }

    void ModernTextBox::LayoutInner() {
        int leftPad = String::IsNullOrEmpty(_icon) ? 12 : 36;
        int rightPad = 36;
        int innerH = 24;
        int innerY = (Height - innerH) / 2 + 6; // ниже floating label
        _inner->SetBounds(leftPad, innerY, Width - leftPad - rightPad, innerH);
        _clearButton->SetBounds(Width - 28, innerY - 2, 22, 24);
    }

    void ModernTextBox::OnInnerEnter(Object^ /*sender*/, EventArgs^ /*e*/) {
        _focused = true;
        Invalidate();
    }

    void ModernTextBox::OnInnerLeave(Object^ /*sender*/, EventArgs^ /*e*/) {
        _focused = false;
        Invalidate();
    }

    void ModernTextBox::OnInnerChanged(Object^ sender, EventArgs^ e) {
        Validate();
        if (_inner != nullptr) {
            _clearButton->Visible = !String::IsNullOrEmpty(_inner->Text);
        }
        ValueChanged(this, e);
        Invalidate();
    }

    void ModernTextBox::OnInnerKey(Object^ sender, KeyEventArgs^ e) {
        if (e->KeyCode == Keys::Enter) {
            Submitted(this, EventArgs::Empty);
            e->SuppressKeyPress = true;
        }
    }

    void ModernTextBox::OnClearClicked(Object^ /*sender*/, EventArgs^ /*e*/) {
        if (_inner != nullptr) _inner->Text = "";
    }

    void ModernTextBox::Validate() {
        if (String::IsNullOrEmpty(_pattern)) {
            _isValid = true;
            return;
        }
        try {
            _isValid = Regex::IsMatch(_inner->Text, _pattern);
        } catch (...) {
            _isValid = true;
        }
    }

    void ModernTextBox::ShakeError() {
        AnimationPresets::Shake(this, 8, 350);
    }

    void ModernTextBox::OnGlobalTick(Object^ /*sender*/, EventArgs^ /*e*/) {
        // Underline glow
        float ftarget = _focused ? 1.0f : 0.0f;
        float fdiff = ftarget - _focusProgress;
        if (Math::Abs(fdiff) > 0.005f) {
            _focusProgress += fdiff * 0.20f;
            if (Visible && Created) Invalidate();
        }
        // Floating label
        float ltarget = (_focused || (_inner != nullptr && !String::IsNullOrEmpty(_inner->Text))) ? 1.0f : 0.0f;
        float ldiff = ltarget - _labelProgress;
        if (Math::Abs(ldiff) > 0.005f) {
            _labelProgress += ldiff * 0.20f;
            if (Visible && Created) Invalidate();
        }
    }

    void ModernTextBox::OnPaintBackground(PaintEventArgs^ /*e*/) {}

    void ModernTextBox::OnPaint(PaintEventArgs^ e) {
        Graphics^ g = e->Graphics;
        g->SmoothingMode = SmoothingMode::AntiAlias;
        g->TextRenderingHint = System::Drawing::Text::TextRenderingHint::ClearTypeGridFit;

        // Фон поля.
        Rectangle bg(0, 0, Width, Height - 4);
        SolidBrush^ bgBrush = gcnew SolidBrush(Color::FromArgb(20, 28, 46));
        GraphicsPath^ path = gcnew GraphicsPath();
        int radius = 10;
        path->AddArc(bg.X, bg.Y, radius * 2, radius * 2, 180, 90);
        path->AddArc(bg.Right - radius * 2, bg.Y, radius * 2, radius * 2, 270, 90);
        path->AddArc(bg.Right - radius * 2, bg.Bottom - radius * 2, radius * 2, radius * 2, 0, 90);
        path->AddArc(bg.X, bg.Bottom - radius * 2, radius * 2, radius * 2, 90, 90);
        path->CloseFigure();
        g->FillPath(bgBrush, path);
        delete bgBrush; delete path;

        // Иконка.
        if (!String::IsNullOrEmpty(_icon)) {
            System::Drawing::Font^ icf = gcnew System::Drawing::Font("Segoe UI", 12);
            SolidBrush^ icb = gcnew SolidBrush(_focused ? _accent : Theme::TextSecondary);
            g->DrawString(_icon, icf, icb, 10.0f, (float)((Height - 24) / 2 + 4));
            delete icf; delete icb;
        }

        // Floating label
        if (!String::IsNullOrEmpty(_floatingLabel)) {
            float fontSize = 11.0f - 2.5f * _labelProgress;  // 11pt → 8.5pt
            int leftPad = String::IsNullOrEmpty(_icon) ? 12 : 36;
            int top = (int)(20.0f - 13.0f * _labelProgress);
            System::Drawing::Font^ lf = gcnew System::Drawing::Font("Segoe UI", fontSize);
            Color lc = ColorUtils::Lerp(Theme::TextSecondary, _accent, _labelProgress);
            SolidBrush^ lb = gcnew SolidBrush(lc);
            g->DrawString(_floatingLabel, lf, lb, (float)leftPad, (float)top);
            delete lf; delete lb;
        } else if (!String::IsNullOrEmpty(_placeholder) &&
                   String::IsNullOrEmpty(_inner == nullptr ? "" : _inner->Text)) {
            int leftPad = String::IsNullOrEmpty(_icon) ? 12 : 36;
            System::Drawing::Font^ pf = gcnew System::Drawing::Font("Segoe UI", 11);
            SolidBrush^ pb = gcnew SolidBrush(Theme::TextSecondary);
            g->DrawString(_placeholder, pf, pb, (float)leftPad, (float)((Height - 24) / 2 + 4));
            delete pf; delete pb;
        }

        // Underline.
        Color underline = _isValid
            ? ColorUtils::Lerp(Color::FromArgb(60, 80, 100), _accent, _focusProgress)
            : Theme::AccentDanger;
        float thickness = 1.0f + 1.0f * _focusProgress;
        Pen^ pen = gcnew Pen(underline, thickness);
        // Расширение от центра.
        int centerX = Width / 2;
        int half = (int)((Width - 24) / 2 * (0.4f + 0.6f * _focusProgress));
        g->DrawLine(pen, centerX - half, Height - 6, centerX + half, Height - 6);
        delete pen;

        // Error message
        if (!_isValid && !String::IsNullOrEmpty(_errorMsg)) {
            System::Drawing::Font^ ef = gcnew System::Drawing::Font("Segoe UI", 8);
            SolidBrush^ eb = gcnew SolidBrush(Theme::AccentDanger);
            g->DrawString(_errorMsg, ef, eb, 12.0f, (float)(Height - 18));
            delete ef; delete eb;
        }
    }

    void ModernTextBox::OnResize(EventArgs^ e) {
        Control::OnResize(e);
        LayoutInner();
        Invalidate();
    }
}
