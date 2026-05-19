#pragma once
// =============================================================
// Hi Script! — выбор аватара. Поддерживает:
//   • 8 встроенных пиксельных персонажей (SelectedIndex 0..7);
//   • дополнительный 9-й слот «своя картинка» (SelectedIndex == 8),
//     загружается через SetCustomImage() / OpenImagePicker().
// При наличии CustomImagePath слот 8 показывает миниатюру картинки.
// =============================================================

using namespace System;
using namespace System::Drawing;
using namespace System::Windows::Forms;

namespace HiScript {

    public ref class AvatarSelector : public Control {
    public:
        AvatarSelector();

        // Выбранный индекс. Значения 0..7 — встроенные аватары, 8 — кастомная картинка.
        property int SelectedIndex {
            int get() { return _selected; }
            void set(int v);
        }

        // Путь к пользовательской картинке (если задан, индекс 8 показывает её).
        // Пустая строка — кастомная картинка не задана.
        property String^ CustomImagePath {
            String^ get() { return _customImagePath; }
            void set(String^ v);
        }

        // Открыть диалог выбора файла, скопировать выбранную картинку
        // в %AppData%/HiScript/avatars/<filename>, выставить CustomImagePath
        // и SelectedIndex = 8. Возвращает true если файл выбран.
        bool OpenImagePicker();

        // Очистить кастомную картинку и сбросить выбор на 0.
        void ClearCustomImage();

        event EventHandler^ SelectionChanged;

    protected:
        void OnPaint(PaintEventArgs^ e) override;
        void OnMouseDown(MouseEventArgs^ e) override;

    private:
        int      _selected;
        String^  _customImagePath;
        Image^   _customImage;        // кэш загруженной картинки (миниатюра)

        Color GetAvatarColor(int idx);
        void DrawPixelAvatar(Graphics^ g, Rectangle r, int idx, bool selected);
        void DrawCustomSlot(Graphics^ g, Rectangle r, bool selected);
        Rectangle GetSlotRect(int i);
        int SlotsCount() { return 9; }  // 8 + кастомный

        // Скопировать файл в %AppData%/HiScript/avatars и вернуть полный путь.
        String^ ImportImage(String^ sourcePath);
        // Гарантировать что загружено _customImage из _customImagePath.
        void EnsureCustomImageLoaded();
    };
}
