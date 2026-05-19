#pragma once
// =============================================================
// Hi Script! — современный dropdown (combo) с glass-морфизмом.
// Опционально — иконка/флаг рядом с каждым элементом.
// =============================================================

using namespace System;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace System::Windows::Forms;
using namespace System::Collections::Generic;

namespace HiScript {

    public ref class DropdownItem {
    public:
        property String^ Text;
        property String^ SubText;
        property Object^ Tag;
        property Image^  Icon;
    };

    public ref class ModernDropdown : public Control {
    public:
        ModernDropdown();

        property List<DropdownItem^>^ Items { List<DropdownItem^>^ get() { return _items; } }
        property int      SelectedIndex     { int get() { return _selectedIndex; } void set(int v); }
        property DropdownItem^ SelectedItem { DropdownItem^ get(); }
        property String^  Placeholder       { String^ get() { return _placeholder; } void set(String^ v) { _placeholder = v; Invalidate(); } }
        property Color    AccentColor       { Color get() { return _accent; } void set(Color v) { _accent = v; Invalidate(); } }

        event EventHandler^ SelectionChanged;

    protected:
        void OnPaint(PaintEventArgs^ e) override;
        void OnPaintBackground(PaintEventArgs^ e) override;
        void OnMouseDown(MouseEventArgs^ e) override;

    private:
        List<DropdownItem^>^ _items;
        int      _selectedIndex;
        String^  _placeholder;
        Color    _accent;
        Form^    _popup;
        bool     _open;
        void OpenPopup();
        void ClosePopup();
        void OnItemPicked(Object^ sender, FormClosedEventArgs^ e);
    };
}
