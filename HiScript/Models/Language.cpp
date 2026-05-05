#include "Language.h"

using namespace System;
using namespace System::Globalization;

namespace HiScript {

    Color Language::AccentColor() {
        if (String::IsNullOrEmpty(ColorHex)) return Color::FromArgb(0, 255, 178);
        String^ hex = ColorHex;
        if (hex->StartsWith("#")) hex = hex->Substring(1);
        if (hex->Length != 6) return Color::FromArgb(0, 255, 178);
        int r = Int32::Parse(hex->Substring(0, 2), NumberStyles::HexNumber, CultureInfo::InvariantCulture);
        int g = Int32::Parse(hex->Substring(2, 2), NumberStyles::HexNumber, CultureInfo::InvariantCulture);
        int b = Int32::Parse(hex->Substring(4, 2), NumberStyles::HexNumber, CultureInfo::InvariantCulture);
        return Color::FromArgb(r, g, b);
    }

    int Language::CompletedChapterCount(System::Collections::Generic::HashSet<String^>^ completed) {
        if (Chapters == nullptr) return 0;
        int n = 0;
        for each (Chapter^ ch in Chapters) {
            if (ch->IsCompleted(completed)) n++;
        }
        return n;
    }
}
