#pragma once
// =============================================================
// Hi Script! — вспомогательный класс для загрузки иконки приложения
// Разработчики: Hamroqulov Samirbek, Avezjanov Bobur, Sultonov Husan
// =============================================================

using namespace System;
using namespace System::Drawing;
using namespace System::Windows::Forms;
using namespace System::IO;

namespace HiScript {

    public ref class AppIcon abstract sealed {
    private:
        static Icon^ _cachedIcon = nullptr;

    public:
        // Получить иконку приложения
        static Icon^ GetIcon() {
            if (_cachedIcon != nullptr) {
                return _cachedIcon;
            }

            try {
                // Попытка загрузить иконку из файла app.ico
                String^ iconPath = Path::Combine(AppDomain::CurrentDomain->BaseDirectory, "app.ico");
                if (File::Exists(iconPath)) {
                    _cachedIcon = gcnew Icon(iconPath);
                    return _cachedIcon;
                }
            }
            catch (Exception^) {
                // Игнорируем ошибки загрузки
            }

            return nullptr;
        }

        // Применить иконку к форме
        static void ApplyToForm(Form^ form) {
            if (form == nullptr) return;

            Icon^ icon = GetIcon();
            if (icon != nullptr) {
                form->Icon = icon;
            }
        }
    };
}
