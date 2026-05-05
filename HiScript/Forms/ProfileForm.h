#pragma once
// =============================================================
// Hi Script! — выбор/создание профиля игрока.
// =============================================================

#include "../Controls/AvatarSelector.h"
#include "../Controls/NeonButton.h"
#include "../Data/PlayerProgress.h"

using namespace System;
using namespace System::Drawing;
using namespace System::Windows::Forms;

namespace HiScript {

    public ref class ProfileForm : public Form {
    public:
        ProfileForm();
        property PlayerProgress^ Progress { PlayerProgress^ get() { return _pp; } }

    private:
        TextBox^ _nameInput;
        AvatarSelector^ _avatar;
        ComboBox^ _localeCombo;
        ListBox^ _existing;
        NeonButton^ _btnPlay;
        NeonButton^ _btnNew;
        NeonButton^ _btnDelete;
        Label^ _title;
        Label^ _hint;
        PlayerProgress^ _pp;

        void Build();
        void RefreshExisting();
        void OnPlay(Object^ sender, EventArgs^ e);
        void OnNew(Object^ sender, EventArgs^ e);
        void OnDelete(Object^ sender, EventArgs^ e);
        void OnLocaleChange(Object^ sender, EventArgs^ e);
    };
}
