#include "ModernDropdown.h"
#include "../../Theme.h"
#include "../../Core/Effects/GlassMorphism.h"
#include "../../Core/Utilities/ColorUtils.h"

namespace HiScript {

    // Внутренний popup-форма со списком.
    private ref class DropdownPopup : public Form {
    public:
        DropdownPopup(ModernDropdown^ owner, List<DropdownItem^>^ items, Color accent) {
            _owner = owner;
            _items = items;
            _accent = accent;
            _hover = -1;
            FormBorderStyle = ::FormBorderStyle::None;
            ShowInTaskbar = false;
            TopMost = true;
            BackColor = Color::Magenta;
            TransparencyKey = Color::Magenta;
            DoubleBuffered = true;
            int rowH = 38;
            Width = Math::Max(220, owner->Width);
            Height = Math::Min(items->Count * rowH + 16, 360);
            StartPosition = FormStartPosition::Manual;
        }

        property int SelectedRow { int get() { return _selected; } }

    protected:
        void OnPaint(PaintEventArgs^ e) override {
            Graphics^ g = e->Graphics;
            g->SmoothingMode = SmoothingMode::AntiAlias;
            Rectangle r(0, 0, Width, Height);
            r.Inflate(-2, -2);
            GlassStyle st = GlassMorphism::Colored(_accent);
            st.CornerRadius = 14;
            st.FillAlpha = 230;
            st.BorderAlpha = 200;
            st.ShadowAlpha = 0;
            GlassMorphism::Draw(g, r, st);

            int rowH = 38;
            int y = 8;
            for (int i = 0; i < _items->Count && y + rowH <= Height; i++) {
                DropdownItem^ it = _items[i];
                Rectangle row(8, y, Width - 16, rowH - 2);
                if (i == _hover) {
                    SolidBrush^ hb = gcnew SolidBrush(ColorUtils::WithAlpha(_accent, 50));
                    g->FillRectangle(hb, row);
                    delete hb;
                }
                System::Drawing::Font^ tf = gcnew System::Drawing::Font("Segoe UI", 11);
                SolidBrush^ tb = gcnew SolidBrush(Theme::TextPrimary);
                int tx = 16;
                if (it->Icon != nullptr) {
                    g->DrawImage(it->Icon, row.X + 8, row.Y + (rowH - 24) / 2, 24, 24);
                    tx += 32;
                }
                StringFormat^ sf = gcnew StringFormat();
                sf->LineAlignment = StringAlignment::Center;
                Rectangle tr(row.X + tx, row.Y, row.Width - tx - 8, row.Height);
                g->DrawString(it->Text, tf, tb, tr, sf);
                if (i == _owner->SelectedIndex) {
                    SolidBrush^ ab = gcnew SolidBrush(_accent);
                    StringFormat^ sf2 = gcnew StringFormat();
                    sf2->LineAlignment = StringAlignment::Center;
                    sf2->Alignment = StringAlignment::Far;
                    Rectangle cr(row.X, row.Y, row.Width - 8, row.Height);
                    g->DrawString("✓", tf, ab, cr, sf2);
                    delete ab;
                }
                delete tf; delete tb;
                y += rowH;
            }
        }

        void OnMouseMove(MouseEventArgs^ e) override {
            int rowH = 38;
            int row = (e->Y - 8) / rowH;
            if (row < 0 || row >= _items->Count) row = -1;
            if (row != _hover) { _hover = row; Invalidate(); }
        }

        void OnMouseClick(MouseEventArgs^ e) override {
            if (_hover >= 0 && _hover < _items->Count) {
                _selected = _hover;
                Close();
            }
        }

    private:
        ModernDropdown^ _owner;
        List<DropdownItem^>^ _items;
        Color _accent;
        int   _hover;
        int   _selected;
    };

