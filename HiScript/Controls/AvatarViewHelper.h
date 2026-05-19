#pragma once
// =============================================================
// Hi Script! — helper for drawing player avatars in forms/lists.
// Supports built-in pixel/emoji avatars and custom image paths.
// =============================================================

#include "../Models/Player.h"
#include "../Models/LeaderboardEntry.h"
#include "../Theme.h"

using namespace System;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace System::IO;
using namespace System::Windows::Forms;

namespace HiScript {

    public ref class AvatarViewHelper abstract sealed {
    public:
        static array<String^>^ EmojiAvatars() {
            return gcnew array<String^> {
                L"👨‍💻", L"👩‍💻", L"🧑‍🎓", L"👨‍🎓", L"👩‍🎓",
                L"🦸", L"🦹", L"🧙", L"👤"
            };
        }

        static Bitmap^ CreateAvatar(int avatarId, String^ avatarPath, int size) {
            if (size < 16) size = 16;
            Bitmap^ bmp = gcnew Bitmap(size, size);
            Graphics^ g = Graphics::FromImage(bmp);
            g->SmoothingMode = SmoothingMode::AntiAlias;
            g->Clear(Color::Transparent);

            Rectangle r(1, 1, size - 2, size - 2);
            GraphicsPath^ clip = gcnew GraphicsPath();
            clip->AddEllipse(r);

            if (!String::IsNullOrEmpty(avatarPath) && File::Exists(avatarPath)) {
                try {
                    array<unsigned char>^ bytes = File::ReadAllBytes(avatarPath);
                    MemoryStream^ ms = gcnew MemoryStream(bytes);
                    Image^ img = Image::FromStream(ms);
                    g->SetClip(clip);
                    g->InterpolationMode = InterpolationMode::HighQualityBicubic;
                    g->DrawImage(img, r);
                    g->ResetClip();
                    delete img;
                } catch (...) {
                    DrawBuiltIn(g, r, avatarId, size);
                }
            } else {
                DrawBuiltIn(g, r, avatarId, size);
            }

            float borderWidth = (float)Math::Max(1.5, size / 22.0);
            Pen^ border = gcnew Pen(Theme::AccentPrimary, borderWidth);
            g->DrawEllipse(border, r);
            delete border;
            delete clip;
            delete g;
            return bmp;
        }

        static Bitmap^ CreateAvatar(Player^ p, int size) {
            if (p == nullptr) return CreateAvatar(0, "", size);
            return CreateAvatar(p->AvatarId, p->AvatarPath, size);
        }

        static Bitmap^ CreateAvatar(LeaderboardEntry^ e, int size) {
            if (e == nullptr) return CreateAvatar(0, "", size);
            return CreateAvatar(e->AvatarId, e->AvatarPath, size);
        }

        static void SetPictureBox(PictureBox^ box, Player^ p, int size) {
            if (box == nullptr) return;
            Image^ old = box->Image;
            box->SizeMode = PictureBoxSizeMode::Zoom;
            box->Image = CreateAvatar(p, size);
            if (old != nullptr) {
                try { delete old; } catch (...) {}
            }
        }

    private:
        static Color GetAvatarColor(int idx) {
            switch (idx % 8) {
                case 0: return Color::FromArgb(255,  92, 122);
                case 1: return Color::FromArgb(255, 168,  76);
                case 2: return Color::FromArgb(255, 215,   0);
                case 3: return Color::FromArgb(  0, 230, 118);
                case 4: return Color::FromArgb(  0, 188, 212);
                case 5: return Color::FromArgb( 86, 156, 214);
                case 6: return Color::FromArgb(186, 104, 200);
                default: return Color::FromArgb(232, 244, 253);
            }
        }

        static void DrawBuiltIn(Graphics^ g, Rectangle r, int avatarId, int size) {
            LinearGradientBrush^ bg = gcnew LinearGradientBrush(
                r, Color::FromArgb(20, 28, 46), Color::FromArgb(10, 14, 26), 90.0f);
            g->FillEllipse(bg, r);
            delete bg;

            array<String^>^ avatars = EmojiAvatars();
            String^ emoji = (avatarId >= 0 && avatarId < avatars->Length)
                ? avatars[avatarId] : L"👤";

            float fontSize = (float)Math::Max(10.0, size * 0.48);
            Font^ f = gcnew Font(L"Segoe UI Emoji", fontSize, FontStyle::Bold);
            SolidBrush^ b = gcnew SolidBrush(GetAvatarColor(avatarId));
            StringFormat^ sf = gcnew StringFormat();
            sf->Alignment = StringAlignment::Center;
            sf->LineAlignment = StringAlignment::Center;
            g->DrawString(emoji, f, b, r, sf);
            delete sf;
            delete b;
            delete f;
        }
    };
}
