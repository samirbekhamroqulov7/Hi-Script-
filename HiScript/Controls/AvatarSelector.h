#pragma once
// =============================================================
// Hi Script! — выбор аватара (8 пиксельных персонажей).
// =============================================================

using namespace System;
using namespace System::Drawing;
using namespace System::Windows::Forms;

namespace HiScript {

    public ref class AvatarSelector : public Control {
    public:
        AvatarSelector();

        property int SelectedIndex { int get() { return _selected; } void set(int v) { _selected = v; Invalidate(); } }
        event EventHandler^ SelectionChanged;

    protected:
        void OnPaint(PaintEventArgs^ e) override;
        void OnMouseDown(MouseEventArgs^ e) override;

    private:
        int _selected;
        Color GetAvatarColor(int idx);
        void DrawPixelAvatar(Graphics^ g, Rectangle r, int idx, bool selected);
    };
}
