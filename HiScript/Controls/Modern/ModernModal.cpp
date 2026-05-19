#include "ModernModal.h"
#include "ModernButton.h"
#include "../../Theme.h"
#include "../../Services/TimerService.h"
#include "../../Core/Effects/GlassMorphism.h"
#include "../../Core/Utilities/ColorUtils.h"
#include "../../Core/Animation/AnimationPresets.h"

namespace HiScript {

    // Хелпер: при клике устанавливает DialogResult и закрывает модал.
    private ref class ModalClickHandler {
    public:
        ModalClickHandler(ModernModal^ m, System::Windows::Forms::DialogResult r) { _m = m; _r = r; }
        void Run(Object^ /*sender*/, EventArgs^ /*e*/) {
            try { _m->DialogResult = _r; _m->Close(); } catch (...) {}
        }
    private:
        ModernModal^ _m;
        System::Windows::Forms::DialogResult _r;
    };

    private ref class ModalKeyHandler {
    public:
        ModalKeyHandler(ModernModal^ m,
                        System::Windows::Forms::DialogResult enterResult,
                        System::Windows::Forms::DialogResult escResult) {
            _m = m; _enter = enterResult; _esc = escResult;
        }
        void OnKey(Object^ /*sender*/, KeyEventArgs^ e) {
            if (e->KeyCode == Keys::Enter)  { _m->DialogResult = _enter; _m->Close(); }
            else if (e->KeyCode == Keys::Escape) { _m->DialogResult = _esc; _m->Close(); }
        }
    private:
        ModernModal^ _m;
        System::Windows::Forms::DialogResult _enter;
        System::Windows::Forms::DialogResult _esc;
    };

    ModernModal::ModernModal() {
        _type = ModalType::Info;
        _accent = Theme::AccentPrimary;
        _titleText = "";
        _msg = "";
        _confirmText = "OK";
        _cancelText = "Отмена";
        _opacity = 0.0f;

        FormBorderStyle = ::FormBorderStyle::None;
        ShowInTaskbar = false;
        StartPosition = FormStartPosition::CenterParent;
        BackColor = Color::FromArgb(8, 12, 22);
        DoubleBuffered = true;
        Width = 480; Height = 280;
        Opacity = 0.0;

        TimerService::Tick += gcnew EventHandler(this, &ModernModal::OnGlobalTick);
    }

    void ModernModal::OnLoad(EventArgs^ e) {
        Form::OnLoad(e);
        BuildUI();
        AnimationPresets::FadeIn(this, 250);
    }

    void ModernModal::BuildUI() {
        Controls->Clear();

        ModernButton^ ok = gcnew ModernButton();
        ok->Style = ModernButtonStyle::Primary;
        ok->GlowColor = _accent;
        ok->Text = _confirmText;
        ok->Width = 140;
        ok->Height = 44;
        ModalClickHandler^ okHandler = gcnew ModalClickHandler(this, System::Windows::Forms::DialogResult::OK);
        ok->Click += gcnew EventHandler(okHandler, &ModalClickHandler::Run);

        if (_type == ModalType::Confirm) {
            ModernButton^ cancel = gcnew ModernButton();
            cancel->Style = ModernButtonStyle::Ghost;
            cancel->GlowColor = Theme::TextSecondary;
            cancel->Text = _cancelText;
            cancel->Width = 140;
            cancel->Height = 44;
            cancel->Location = Point(20, Height - cancel->Height - 20);
            ModalClickHandler^ cancelH = gcnew ModalClickHandler(this, System::Windows::Forms::DialogResult::Cancel);
            cancel->Click += gcnew EventHandler(cancelH, &ModalClickHandler::Run);
            ok->Location = Point(Width - ok->Width - 20, Height - ok->Height - 20);
            Controls->Add(cancel);
            Controls->Add(ok);
        } else {
            ok->Location = Point((Width - ok->Width) / 2, Height - ok->Height - 20);
            Controls->Add(ok);
        }

        // Глобальные клавиши
        ModalKeyHandler^ keys = gcnew ModalKeyHandler(this,
            System::Windows::Forms::DialogResult::OK,
            _type == ModalType::Confirm
                ? System::Windows::Forms::DialogResult::Cancel
                : System::Windows::Forms::DialogResult::OK);
        KeyPreview = true;
        KeyDown += gcnew KeyEventHandler(keys, &ModalKeyHandler::OnKey);
    }

