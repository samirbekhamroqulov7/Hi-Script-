#pragma once
// =============================================================
// Hi Script! — экран выбора профиля (как в Chrome).
// Показывает карточки существующих профилей + кнопку "Добавить".
// Разработчики: Hamroqulov Samirbek, Avezjanov Bobur, Sultonov Husan
// =============================================================

#include "../Controls/NeonButton.h"
#include "../Controls/AvatarViewHelper.h"
#include "../Data/PlayerProgress.h"
#include "../Data/DatabaseManager.h"
#include "../Theme.h"
#include "../AppIcon.h"
#include "../Localization/LocalizationManager.h"
#include "ProfileForm.h"
#include "MainMenuForm.h"

namespace HiScript {

    using namespace System;
    using namespace System::ComponentModel;
    using namespace System::Collections::Generic;
    using namespace System::Drawing;
    using namespace System::Drawing::Drawing2D;
    using namespace System::Windows::Forms;

    public ref class ProfileCard : public Panel {
    public:
        property String^ ProfileName;
        property int Level;
        property int AvatarId;
        property String^ AvatarPath;
        property bool IsAddNew;

        ProfileCard() {
            IsAddNew = false;
            Level = 1;
            AvatarId = 0;
            AvatarPath = "";
            Size = System::Drawing::Size(200, 240);
            BackColor = Theme::Panel;
            Cursor = Cursors::Hand;
            DoubleBuffered = true;
        }

    protected:
        void OnPaint(PaintEventArgs^ e) override {
            Panel::OnPaint(e);
            Graphics^ g = e->Graphics;
            g->SmoothingMode = SmoothingMode::AntiAlias;
            g->TextRenderingHint = System::Drawing::Text::TextRenderingHint::ClearTypeGridFit;

            Rectangle r = ClientRectangle;
            r.Inflate(-2, -2);

            // Фон карточки с градиентом
            LinearGradientBrush^ bgBrush = gcnew LinearGradientBrush(
                r, Color::FromArgb(20, 28, 46), Color::FromArgb(15, 22, 38), 90.0f);
            g->FillRectangle(bgBrush, r);
            delete bgBrush;

            // Рамка
            Pen^ borderPen = gcnew Pen(Theme::AccentPrimary, 2.0f);
            g->DrawRectangle(borderPen, r);
            delete borderPen;

            if (IsAddNew) {
                // Кнопка "Добавить профиль"
                System::Drawing::Font^ iconFont = gcnew System::Drawing::Font(L"Segoe UI", 48, FontStyle::Bold);
                SolidBrush^ iconBrush = gcnew SolidBrush(Theme::AccentPrimary);
                StringFormat^ sf = gcnew StringFormat();
                sf->Alignment = StringAlignment::Center;
                sf->LineAlignment = StringAlignment::Center;
                g->DrawString("+", iconFont, iconBrush, Rectangle(0, 40, Width, 80), sf);
                delete iconFont; delete iconBrush;

                System::Drawing::Font^ textFont = gcnew System::Drawing::Font(L"Segoe UI", 12, FontStyle::Bold);
                SolidBrush^ textBrush = gcnew SolidBrush(Theme::TextPrimary);
                g->DrawString(LocalizationManager::T("profile_add_new"), textFont, textBrush,
                    Rectangle(0, 140, Width, 40), sf);
                delete textFont; delete textBrush;
            } else {
                // Аватар
                Rectangle avatarRect(50, 30, 100, 100);
                Bitmap^ avatar = AvatarViewHelper::CreateAvatar(AvatarId, AvatarPath, 100);
                g->DrawImage(avatar, avatarRect);
                delete avatar;

                StringFormat^ sf = gcnew StringFormat();
                sf->Alignment = StringAlignment::Center;
                sf->LineAlignment = StringAlignment::Center;

                // Имя профиля
                System::Drawing::Font^ nameFont = gcnew System::Drawing::Font(L"Segoe UI", 14, FontStyle::Bold);
                SolidBrush^ nameBrush = gcnew SolidBrush(Theme::TextPrimary);
                g->DrawString(ProfileName, nameFont, nameBrush,
                    Rectangle(10, 145, Width - 20, 30), sf);
                delete nameFont; delete nameBrush;

                // Уровень
                System::Drawing::Font^ levelFont = gcnew System::Drawing::Font(L"Segoe UI", 11);
                SolidBrush^ levelBrush = gcnew SolidBrush(Theme::AccentGold);
                g->DrawString("Level " + Level, levelFont, levelBrush,
                    Rectangle(10, 180, Width - 20, 25), sf);
                delete levelFont; delete levelBrush;
            }
        }

        void OnMouseEnter(EventArgs^ e) override {
            Panel::OnMouseEnter(e);
            BackColor = Color::FromArgb(25, 35, 55);
            Invalidate();
        }

        void OnMouseLeave(EventArgs^ e) override {
            Panel::OnMouseLeave(e);
            BackColor = Theme::Panel;
            Invalidate();
        }
    };

