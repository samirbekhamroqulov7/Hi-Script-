#pragma once
// =============================================================
// Hi Script! — настройки: язык интерфейса, звук, разработчик.
// =============================================================

#include "../Data/PlayerProgress.h"

using namespace System;
using namespace System::Drawing;
using namespace System::Windows::Forms;

namespace HiScript {

    public ref class SettingsForm : public Form {
    public:
        SettingsForm(PlayerProgress^ pp);

    private:
        PlayerProgress^ _pp;
        ComboBox^ _localeCombo;
        CheckBox^ _soundCheck;
        void Build();
        void OnLocale(Object^ s, EventArgs^ e);
        void OnSound(Object^ s, EventArgs^ e);
        void OnBack(Object^ s, EventArgs^ e);
    };
}