    ModernDropdown::ModernDropdown() {
        _items = gcnew List<DropdownItem^>();
        _selectedIndex = -1;
        _placeholder = "Выбрать...";
        _accent = Theme::AccentPrimary;
        _open = false;

        SetStyle(ControlStyles::AllPaintingInWmPaint
               | ControlStyles::UserPaint
               | ControlStyles::OptimizedDoubleBuffer
               | ControlStyles::ResizeRedraw
               | ControlStyles::SupportsTransparentBackColor, true);
        BackColor = Color::Transparent;
        ForeColor = Theme::TextPrimary;
        Width = 260; Height = 44;
        Cursor = Cursors::Hand;
        Font = gcnew System::Drawing::Font("Segoe UI", 11);
    }

    void ModernDropdown::SelectedIndex::set(int v) {
        if (v < -1 || v >= _items->Count) v = -1;
        _selectedIndex = v;
        Invalidate();
        SelectionChanged(this, EventArgs::Empty);
    }

    DropdownItem^ ModernDropdown::SelectedItem::get() {
        if (_selectedIndex < 0 || _selectedIndex >= _items->Count) return nullptr;
        return _items[_selectedIndex];
    }

    void ModernDropdown::OnPaintBackground(PaintEventArgs^ /*e*/) {}

    void ModernDropdown::OnPaint(PaintEventArgs^ e) {
        Graphics^ g = e->Graphics;
        g->SmoothingMode = SmoothingMode::AntiAlias;
        Rectangle r(0, 0, Width, Height);
        r.Inflate(-1, -1);

        GlassStyle st = GlassMorphism::Colored(_accent);
        st.CornerRadius = 12;
        st.FillAlpha = 30;
        st.BorderAlpha = 100;
        st.ShadowAlpha = 0;
        GlassMorphism::Draw(g, r, st);

        // Текст
        String^ text = _placeholder;
        Image^ icon = nullptr;
        if (_selectedIndex >= 0 && _selectedIndex < _items->Count) {
            DropdownItem^ it = _items[_selectedIndex];
            text = it->Text;
            icon = it->Icon;
        }
        StringFormat^ sf = gcnew StringFormat();
        sf->LineAlignment = StringAlignment::Center;
        SolidBrush^ tb = gcnew SolidBrush(Theme::TextPrimary);
        int leftPad = 14;
        if (icon != nullptr) {
            g->DrawImage(icon, leftPad, (Height - 24) / 2, 24, 24);
            leftPad += 32;
        }
        Rectangle tr(leftPad, 0, Width - leftPad - 28, Height);
        g->DrawString(text, Font, tb, tr, sf);
        delete tb;

        // Стрелка ↓
        SolidBrush^ ab = gcnew SolidBrush(_accent);
        System::Drawing::Font^ af = gcnew System::Drawing::Font("Segoe UI", 11, FontStyle::Bold);
        StringFormat^ asf = gcnew StringFormat();
        asf->Alignment = StringAlignment::Center;
        asf->LineAlignment = StringAlignment::Center;
        g->DrawString("▼", af, ab, Rectangle(Width - 28, 0, 22, Height), asf);
        delete ab; delete af;
    }

    void ModernDropdown::OnMouseDown(MouseEventArgs^ /*e*/) {
        if (!_open) OpenPopup(); else ClosePopup();
    }

    void ModernDropdown::OpenPopup() {
        if (_items->Count == 0) return;
        DropdownPopup^ p = gcnew DropdownPopup(this, _items, _accent);
        Point screenPos = PointToScreen(Point(0, Height + 4));
        p->Location = screenPos;
        p->FormClosed += gcnew FormClosedEventHandler(this, &ModernDropdown::OnItemPicked);
        _popup = p;
        _open = true;
        p->Show();
    }

    void ModernDropdown::ClosePopup() {
        if (_popup != nullptr) try { _popup->Close(); } catch (...) {}
        _open = false;
    }

    void ModernDropdown::OnItemPicked(Object^ sender, FormClosedEventArgs^ /*e*/) {
        DropdownPopup^ p = dynamic_cast<DropdownPopup^>(sender);
        if (p == nullptr) return;
        int s = p->SelectedRow;
        if (s >= 0) SelectedIndex = s;
        _open = false;
        _popup = nullptr;
    }
}
