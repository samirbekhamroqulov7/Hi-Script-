#include "ChapterMapForm.h"
#include "LessonForm.h"
#include "../Theme.h"
#include "../Localization/LocalizationManager.h"
#include "../Controls/NeonButton.h"
#include "../Controls/NeonProgressBar.h"

using namespace System;
using namespace System::Drawing;
using namespace System::Windows::Forms;

namespace HiScript {

    ChapterMapForm::ChapterMapForm(PlayerProgress^ pp, Language^ lang) {
        _pp = pp; _lang = lang;
        Text = Theme::AppName + " — " + lang->Name;
        Width = 1080; Height = 720;
        StartPosition = FormStartPosition::CenterScreen;
        BackColor = Theme::Background;
        ForeColor = Theme::TextPrimary;
        Build();
        LocalizationManager::ApplyTo(this);
    }

    void ChapterMapForm::Build() {
        Label^ title = gcnew Label();
        title->Text = _lang->Name + ": " + LocalizationManager::T("chapters_title");
        title->Font = gcnew System::Drawing::Font("Segoe UI", 22, FontStyle::Bold);
        title->ForeColor = _lang->AccentColor();
        title->AutoSize = true;
        title->Location = Point(40, 24);
        Controls->Add(title);

        _grid = gcnew FlowLayoutPanel();
        _grid->Location = Point(40, 80);
        _grid->Width = ClientSize.Width - 80;
        _grid->Height = ClientSize.Height - 180;
        _grid->Anchor = (AnchorStyles)(AnchorStyles::Top | AnchorStyles::Left | AnchorStyles::Right | AnchorStyles::Bottom);
        _grid->AutoScroll = true;
        _grid->BackColor = Theme::Background;
        Controls->Add(_grid);

        int idx = 0;
        for each (Chapter^ ch in _lang->Chapters) {
            _grid->Controls->Add(MakeChapterCard(ch, idx++));
        }

        NeonButton^ back = gcnew NeonButton();
        back->Text = LocalizationManager::T("button_back");
        back->Glyph = L"←";
        back->GlowColor = Theme::AccentDanger;
        back->Width = 200; back->Height = 48;
        back->Location = Point(40, ClientSize.Height - 80);
        back->Anchor = (AnchorStyles)(AnchorStyles::Bottom | AnchorStyles::Left);
        back->Tag = "__back__";
        back->Click += gcnew EventHandler(this, &ChapterMapForm::OnPickChapter);
        Controls->Add(back);
    }

    Control^ ChapterMapForm::MakeChapterCard(Chapter^ ch, int idx) {
        Panel^ card = gcnew Panel();
        card->Width = 300; card->Height = 220;
        card->BackColor = Theme::Panel;
        card->Margin = Padding(10);

        Label^ num = gcnew Label();
        num->Text = LocalizationManager::T("chapter_n", (idx + 1));
        num->Font = gcnew System::Drawing::Font("Cascadia Code", 11, FontStyle::Bold);
        num->ForeColor = Theme::AccentGold;
        num->AutoSize = true;
        num->Location = Point(16, 12);
        card->Controls->Add(num);

        Label^ title = gcnew Label();
        title->Text = ch->Title;
        title->Font = gcnew System::Drawing::Font("Segoe UI", 14, FontStyle::Bold);
        title->ForeColor = Theme::TextPrimary;
        title->AutoSize = false;
        title->Width = card->Width - 32;
        title->Height = 60;
        title->Location = Point(16, 36);
        card->Controls->Add(title);

        Label^ stats = gcnew Label();
        int compLessons = ch->CompletedLessonCount(_pp->CompletedLessons);
        stats->Text = String::Format("{0}/{1} {2}", compLessons, ch->Lessons->Count,
            LocalizationManager::T("lessons"));
        stats->Font = gcnew System::Drawing::Font("Segoe UI", 10);
        stats->ForeColor = Theme::TextSecondary;
        stats->AutoSize = true;
        stats->Location = Point(16, 100);
        card->Controls->Add(stats);

        NeonProgressBar^ bar = gcnew NeonProgressBar();
        bar->Value = (int)(ch->Progress(_pp->CompletedLessons) * 100);
        bar->Width = card->Width - 32;
        bar->Height = 20;
        bar->Location = Point(16, 130);
        bar->GlowColor = ch->IsCompleted(_pp->CompletedLessons) ? Theme::AccentGold : Theme::AccentPrimary;
        card->Controls->Add(bar);

        NeonButton^ btn = gcnew NeonButton();
        btn->Text = LocalizationManager::T("button_open");
        btn->GlowColor = Theme::AccentPrimary;
        btn->Width = card->Width - 32; btn->Height = 36;
        btn->Location = Point(16, 168);
        btn->Tag = ch->Id;
        btn->Click += gcnew EventHandler(this, &ChapterMapForm::OnPickChapter);
        card->Controls->Add(btn);

        return card;
    }

    void ChapterMapForm::OnPickChapter(Object^ sender, EventArgs^ /*e*/) {
        Control^ ctrl = (Control^)sender;
        String^ id = (String^)ctrl->Tag;
        if (id == "__back__") { Close(); return; }
        for each (Chapter^ ch in _lang->Chapters) {
            if (ch->Id == id) {
                if (ch->Lessons->Count == 0) return;
                LessonForm^ lf = gcnew LessonForm(_pp, _lang, ch, ch->Lessons[0]);
                Hide();
                lf->ShowDialog();
                Show();
                Refresh();
                return;
            }
        }
    }
}