    void ModernModal::OnGlobalTick(Object^ /*sender*/, EventArgs^ /*e*/) {
        // Прозрачность анимирует AnimationPresets::FadeIn — здесь nothing.
    }

    void ModernModal::OnPaintBackground(PaintEventArgs^ /*e*/) {}

    void ModernModal::OnPaint(PaintEventArgs^ e) {
        Graphics^ g = e->Graphics;
        g->SmoothingMode = SmoothingMode::AntiAlias;

        SolidBrush^ bg = gcnew SolidBrush(Color::FromArgb(220, 8, 12, 22));
        g->FillRectangle(bg, 0, 0, Width, Height);
        delete bg;

        Rectangle card(20, 20, Width - 40, Height - 40);
        GlassStyle st = GlassMorphism::Colored(_accent);
        st.CornerRadius = 24;
        st.FillAlpha = 80;
        st.BorderAlpha = 200;
        st.ShadowAlpha = 120;
        st.ShadowOffsetY = 12;
        GlassMorphism::Draw(g, card, st);

        if (!String::IsNullOrEmpty(_titleText)) {
            System::Drawing::Font^ tf = gcnew System::Drawing::Font("Segoe UI", 18, FontStyle::Bold);
            SolidBrush^ tb = gcnew SolidBrush(_accent);
            StringFormat^ sf = gcnew StringFormat();
            sf->Alignment = StringAlignment::Center;
            Rectangle tr(card.X, card.Y + 30, card.Width, 40);
            g->DrawString(_titleText, tf, tb, tr, sf);
            delete tf; delete tb;
        }
        if (!String::IsNullOrEmpty(_msg)) {
            System::Drawing::Font^ mf = gcnew System::Drawing::Font("Segoe UI", 11);
            SolidBrush^ mb = gcnew SolidBrush(Theme::TextPrimary);
            StringFormat^ sf = gcnew StringFormat();
            sf->Alignment = StringAlignment::Center;
            Rectangle mr(card.X + 30, card.Y + 80, card.Width - 60, card.Height - 160);
            g->DrawString(_msg, mf, mb, mr, sf);
            delete mf; delete mb;
        }
    }

    System::Windows::Forms::DialogResult ModernModal::Info(Form^ owner, String^ title, String^ message) {
        ModernModal^ m = gcnew ModernModal();
        m->Type = ModalType::Info;
        m->TitleText = title;
        m->MessageText = message;
        m->ConfirmText = "OK";
        return m->ShowDialog(owner);
    }

    System::Windows::Forms::DialogResult ModernModal::Confirm(Form^ owner, String^ title, String^ message,
                                                              String^ confirmText, String^ cancelText) {
        ModernModal^ m = gcnew ModernModal();
        m->Type = ModalType::Confirm;
        m->TitleText = title;
        m->MessageText = message;
        m->ConfirmText = confirmText;
        m->CancelText = cancelText;
        return m->ShowDialog(owner);
    }

    void ModernModal::Reward(Form^ owner, String^ title, int xp, int coins) {
        ModernModal^ m = gcnew ModernModal();
        m->Type = ModalType::Reward;
        m->TitleText = title;
        m->MessageText = String::Format("+{0} XP   +{1} монет", xp, coins);
        m->ConfirmText = "Продолжить";
        m->AccentColor = Theme::AccentGold;
        m->ShowDialog(owner);
    }
}
