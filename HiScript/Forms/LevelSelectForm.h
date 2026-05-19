#pragma once
// =============================================================
// HRM Clone — LevelSelectForm (выбор уровня)
// Разработчики: Hamroqulov Samirbek, Avezjanov Bobur, Sultonov Husan
// =============================================================

using namespace System;
using namespace System::Drawing;
using namespace System::Windows::Forms;
using namespace System::Collections::Generic;

#include "../Theme.h"
#include "../AppIcon.h"
#include "../Engine/GameCore.h"
#include "GameForm.h"

namespace HiScript {

    ref class GameForm;   // forward

    public ref class LevelSelectForm : public Form {
    public:
        LevelSelectForm() {
            InitializeComponent();
            AppIcon::ApplyToForm(this);
        }

    protected:
        ~LevelSelectForm() { if (components) delete components; }

    private:
        System::ComponentModel::IContainer^ components;
        std::vector<HRM::Level>* levels;
        FlowLayoutPanel^ flowPanel;
        Label^          lblTitle;
        Button^         btnBack;

        void InitializeComponent() {
            components = gcnew System::ComponentModel::Container();
            this->SuspendLayout();

            this->Text            = L"Выбор уровня — " + Theme::AppName;
            this->WindowState     = FormWindowState::Maximized;
            this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::None;
            this->BackColor       = Theme::Background;

            int screenWidth  = Screen::PrimaryScreen->Bounds.Width;
            int screenHeight = Screen::PrimaryScreen->Bounds.Height;

            // Title
            lblTitle = gcnew Label();
            lblTitle->Text      = L"ВЫБЕРИ УРОВЕНЬ";
            lblTitle->Font      = gcnew Drawing::Font("Consolas", 32, FontStyle::Bold);
            lblTitle->ForeColor = Theme::AccentPrimary;
            lblTitle->BackColor = Color::Transparent;
            lblTitle->AutoSize  = false;
            lblTitle->TextAlign = ContentAlignment::MiddleCenter;
            lblTitle->Size      = System::Drawing::Size(screenWidth - 100, 80);
            lblTitle->Location  = Point(50, 30);

            // Flow panel for level buttons
            flowPanel = gcnew FlowLayoutPanel();
            flowPanel->Location    = Point(50, 130);
            flowPanel->Size        = System::Drawing::Size(screenWidth - 100, screenHeight - 250);
            flowPanel->BackColor   = Color::Transparent;
            flowPanel->AutoScroll  = true;
            flowPanel->FlowDirection = System::Windows::Forms::FlowDirection::LeftToRight;
            flowPanel->WrapContents  = true;
            flowPanel->Padding     = System::Windows::Forms::Padding(20);

            // Back button
            btnBack = gcnew Button();
            btnBack->Text      = L"← НАЗАД";
            btnBack->Font      = gcnew Drawing::Font("Consolas", 14, FontStyle::Bold);
            btnBack->ForeColor = Theme::TextPrimary;
            btnBack->BackColor = Theme::Panel;
            btnBack->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            btnBack->FlatAppearance->BorderColor = Theme::AccentPrimary;
            btnBack->FlatAppearance->BorderSize = 2;
            btnBack->Size      = System::Drawing::Size(180, 60);
            btnBack->Location  = Point(50, screenHeight - 90);
            btnBack->Cursor    = Cursors::Hand;
            btnBack->Click    += gcnew EventHandler(this, &LevelSelectForm::OnBackClick);

            this->Controls->Add(lblTitle);
            this->Controls->Add(flowPanel);
            this->Controls->Add(btnBack);

            // Populate levels
            levels = new std::vector<HRM::Level>(HRM::LevelManager::getAllLevels());
            for (size_t i = 0; i < levels->size(); i++) {
                HRM::Level& lv = (*levels)[i];

                Panel^ card = gcnew Panel();
                card->Size      = System::Drawing::Size(280, 160);
                card->BackColor = Theme::Panel;
                card->Margin    = System::Windows::Forms::Padding(15);
                card->Cursor    = Cursors::Hand;
                card->Tag       = (int)i;

                Label^ lblNum = gcnew Label();
                lblNum->Text      = String::Format(L"#{0}", lv.id);
                lblNum->Font      = gcnew Drawing::Font("Consolas", 28, FontStyle::Bold);
                lblNum->ForeColor = Theme::AccentGold;
                lblNum->BackColor = Color::Transparent;
                lblNum->Location  = Point(15, 12);
                lblNum->AutoSize  = true;

                Label^ lblName = gcnew Label();
                lblName->Text      = gcnew String(lv.name.c_str());
                lblName->Font      = gcnew Drawing::Font("Segoe UI", 13, FontStyle::Bold);
                lblName->ForeColor = Theme::TextPrimary;
                lblName->BackColor = Color::Transparent;
                lblName->Location  = Point(15, 60);
                lblName->Size      = System::Drawing::Size(250, 30);
                lblName->AutoSize  = false;

                Label^ lblDesc = gcnew Label();
                lblDesc->Text      = gcnew String(lv.description.c_str());
                lblDesc->Font      = gcnew Drawing::Font("Segoe UI", 9);
                lblDesc->ForeColor = Theme::TextSecondary;
                lblDesc->BackColor = Color::Transparent;
                lblDesc->Location  = Point(15, 100);
                lblDesc->Size      = System::Drawing::Size(250, 40);

                // Commands indicator
                String^ cmds = "";
                for (auto it = lv.allowedOps.begin(); it != lv.allowedOps.end(); ++it) {
                    cmds += gcnew String(HRM::Instruction::opName(*it)) + " ";
                }
                Label^ lblCmds = gcnew Label();
                lblCmds->Text      = cmds;
                lblCmds->Font      = gcnew Drawing::Font("Consolas", 8, FontStyle::Bold);
                lblCmds->ForeColor = Theme::AccentPrimary;
                lblCmds->BackColor = Color::Transparent;
                lblCmds->Location  = Point(15, 128);
                lblCmds->Size      = System::Drawing::Size(250, 20);

                card->Controls->Add(lblNum);
                card->Controls->Add(lblName);
                card->Controls->Add(lblDesc);
                card->Controls->Add(lblCmds);

                // Click handlers on card and children
                card->Click   += gcnew EventHandler(this, &LevelSelectForm::OnLevelClick);
                lblNum->Click += gcnew EventHandler(this, &LevelSelectForm::OnLevelChildClick);
                lblName->Click += gcnew EventHandler(this, &LevelSelectForm::OnLevelChildClick);
                lblDesc->Click += gcnew EventHandler(this, &LevelSelectForm::OnLevelChildClick);
                lblCmds->Click += gcnew EventHandler(this, &LevelSelectForm::OnLevelChildClick);
                lblNum->Tag  = (int)i;
                lblName->Tag = (int)i;
                lblDesc->Tag = (int)i;
                lblCmds->Tag = (int)i;

                flowPanel->Controls->Add(card);
            }

            this->ResumeLayout(false);
        }

        void OnBackClick(Object^, EventArgs^) {
            this->Close();
        }

        void OnLevelChildClick(Object^ sender, EventArgs^ e) {
            Control^ ctrl = safe_cast<Control^>(sender);
            int idx = (int)ctrl->Tag;
            OpenLevel(idx);
        }

        void OnLevelClick(Object^ sender, EventArgs^ e) {
            Panel^ card = safe_cast<Panel^>(sender);
            int idx = (int)card->Tag;
            OpenLevel(idx);
        }

        void OpenLevel(int index) {
            if (index < 0 || index >= (int)levels->size()) return;

            GameForm^ gameForm = gcnew GameForm();
            this->Hide();
            gameForm->ShowDialog(this);
            this->Show();
        }
    };
}
