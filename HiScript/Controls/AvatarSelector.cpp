#include "AvatarSelector.h"
#include "../Theme.h"
#include "../Data/DatabaseManager.h"

using namespace System;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace System::IO;
using namespace System::Windows::Forms;

namespace HiScript {

    AvatarSelector::AvatarSelector() {
        _selected = 0;
        _customImagePath = "";
        _customImage = nullptr;
        SetStyle(
            ControlStyles::AllPaintingInWmPaint |
            ControlStyles::UserPaint |
            ControlStyles::OptimizedDoubleBuffer |
            ControlStyles::ResizeRedraw, true);
        BackColor = Theme::Panel;
        Width = 580;     // шире, чтобы влез 9-й слот
        Height = 88;
        Cursor = Cursors::Hand;
    }

    void AvatarSelector::SelectedIndex::set(int v) {
        if (v < 0) v = 0;
        if (v >= SlotsCount()) v = SlotsCount() - 1;
        _selected = v;
        Invalidate();
    }

    void AvatarSelector::CustomImagePath::set(String^ v) {
        _customImagePath = (v == nullptr) ? "" : v;
        // Сбрасываем кэш — он перезагрузится в EnsureCustomImageLoaded.
        if (_customImage != nullptr) {
            try { delete _customImage; } catch (...) {}
        }
        _customImage = nullptr;
        Invalidate();
    }

    void AvatarSelector::ClearCustomImage() {
        CustomImagePath = "";
        _selected = 0;
        SelectionChanged(this, EventArgs::Empty);
        Invalidate();
    }

    Color AvatarSelector::GetAvatarColor(int idx) {
        switch (idx % 8) {
            case 0: return Color::FromArgb(255,  92, 122); // pink
            case 1: return Color::FromArgb(255, 168,  76); // orange
            case 2: return Color::FromArgb(255, 215,   0); // gold
            case 3: return Color::FromArgb(  0, 230, 118); // mint
            case 4: return Color::FromArgb(  0, 188, 212); // cyan
            case 5: return Color::FromArgb( 86, 156, 214); // blue
            case 6: return Color::FromArgb(186, 104, 200); // purple
            case 7: return Color::FromArgb(232, 244, 253); // white
        }
        return Color::White;
    }

    void AvatarSelector::DrawPixelAvatar(Graphics^ g, Rectangle r, int idx, bool selected) {
        Color base = GetAvatarColor(idx);
        SolidBrush^ bg = gcnew SolidBrush(Theme::BackgroundAlt);
        g->FillRectangle(bg, r);
        delete bg;

        int cell = Math::Min(r.Width, r.Height) / 8;
        if (cell < 4) cell = 4;
        int startX = r.X + (r.Width - cell * 6) / 2;
        int startY = r.Y + (r.Height - cell * 6) / 2;

        for (int y = 0; y < 6; y++) {
            for (int x = 0; x < 6; x++) {
                bool eye   = (y == 2 && (x == 1 || x == 4));
                bool mouth = (y == 4 && (x == 2 || x == 3));
                Color c = base;
                if (eye)        c = Color::Black;
                else if (mouth) c = Color::FromArgb(60, 30, 30);
                SolidBrush^ b = gcnew SolidBrush(c);
                g->FillRectangle(b, startX + x * cell, startY + y * cell, cell, cell);
                delete b;
            }
        }

        Pen^ p = gcnew Pen(selected ? Theme::AccentPrimary : Color::FromArgb(60, 80, 100),
                           selected ? 2.5f : 1.0f);
        g->DrawRectangle(p, r);
        delete p;
    }

    void AvatarSelector::EnsureCustomImageLoaded() {
        if (_customImage != nullptr) return;
        if (String::IsNullOrEmpty(_customImagePath)) return;
        try {
            if (File::Exists(_customImagePath)) {
                // Загружаем через FileStream, чтобы не блокировать файл (Image::FromFile
                // держит файл открытым до Dispose).
                array<unsigned char>^ bytes = File::ReadAllBytes(_customImagePath);
                System::IO::MemoryStream^ ms = gcnew System::IO::MemoryStream(bytes);
                _customImage = Image::FromStream(ms);
            }
        } catch (Exception^ ex) {
            System::Diagnostics::Debug::WriteLine(
                "AvatarSelector: не удалось загрузить картинку: " + ex->Message);
            _customImage = nullptr;
        }
    }

