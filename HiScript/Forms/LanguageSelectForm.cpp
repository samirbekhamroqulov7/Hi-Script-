#include "LanguageSelectForm.h"
#include "ChapterMapForm.h"
#include "../Theme.h"
#include "../Controls/NeonButton.h"
#include "../Localization/LocalizationManager.h"
#include "../Data/ContentLoader.h"

using namespace System;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace System::Drawing::Text;
using namespace System::Windows::Forms;

namespace HiScript {

    LanguageSelectForm::LanguageSelectForm(PlayerProgress^ pp) {
        _pp = pp;
        Text = Theme::AppName + " — " + LocalizationManager::T("language_select_title");
        Width = 1080; Height = 720;
        StartPosition = FormStartPosition::CenterScreen;
        BackColor = Theme::Background;
        ForeColor = Theme::TextPrimary;
        DoubleBuffered = true;
        SetStyle(ControlStyles::AllPaintingInWmPaint |
                 ControlStyles::UserPaint |
                 ControlStyles::OptimizedDoubleBuffer, true);
        _languages = ContentLoader::LoadAllLanguages();
        Build();
        LocalizationManager::ApplyTo(this);
    }

    void LanguageSelectForm::Build() {
        Label^ title = gcnew Label();
        title->Text = LocalizationManager::T("language_select_title");
        title->Font = gcnew System::Drawing::Font("Segoe UI", 22, FontStyle::Bold);
        title->ForeColor = Theme::AccentPrimary;
        title->AutoSize = true;
        title->Location = Point(40, 24);
        Controls->Add(title);

        Label^ hint = gcnew Label();
        hint->Text = LocalizationManager::T("language_select_hint");
        hint->Font = gcnew System::Drawing::Font("Segoe UI", 11);
        hint->ForeColor = Theme::TextSecondary;
        hint->AutoSize = true;
        hint->Location = Point(40, 70);
        Controls->Add(hint);

        _grid = gcnew FlowLayoutPanel();
        _grid->Location = Point(40, 110);
        _grid->Width = ClientSize.Width - 80;
        _grid->Height = ClientSize.Height - 200;
        _grid->Anchor = (AnchorStyles)(AnchorStyles::Top | AnchorStyles::Left | AnchorStyles::Right | AnchorStyles::Bottom);
        _grid->AutoScroll = true;
        _grid->BackColor = Theme::Background;
        Controls->Add(_grid);

        for each (Language^ lang in _languages) {
            _grid->Controls->Add(MakeCard(lang));
        }

        NeonButton^ back = gcnew NeonButton();
        back->Text = LocalizationManager::T("button_back");
        back->Glyph = L"←";
        back->GlowColor = Theme::AccentDanger;
        back->Width = 200; back->Height = 48;
        back->Location = Point(40, ClientSize.Height - 80);
        back->Anchor = (AnchorStyles)(AnchorStyles::Bottom | AnchorStyles::Left);
        back->Click += gcnew EventHandler(this, &LanguageSelectForm::OnPickLanguage);
        back->Tag = "__back__";
        Controls->Add(back);
    }

    Control^ LanguageSelectForm::MakeCard(Language^ lang) {
        Panel^ card = gcnew Panel();
        card->Width = 220; card->Height = 200;
        card->BackColor = Theme::Panel;
        card->Margin = Padding(8);
        card->Cursor = Cursors::Hand;
        card->Tag = lang->Id;

        Label^ name = gcnew Label();
        name->Text = lang->Name;
        name->Font = gcnew System::Drawing::Font("Segoe UI", 16, FontStyle::Bold);
        name->ForeColor = lang->AccentColor();
        name->AutoSize = true;
        name->Location = Point(16, 16);
        card->Controls->Add(name);

        Label^ icon = gcnew Label();
        icon->Text = String::IsNullOrEmpty(lang->IconFile) ? lang->Name->Substring(0, 1) : lang->IconFile;
        icon->Font = gcnew System::Drawing::Font("Segoe UI Emoji", 36, FontStyle::Bold);
        icon->ForeColor = lang->AccentColor();
        icon->AutoSize = false;
        icon->Width = card->Width;
        icon->Height = 80;
        icon->TextAlign = ContentAlignment::MiddleCenter;
        icon->Location = Point(0, 50);
        card->Controls->Add(icon);

        Label^ chapters = gcnew Label();
        chapters->Text = lang->Chapters->Count + " " + LocalizationManager::T("chapters");
        chapters->Font = gcnew System::Drawing::Font("Segoe UI", 10);
        chapters->ForeColor = Theme::TextSecondary;
        chapters->AutoSize = false;
        chapters->Width = card->Width;
        chapters->TextAlign = ContentAlignment::MiddleCenter;
        chapters->Location = Point(0, 140);
        card->Controls->Add(chapters);

        NeonButton^ btn = gcnew NeonButton();
        btn->Text = LocalizationManager::T("button_select");
        btn->GlowColor = lang->AccentColor();
        btn->Width = 180;
        btn->Height = 36;
        btn->Location = Point(20, 156);
        btn->Tag = lang->Id;
        btn->Click += gcnew EventHandler(this, &LanguageSelectForm::OnPickLanguage);
        card->Controls->Add(btn);

        return card;
    }

    void LanguageSelectForm::OnPickLanguage(Object^ sender, EventArgs^ /*e*/) {
        Control^ ctrl = (Control^)sender;
        String^ id = (String^)ctrl->Tag;
        if (id == "__back__") { Close(); return; }
        for each (Language^ l in _languages) {
            if (l->Id == id) {
                _pp->Player->FavoriteLanguage = id;
                _pp->Save();
                ChapterMapForm^ f = gcnew ChapterMapForm(_pp, l);
                Hide();
                f->ShowDialog();
                Show();
                return;
            }
        }
    }
}
