#pragma once
// =============================================================
// HRM Clone — LevelSelectForm (выбор уровня)
// Разработчик: Hamroqulov Samirbek
// =============================================================

using namespace System;
using namespace System::Drawing;
using namespace System::Windows::Forms;
using namespace System::Collections::Generic;

#include "../Theme.h"
#include "../Engine/Level.h"

namespace HiScript {

    ref class GameForm;   // forward

    public ref class LevelSelectForm : public Form {
    public:
        LevelSelectForm() { InitializeComponent(); }

    protected:
        ~LevelSelectForm() { if (components) delete components; }

    private:
        System::ComponentModel::IContainer^ components;
        List<Level^>^   levels;
        FlowLayoutPanel^ flowPanel;
        Label^          lblTitle;
        Button^         btnBack;

        void InitializeComponent() {
            components = gcnew System::ComponentModel::Container();
            this->SuspendLayout();

            this->Text            = L"Выбор уровня — " + Theme::AppName;
            this->Size            = System::Drawing::Size(800, 620);
            this->StartPosition   = FormStartPosition::CenterScreen;
            this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;
            this->MaximizeBox     = false;
            this->BackColor       = Theme::Background;

            // Title
            lblTitle = gcnew Label();
            lblTitle->Text      = L"ВЫБЕРИ УРОВЕНЬ";
            lblTitle->Font      = gcnew Drawing::Font("Consolas", 22, FontStyle::Bold);
            lblTitle->ForeColor = Theme::Accent;
            lblTitle->BackColor = Color::Transparent;
            lblTitle->AutoSize  = false;
            lblTitle->TextAlign = ContentAlignment::MiddleCenter;
            lblTitle->Size      = System::Drawing::Size(760, 50);
            lblTitle->Location  = Point(20, 10);

            // Flow panel for level buttons
            flowPanel = gcnew FlowLayoutPanel();
            flowPanel->Location    = Point(20, 70);
            flowPanel->Size        = System::Drawing::Size(760, 460);
            flowPanel->BackColor   = Color::Transparent;
            flowPanel->AutoScroll  = true;
            flowPanel->FlowDirection = System::Windows::Forms::FlowDirection::LeftToRight;
            flowPanel->WrapContents  = true;
            flowPanel->Padding     = System::Windows::Forms::Padding(10);

            // Back button
            btnBack = gcnew Button();
            btnBack->Text      = L"← НАЗАД";
            btnBack->Font      = gcnew Drawing::Font("Consolas", 11, FontStyle::Bold);
            btnBack->ForeColor = Theme::TextSecondary;
            btnBack->BackColor = Theme::Panel;
            btnBack->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            btnBack->FlatAppearance->BorderColor = Theme::TextMuted;
            btnBack->Size      = System::Drawing::Size(120, 40);
            btnBack->Location  = Point(20, 540);
            btnBack->Cursor    = Cursors::Hand;
            btnBack->Click    += gcnew EventHandler(this, &LevelSelectForm::OnBackClick);

            this->Controls->Add(lblTitle);
            this->Controls->Add(flowPanel);
            this->Controls->Add(btnBack);

            // Populate levels
            levels = LevelData::GetAllLevels();
            for (int i = 0; i < levels->Count; i++) {
                Level^ lv = levels[i];

                Panel^ card = gcnew Panel();
                card->Size      = System::Drawing::Size(220, 120);
                card->BackColor = Theme::Panel;
                card->Margin    = System::Windows::Forms::Padding(10);
                card->Cursor    = Cursors::Hand;
                card->Tag       = i;

                Label^ lblNum = gcnew Label();
                lblNum->Text      = String::Format(L"#{0}", lv->Id);
                lblNum->Font      = gcnew Drawing::Font("Consolas", 20, FontStyle::Bold);
                lblNum->ForeColor = Theme::AccentGold;
                lblNum->BackColor = Color::Transparent;
                lblNum->Location  = Point(10, 8);
                lblNum->AutoSize  = true;

                Label^ lblName = gcnew Label();
                lblName->Text      = lv->Title;
                lblName->Font      = gcnew Drawing::Font("Segoe UI", 11, FontStyle::Bold);
                lblName->ForeColor = Theme::TextPrimary;
                lblName->BackColor = Color::Transparent;
                lblName->Location  = Point(10, 48);
                lblName->Size      = System::Drawing::Size(200, 25);
                lblName->AutoSize  = false;

                Label^ lblGoal = gcnew Label();
                lblGoal->Text      = String::Format(L"Цель: {0} шагов / {1} команд",
                                                    lv->GoalSteps, lv->GoalInstructions);
                lblGoal->Font      = gcnew Drawing::Font("Segoe UI", 8);
                lblGoal->ForeColor = Theme::TextSecondary;
                lblGoal->BackColor = Color::Transparent;
                lblGoal->Location  = Point(10, 78);
                lblGoal->Size      = System::Drawing::Size(200, 18);

                // Commands indicator
                String^ cmds = "";
                for each (OpCode op in lv->AvailableCommands)
                    cmds += Instruction::ShortName(op) + " ";
                Label^ lblCmds = gcnew Label();
                lblCmds->Text      = cmds;
                lblCmds->Font      = gcnew Drawing::Font("Consolas", 7);
                lblCmds->ForeColor = Theme::Accent;
                lblCmds->BackColor = Color::Transparent;
                lblCmds->Location  = Point(10, 98);
                lblCmds->Size      = System::Drawing::Size(200, 15);

                card->Controls->Add(lblNum);
                card->Controls->Add(lblName);
                card->Controls->Add(lblGoal);
                card->Controls->Add(lblCmds);

                // Click handlers on card and children
                card->Click   += gcnew EventHandler(this, &LevelSelectForm::OnLevelClick);
                lblNum->Click += gcnew EventHandler(this, &LevelSelectForm::OnLevelChildClick);
                lblName->Click += gcnew EventHandler(this, &LevelSelectForm::OnLevelChildClick);
                lblGoal->Click += gcnew EventHandler(this, &LevelSelectForm::OnLevelChildClick);
                lblCmds->Click += gcnew EventHandler(this, &LevelSelectForm::OnLevelChildClick);
                lblNum->Tag  = i;
                lblName->Tag = i;
                lblGoal->Tag = i;
                lblCmds->Tag = i;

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

        void OpenLevel(int index);
    };
}