    void AvatarSelector::DrawCustomSlot(Graphics^ g, Rectangle r, bool selected) {
        SolidBrush^ bg = gcnew SolidBrush(Theme::BackgroundAlt);
        g->FillRectangle(bg, r);
        delete bg;

        EnsureCustomImageLoaded();

        if (_customImage != nullptr) {
            // Вписываем картинку с сохранением пропорций (cover).
            Rectangle dst = r;
            int side = Math::Min(r.Width, r.Height) - 6;
            dst = Rectangle(r.X + (r.Width - side) / 2, r.Y + (r.Height - side) / 2, side, side);
            try {
                g->InterpolationMode = InterpolationMode::HighQualityBicubic;
                g->DrawImage(_customImage, dst);
            } catch (...) {}
        } else {
            // Нет картинки — рисуем «+» на тёмном фоне как приглашение загрузить.
            Pen^ plus = gcnew Pen(Theme::AccentPrimary, 2.0f);
            int cx = r.X + r.Width / 2;
            int cy = r.Y + r.Height / 2;
            int rad = Math::Min(r.Width, r.Height) / 4;
            g->DrawLine(plus, cx - rad, cy, cx + rad, cy);
            g->DrawLine(plus, cx, cy - rad, cx, cy + rad);
            delete plus;

            System::Drawing::Font^ f = gcnew System::Drawing::Font("Segoe UI", 7.0f);
            SolidBrush^ tb = gcnew SolidBrush(Theme::TextSecondary);
            String^ label = "загрузить";
            SizeF sz = g->MeasureString(label, f);
            g->DrawString(label, f, tb, r.X + (r.Width - sz.Width) / 2, r.Bottom - sz.Height - 2);
            delete f;
            delete tb;
        }

        Pen^ p = gcnew Pen(selected ? Theme::AccentPrimary : Color::FromArgb(60, 80, 100),
                           selected ? 2.5f : 1.0f);
        g->DrawRectangle(p, r);
        delete p;
    }

    Rectangle AvatarSelector::GetSlotRect(int i) {
        int n = SlotsCount();
        int margin = 6;
        int cellW = (Width - margin * (n + 1)) / n;
        if (cellW < 12) cellW = 12;
        int cellH = Height - margin * 2;
        return Rectangle(margin + i * (cellW + margin), margin, cellW, cellH);
    }

    void AvatarSelector::OnPaint(PaintEventArgs^ e) {
        Graphics^ g = e->Graphics;
        g->SmoothingMode = SmoothingMode::None;
        SolidBrush^ panel = gcnew SolidBrush(Theme::Panel);
        g->FillRectangle(panel, ClientRectangle);
        delete panel;

        for (int i = 0; i < SlotsCount(); i++) {
            Rectangle r = GetSlotRect(i);
            if (i < 8) DrawPixelAvatar(g, r, i, i == _selected);
            else       DrawCustomSlot(g, r, i == _selected);
        }
    }

    void AvatarSelector::OnMouseDown(MouseEventArgs^ e) {
        Control::OnMouseDown(e);
        for (int i = 0; i < SlotsCount(); i++) {
            Rectangle r = GetSlotRect(i);
            if (e->X >= r.X && e->X <= r.Right) {
                if (i == 8) {
                    // Слот «своя картинка»: если её ещё нет — открываем выбор файла.
                    // Если есть — просто переключаемся на неё (по правому клику —
                    // очистка через ClearCustomImage()).
                    if (e->Button == ::System::Windows::Forms::MouseButtons::Right &&
                        !String::IsNullOrEmpty(_customImagePath)) {
                        ClearCustomImage();
                        return;
                    }
                    if (String::IsNullOrEmpty(_customImagePath)) {
                        if (!OpenImagePicker()) {
                            // Не выбрали — ничего не меняем.
                            return;
                        }
                    } else {
                        _selected = 8;
                    }
                } else {
                    _selected = i;
                }
                SelectionChanged(this, EventArgs::Empty);
                Invalidate();
                return;
            }
        }
    }

    String^ AvatarSelector::ImportImage(String^ sourcePath) {
        try {
            String^ root = DatabaseManager::Instance->DataRoot;
            String^ avatars = Path::Combine(root, "avatars");
            if (!Directory::Exists(avatars)) Directory::CreateDirectory(avatars);

            String^ ext = Path::GetExtension(sourcePath);
            if (String::IsNullOrEmpty(ext)) ext = ".png";

            // Уникальное имя на базе timestamp + 4 хеш-цифр исходного пути.
            String^ stamp = DateTime::Now.ToString("yyyyMMdd-HHmmss");
            int suffix = (Math::Abs(sourcePath->GetHashCode()) % 10000);
            String^ filename = String::Format("avatar-{0}-{1:D4}{2}", stamp, suffix, ext);
            String^ target = Path::Combine(avatars, filename);

            File::Copy(sourcePath, target, true);
            return target;
        } catch (Exception^ ex) {
            System::Diagnostics::Debug::WriteLine(
                "AvatarSelector: не удалось импортировать картинку: " + ex->Message);
            return "";
        }
    }

    bool AvatarSelector::OpenImagePicker() {
        OpenFileDialog^ dlg = gcnew OpenFileDialog();
        dlg->Title = "Выбор картинки аватара";
        dlg->Filter = "Изображения (*.png;*.jpg;*.jpeg;*.gif;*.bmp)|*.png;*.jpg;*.jpeg;*.gif;*.bmp|Все файлы (*.*)|*.*";
        if (dlg->ShowDialog() != ::System::Windows::Forms::DialogResult::OK) return false;

        String^ imported = ImportImage(dlg->FileName);
        if (String::IsNullOrEmpty(imported)) return false;

        CustomImagePath = imported;
        _selected = 8;
        SelectionChanged(this, EventArgs::Empty);
        Invalidate();
        return true;
    }
}