    public ref class ProfileSelectorForm : public System::Windows::Forms::Form
    {
    public:
        ProfileSelectorForm(void)
        {
            InitializeComponent();
            AppIcon::ApplyToForm(this);
            BackColor = Theme::Background;
            ForeColor = Theme::TextPrimary;
            Text = Theme::AppName + " — " + LocalizationManager::T("profile_select_title");
            _title->Text = LocalizationManager::T("profile_select_title");
            _subtitle->Text = LocalizationManager::T("profile_select_subtitle");
            LoadProfiles();
            LocalizationManager::ApplyTo(this);
        }

        property PlayerProgress^ SelectedProfile { PlayerProgress^ get() { return _selectedProfile; } }

    protected:
        ~ProfileSelectorForm()
        {
            if (components) delete components;
        }

    private:
        PlayerProgress^ _selectedProfile;
        System::ComponentModel::IContainer^ components;
        System::Windows::Forms::Label^ _title;
        System::Windows::Forms::Label^ _subtitle;
        System::Windows::Forms::FlowLayoutPanel^ _profilesPanel;

        void InitializeComponent(void)
        {
            this->components = (gcnew System::ComponentModel::Container());
            this->_title = (gcnew System::Windows::Forms::Label());
            this->_subtitle = (gcnew System::Windows::Forms::Label());
            this->_profilesPanel = (gcnew System::Windows::Forms::FlowLayoutPanel());
            this->SuspendLayout();

            // _title
            this->_title->AutoSize = true;
            this->_title->Font = (gcnew System::Drawing::Font(L"Segoe UI", 32, System::Drawing::FontStyle::Bold));
            this->_title->ForeColor = Theme::AccentPrimary;
            this->_title->Location = System::Drawing::Point(40, 40);
            this->_title->Name = L"_title";
            this->_title->Size = System::Drawing::Size(300, 60);
            this->_title->TabIndex = 0;
            this->_title->Text = L"Выберите профиль";

            // _subtitle
            this->_subtitle->AutoSize = true;
            this->_subtitle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 12));
            this->_subtitle->ForeColor = Theme::TextSecondary;
            this->_subtitle->Location = System::Drawing::Point(40, 110);
            this->_subtitle->Name = L"_subtitle";
            this->_subtitle->Size = System::Drawing::Size(400, 21);
            this->_subtitle->TabIndex = 1;
            this->_subtitle->Text = L"Выберите существующий профиль или создайте новый";

            // _profilesPanel
            this->_profilesPanel->AutoScroll = true;
            this->_profilesPanel->Location = System::Drawing::Point(40, 160);
            this->_profilesPanel->Name = L"_profilesPanel";
            this->_profilesPanel->Size = System::Drawing::Size(944, 500);
            this->_profilesPanel->TabIndex = 2;
            this->_profilesPanel->Padding = System::Windows::Forms::Padding(10);

            // ProfileSelectorForm
            this->AutoScaleDimensions = System::Drawing::SizeF(7, 15);
            this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
            this->BackColor = Theme::Background;
            this->ClientSize = System::Drawing::Size(1024, 720);
            this->Controls->Add(this->_profilesPanel);
            this->Controls->Add(this->_subtitle);
            this->Controls->Add(this->_title);
            this->ForeColor = Theme::TextPrimary;
            this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::Sizable;
            this->MaximizeBox = true;
            this->Name = L"ProfileSelectorForm";
            this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
            this->WindowState = System::Windows::Forms::FormWindowState::Maximized;
            this->Text = L"Hi Script!";
            this->ResumeLayout(false);
            this->PerformLayout();
        }

        void LoadProfiles()
        {
            _profilesPanel->Controls->Clear();

            // Загружаем существующие профили
            List<Player^>^ players = DatabaseManager::Instance->ListPlayers();
            for each (Player^ p in players) {
                ProfileCard^ card = gcnew ProfileCard();
                card->ProfileName = p->Name;
                card->Level = p->Level;
                card->AvatarId = p->AvatarId;
                card->AvatarPath = p->AvatarPath;
                card->IsAddNew = false;
                card->Click += gcnew EventHandler(this, &ProfileSelectorForm::OnProfileClick);
                card->Tag = p->Name;
                _profilesPanel->Controls->Add(card);
            }

            // Добавляем карточку "Создать новый профиль"
            ProfileCard^ addCard = gcnew ProfileCard();
            addCard->IsAddNew = true;
            addCard->Click += gcnew EventHandler(this, &ProfileSelectorForm::OnAddNewClick);
            _profilesPanel->Controls->Add(addCard);
        }

        void OnProfileClick(Object^ sender, EventArgs^ /*e*/)
        {
            ProfileCard^ card = (ProfileCard^)sender;
            String^ name = (String^)card->Tag;

            _selectedProfile = PlayerProgress::Load(name);

            MainMenuForm^ menu = gcnew MainMenuForm(_selectedProfile);
            Hide();
            menu->ShowDialog();
            Close();
        }

        void OnAddNewClick(Object^ /*sender*/, EventArgs^ /*e*/)
        {
            ProfileForm^ pf = gcnew ProfileForm();
            Hide();
            pf->ShowDialog();

            if (pf->Progress != nullptr) {
                _selectedProfile = pf->Progress;
                MainMenuForm^ menu = gcnew MainMenuForm(_selectedProfile);
                menu->ShowDialog();
            }
            Close();
        }
    };
}
