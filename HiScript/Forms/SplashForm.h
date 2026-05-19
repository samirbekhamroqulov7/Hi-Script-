#pragma once
// =============================================================
// Hi Script! — заставка с матричным дождём + прогресс загрузки.
// Совместима с WinForms-дизайнером Visual Studio 2022.
// Разработчики: Hamroqulov Samirbek, Avezjanov Bobur, Sultonov Husan
// =============================================================

#include "../Controls/MatrixBackground.h"
#include "../Controls/NeonProgressBar.h"
#include "../Theme.h"
#include "../AppIcon.h"
#include "../Localization/LocalizationManager.h"
#include "../Data/DatabaseManager.h"
#include "ProfileSelectorForm.h"
#include "ProfileForm.h"

namespace HiScript {

    using namespace System;
    using namespace System::ComponentModel;
    using namespace System::Collections;
    using namespace System::Windows::Forms;
    using namespace System::Data;
    using namespace System::Drawing;
    using namespace System::Drawing::Drawing2D;
    using namespace System::Drawing::Text;

    /// <summary>
    /// Сводка для SplashForm
    /// </summary>
    public ref class SplashForm : public System::Windows::Forms::Form
    {
    public:
        SplashForm(void)
        {
            InitializeComponent();
            _progress = 0;
            BackColor = Theme::Background;
            DoubleBuffered = true;
            SetStyle(ControlStyles::AllPaintingInWmPaint |
                     ControlStyles::UserPaint |
                     ControlStyles::OptimizedDoubleBuffer, true);
            AppIcon::ApplyToForm(this);
            LocalizationManager::ApplyTo(this);
        }

    protected:
        /// <summary>
        /// Освободить все используемые ресурсы.
        /// </summary>
        ~SplashForm()
        {
            if (components)
            {
                delete components;
            }
        }

        virtual void OnPaint(PaintEventArgs^ e) override
        {
            Form::OnPaint(e);
            Graphics^ g = e->Graphics;
            g->TextRenderingHint = TextRenderingHint::AntiAliasGridFit;

            // Логотип с неоновым свечением
            System::Drawing::Font^ logoFont = gcnew System::Drawing::Font(L"Segoe UI", 56, FontStyle::Bold);
            SolidBrush^ logoBrush = gcnew SolidBrush(Theme::AccentPrimary);
            StringFormat^ sf = gcnew StringFormat();
            sf->Alignment = StringAlignment::Center;
            sf->LineAlignment = StringAlignment::Center;
            System::Drawing::Rectangle title(0, 80, Width, 90);
            for (int i = 6; i >= 1; i--) {
                int alpha = 30 - i * 3;
                if (alpha < 0) alpha = 0;
                SolidBrush^ glow = gcnew SolidBrush(Color::FromArgb(alpha, 0, 255, 178));
                for (int dx = -i; dx <= i; dx += i) {
                    for (int dy = -i; dy <= i; dy += i) {
                        System::Drawing::Rectangle r(title.X + dx, title.Y + dy, title.Width, title.Height);
                        g->DrawString(Theme::AppName, logoFont, glow, r, sf);
                    }
                }
                delete glow;
            }
            g->DrawString(Theme::AppName, logoFont, logoBrush, title, sf);
            delete logoFont;
            delete logoBrush;

            System::Drawing::Font^ subFont = gcnew System::Drawing::Font(L"Segoe UI", 12);
            SolidBrush^ subBrush = gcnew SolidBrush(Theme::TextPrimary);
            System::Drawing::Rectangle sub(0, 180, Width, 24);
            g->DrawString(LocalizationManager::T("splash_subtitle"), subFont, subBrush, sub, sf);

            System::Drawing::Font^ devFont = gcnew System::Drawing::Font(L"Cascadia Code", 9);
            SolidBrush^ devBrush = gcnew SolidBrush(Theme::TextSecondary);
            System::Drawing::Rectangle dev(0, 210, Width, 18);
            g->DrawString("by " + Theme::Developer + " — v" + Theme::AppVersion, devFont, devBrush, dev, sf);

            System::Drawing::Rectangle hint(0, Height - 40, Width, 24);
            g->DrawString(LocalizationManager::T("splash_loading"), subFont, devBrush, hint, sf);

            delete subFont;
            delete subBrush;
            delete devFont;
            delete devBrush;
        }

    private:
        /// <summary>
        /// Обязательная переменная конструктора (требование дизайнера).
        /// </summary>
        System::ComponentModel::IContainer^ components;

        // Объявления членов формы (видны дизайнеру).
        HiScript::MatrixBackground^ _bg;
        HiScript::NeonProgressBar^  _bar;
        System::Windows::Forms::Timer^ _loadTimer;
        int _progress;

#pragma region Windows Form Designer generated code
        /// <summary>
        /// Требуемый метод для поддержки конструктора — не изменяйте
        /// содержимое данного метода с помощью редактора кода.
        /// </summary>
        void InitializeComponent(void)
        {
            this->components = (gcnew System::ComponentModel::Container());
            this->_bg = (gcnew HiScript::MatrixBackground());
            this->_bar = (gcnew HiScript::NeonProgressBar());
            this->_loadTimer = (gcnew System::Windows::Forms::Timer(this->components));
            this->SuspendLayout();
            //
            // _bg
            //
            this->_bg->Dock = System::Windows::Forms::DockStyle::Fill;
            this->_bg->Location = System::Drawing::Point(0, 0);
            this->_bg->Name = L"_bg";
            this->_bg->Size = System::Drawing::Size(720, 460);
            this->_bg->TabIndex = 0;
            //
            // _bar
            //
            this->_bar->Anchor = System::Windows::Forms::AnchorStyles::Bottom;
            this->_bar->GlowColor = System::Drawing::Color::FromArgb(0, 255, 178);
            this->_bar->Location = System::Drawing::Point(90, 380);
            this->_bar->Maximum = 100;
            this->_bar->Name = L"_bar";
            this->_bar->Size = System::Drawing::Size(540, 28);
            this->_bar->TabIndex = 1;
            this->_bar->Value = 0;
            //
            // _loadTimer
            //
            this->_loadTimer->Interval = 32;
            this->_loadTimer->Enabled = true;
            this->_loadTimer->Tick += gcnew System::EventHandler(this, &SplashForm::OnLoadTick);
            //
            // SplashForm
            //
            this->AutoScaleDimensions = System::Drawing::SizeF(7, 15);
            this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
            this->BackColor = System::Drawing::Color::FromArgb(10, 14, 26);
            this->ClientSize = System::Drawing::Size(720, 460);
            this->Controls->Add(this->_bar);
            this->Controls->Add(this->_bg);
            this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::None;
            this->Name = L"SplashForm";
            this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
            this->WindowState = System::Windows::Forms::FormWindowState::Maximized;
            this->Text = L"Hi Script!";
            this->ResumeLayout(false);
        }
#pragma endregion

        System::Void OnLoadTick(System::Object^ /*sender*/, System::EventArgs^ /*e*/)
        {
            _progress += 2;
            if (_progress > 100) _progress = 100;
            _bar->Value = _progress;
            Invalidate(false);
            if (_progress >= 100) {
                _loadTimer->Stop();
                this->Hide();

                // Проверяем, есть ли существующие профили
                List<Player^>^ players = DatabaseManager::Instance->ListPlayers();

                if (players->Count > 0) {
                    // Если есть профили - показываем экран выбора
                    ProfileSelectorForm^ psf = gcnew ProfileSelectorForm();
                    psf->ShowDialog();
                } else {
                    // Если профилей нет - показываем форму создания первого профиля
                    ProfileForm^ pf = gcnew ProfileForm();
                    pf->ShowDialog();
                }

                this->Close();
            }
        }
    };
}
