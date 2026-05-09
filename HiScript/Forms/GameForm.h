#pragma once
// =============================================================
// HRM Clone — GameForm (основной игровой экран)
// Три зоны: Палитра (слева), Код (центр), Визуализация (справа)
// Разработчик: Hamroqulov Samirbek
// =============================================================

using namespace System;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace System::Drawing::Text;
using namespace System::Windows::Forms;
using namespace System::Collections::Generic;

#include "../Theme.h"
#include "../Engine/Instruction.h"
#include "../Engine/Level.h"
#include "../Engine/HRMEngine.h"

namespace HiScript {

    // =========================================================
    //  Состояние анимации
    // =========================================================
    enum class AnimState { IDLE, MOVING, PAUSE };

    // =========================================================
    //  GameForm
    // =========================================================
    public ref class GameForm : public Form {
    public:
        GameForm(Level^ level) {
            currentLevel = level;
            engine       = gcnew HRMEngine();
            engine->LoadLevel(level);
            InitializeComponent();
            RefreshVisualization();
        }

    protected:
        ~GameForm() { if (components) delete components; }

    private:
        System::ComponentModel::IContainer^ components;

        // --- Engine ---
        HRMEngine^   engine;
        Level^       currentLevel;

        // --- Левая панель (палитра) ---
        Panel^       leftPanel;
        Label^       lblPalette;

        // --- Центральная панель (код) ---
        Panel^       centerPanel;
        Label^       lblCode;
        ListBox^     codeListBox;
        Button^      btnMoveUp;
        Button^      btnMoveDown;
        Button^      btnDeleteCmd;
        Button^      btnClearAll;

        // --- Правая панель (визуализация) ---
        Panel^       rightPanel;
        PictureBox^  pictureBox;

        // --- Нижняя панель (управление) ---
        Panel^       bottomPanel;
        Button^      btnPlay;
        Button^      btnStep;
        Button^      btnStop;
        Button^      btnReset;
        TrackBar^    trackSpeed;
        Label^       lblSpeed;
        Label^       lblLevelInfo;
        Label^       lblStatus;
        Label^       lblHolding;
        Button^      btnBackToMenu;

        // --- Таймеры ---
        Timer^       animTimer;
        Timer^       execTimer;

        // --- Анимация ---
        AnimState    animState;
        PointF       workerPos;
        PointF       workerTarget;
        PointF       workerStart;
        int          animFrame;
        int          animTotalFrames;
        bool         autoRunning;
        int          lastFloorIndex;

        // --- Константы визуализации ---
        static const int CELL_SIZE    = 56;
        static const int CELL_GAP     = 4;
        static const int GRID_COLS    = 6;
        static const int GRID_ROWS    = 4;
        static const int GRID_X       = 160;
        static const int GRID_Y       = 100;
        static const int WORKER_SIZE  = 36;
        static const int BOX_SIZE     = 42;

        // =======================================================
        //  InitializeComponent
        // =======================================================
        void InitializeComponent() {
            components = gcnew System::ComponentModel::Container();
            this->SuspendLayout();

            this->Text            = String::Format(L"{0} — Уровень {1}: {2}",
                                                   Theme::AppName, currentLevel->Id, currentLevel->Title);
            this->ClientSize      = System::Drawing::Size(1260, 780);
            this->StartPosition   = FormStartPosition::CenterScreen;
            this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;
            this->MaximizeBox     = false;
            this->BackColor       = Theme::Background;
            this->DoubleBuffered  = true;

            CreateLeftPanel();
            CreateCenterPanel();
            CreateRightPanel();
            CreateBottomPanel();
            CreateTimers();

            // Animation defaults
            animState      = AnimState::IDLE;
            workerPos      = PointF(380, 310);
            workerTarget   = workerPos;
            workerStart    = workerPos;
            animFrame      = 0;
            animTotalFrames = 10;
            autoRunning    = false;
            lastFloorIndex = -1;

            this->ResumeLayout(false);
        }

        // =======================================================
        //  Левая панель — палитра команд
        // =======================================================
        void CreateLeftPanel() {
            leftPanel = gcnew Panel();
            leftPanel->Location  = Point(0, 0);
            leftPanel->Size      = System::Drawing::Size(170, 680);
            leftPanel->BackColor = Theme::Panel;

            lblPalette = gcnew Label();
            lblPalette->Text      = L"КОМАНДЫ";
            lblPalette->Font      = gcnew Drawing::Font("Consolas", 13, FontStyle::Bold);
            lblPalette->ForeColor = Theme::Accent;
            lblPalette->BackColor = Color::Transparent;
            lblPalette->Location  = Point(10, 8);
            lblPalette->AutoSize  = true;
            leftPanel->Controls->Add(lblPalette);

            int y = 42;
            for each (OpCode op in currentLevel->AvailableCommands) {
                Button^ btn = MakePaletteButton(op, y);
                leftPanel->Controls->Add(btn);
                y += 44;
            }

            this->Controls->Add(leftPanel);
        }

        Button^ MakePaletteButton(OpCode op, int y) {
            Button^ btn = gcnew Button();
            btn->Text      = Instruction::OpCodeName(op);
            btn->Tag       = (int)op;
            btn->Font      = gcnew Drawing::Font("Consolas", 10, FontStyle::Bold);
            btn->ForeColor = Theme::TextPrimary;
            btn->BackColor = GetButtonColor(op);
            btn->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            btn->FlatAppearance->BorderSize = 0;
            btn->Size      = System::Drawing::Size(150, 38);
            btn->Location  = Point(10, y);
            btn->Cursor    = Cursors::Hand;
            btn->Click    += gcnew EventHandler(this, &GameForm::OnPaletteClick);

            // Drag-and-Drop source
            btn->MouseDown += gcnew MouseEventHandler(this, &GameForm::OnPaletteMouseDown);
            return btn;
        }

        Color GetButtonColor(OpCode op) {
            switch (op) {
            case OpCode::INBOX:            return Theme::BtnInbox;
            case OpCode::OUTBOX:           return Theme::BtnOutbox;
            case OpCode::COPYFROM:
            case OpCode::COPYTO:           return Theme::BtnCopy;
            case OpCode::ADD:
            case OpCode::SUB:              return Theme::BtnMath;
            case OpCode::JUMP:
            case OpCode::JUMP_IF_ZERO:
            case OpCode::JUMP_IF_NEGATIVE: return Theme::BtnJump;
            default: return Theme::Panel;
            }
        }

        // =======================================================
        //  Центральная панель — программа (код)
        // =======================================================
        void CreateCenterPanel() {
            centerPanel = gcnew Panel();
            centerPanel->Location  = Point(170, 0);
            centerPanel->Size      = System::Drawing::Size(280, 680);
            centerPanel->BackColor = Theme::BackgroundAlt;

            lblCode = gcnew Label();
            lblCode->Text      = L"ПРОГРАММА";
            lblCode->Font      = gcnew Drawing::Font("Consolas", 13, FontStyle::Bold);
            lblCode->ForeColor = Theme::Accent;
            lblCode->BackColor = Color::Transparent;
            lblCode->Location  = Point(10, 8);
            lblCode->AutoSize  = true;
            centerPanel->Controls->Add(lblCode);

            codeListBox = gcnew ListBox();
            codeListBox->Location    = Point(10, 38);
            codeListBox->Size        = System::Drawing::Size(260, 540);
            codeListBox->Font        = gcnew Drawing::Font("Consolas", 11);
            codeListBox->BackColor   = Theme::CodeNormal;
            codeListBox->ForeColor   = Theme::TextPrimary;
            codeListBox->BorderStyle = System::Windows::Forms::BorderStyle::None;
            codeListBox->DrawMode    = DrawMode::OwnerDrawFixed;
            codeListBox->ItemHeight  = 26;
            codeListBox->DrawItem   += gcnew DrawItemEventHandler(this, &GameForm::OnCodeListDrawItem);

            // Drop target
            codeListBox->AllowDrop  = true;
            codeListBox->DragEnter += gcnew DragEventHandler(this, &GameForm::OnCodeDragEnter);
            codeListBox->DragDrop  += gcnew DragEventHandler(this, &GameForm::OnCodeDragDrop);

            centerPanel->Controls->Add(codeListBox);

            // Buttons row 1
            btnMoveUp = MakeSmallButton(L"▲", Point(10, 585), 60);
            btnMoveUp->Click += gcnew EventHandler(this, &GameForm::OnMoveUpClick);
            centerPanel->Controls->Add(btnMoveUp);

            btnMoveDown = MakeSmallButton(L"▼", Point(75, 585), 60);
            btnMoveDown->Click += gcnew EventHandler(this, &GameForm::OnMoveDownClick);
            centerPanel->Controls->Add(btnMoveDown);

            btnDeleteCmd = MakeSmallButton(L"✕", Point(140, 585), 60);
            btnDeleteCmd->Click += gcnew EventHandler(this, &GameForm::OnDeleteClick);
            centerPanel->Controls->Add(btnDeleteCmd);

            btnClearAll = MakeSmallButton(L"CLR", Point(205, 585), 60);
            btnClearAll->Click += gcnew EventHandler(this, &GameForm::OnClearClick);
            centerPanel->Controls->Add(btnClearAll);

            // Level description
            Label^ lblDesc = gcnew Label();
            lblDesc->Text      = currentLevel->Description;
            lblDesc->Font      = gcnew Drawing::Font("Segoe UI", 9);
            lblDesc->ForeColor = Theme::TextSecondary;
            lblDesc->BackColor = Color::Transparent;
            lblDesc->Location  = Point(10, 625);
            lblDesc->Size      = System::Drawing::Size(260, 50);
            centerPanel->Controls->Add(lblDesc);

            this->Controls->Add(centerPanel);
        }

        Button^ MakeSmallButton(String^ text, Point loc, int w) {
            Button^ btn = gcnew Button();
            btn->Text      = text;
            btn->Font      = gcnew Drawing::Font("Consolas", 10, FontStyle::Bold);
            btn->ForeColor = Theme::TextPrimary;
            btn->BackColor = Theme::PanelLight;
            btn->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            btn->FlatAppearance->BorderColor = Theme::TextMuted;
            btn->Size      = System::Drawing::Size(w, 32);
            btn->Location  = loc;
            btn->Cursor    = Cursors::Hand;
            return btn;
        }

        // =======================================================
        //  Правая панель — визуализация
        // =======================================================
        void CreateRightPanel() {
            rightPanel = gcnew Panel();
            rightPanel->Location  = Point(450, 0);
            rightPanel->Size      = System::Drawing::Size(810, 680);
            rightPanel->BackColor = Theme::Background;

            pictureBox = gcnew PictureBox();
            pictureBox->Location = Point(5, 5);
            pictureBox->Size     = System::Drawing::Size(800, 670);
            pictureBox->BackColor = Color::FromArgb(13, 17, 23);
            pictureBox->Paint   += gcnew PaintEventHandler(this, &GameForm::OnPictureBoxPaint);
            rightPanel->Controls->Add(pictureBox);

            this->Controls->Add(rightPanel);
        }

        // =======================================================
        //  Нижняя панель — управление
        // =======================================================
        void CreateBottomPanel() {
            bottomPanel = gcnew Panel();
            bottomPanel->Location  = Point(0, 680);
            bottomPanel->Size      = System::Drawing::Size(1260, 100);
            bottomPanel->BackColor = Theme::Panel;

            btnPlay = MakeControlButton(L"▶ ПУСК", Point(10, 10));
            btnPlay->BackColor = Theme::BtnInbox;
            btnPlay->Click += gcnew EventHandler(this, &GameForm::OnPlayClick);
            bottomPanel->Controls->Add(btnPlay);

            btnStep = MakeControlButton(L"⏩ ШАГ", Point(110, 10));
            btnStep->Click += gcnew EventHandler(this, &GameForm::OnStepClick);
            bottomPanel->Controls->Add(btnStep);

            btnStop = MakeControlButton(L"⏹ СТОП", Point(210, 10));
            btnStop->BackColor = Theme::BtnOutbox;
            btnStop->Click += gcnew EventHandler(this, &GameForm::OnStopClick);
            bottomPanel->Controls->Add(btnStop);

            btnReset = MakeControlButton(L"↺ СБРОС", Point(310, 10));
            btnReset->Click += gcnew EventHandler(this, &GameForm::OnResetClick);
            bottomPanel->Controls->Add(btnReset);

            // Speed
            lblSpeed = gcnew Label();
            lblSpeed->Text      = L"Скорость:";
            lblSpeed->Font      = gcnew Drawing::Font("Segoe UI", 9);
            lblSpeed->ForeColor = Theme::TextSecondary;
            lblSpeed->BackColor = Color::Transparent;
            lblSpeed->Location  = Point(430, 8);
            lblSpeed->AutoSize  = true;
            bottomPanel->Controls->Add(lblSpeed);

            trackSpeed = gcnew TrackBar();
            trackSpeed->Location = Point(430, 30);
            trackSpeed->Size     = System::Drawing::Size(180, 30);
            trackSpeed->Minimum  = 1;
            trackSpeed->Maximum  = 10;
            trackSpeed->Value    = 5;
            trackSpeed->TickFrequency = 1;
            trackSpeed->BackColor = Theme::Panel;
            bottomPanel->Controls->Add(trackSpeed);

            // Status labels
            lblLevelInfo = gcnew Label();
            lblLevelInfo->Text      = String::Format(L"Уровень {0}: {1}", currentLevel->Id, currentLevel->Title);
            lblLevelInfo->Font      = gcnew Drawing::Font("Consolas", 11, FontStyle::Bold);
            lblLevelInfo->ForeColor = Theme::AccentGold;
            lblLevelInfo->BackColor = Color::Transparent;
            lblLevelInfo->Location  = Point(640, 8);
            lblLevelInfo->AutoSize  = true;
            bottomPanel->Controls->Add(lblLevelInfo);

            lblStatus = gcnew Label();
            lblStatus->Text      = L"Готов";
            lblStatus->Font      = gcnew Drawing::Font("Segoe UI", 10);
            lblStatus->ForeColor = Theme::Accent;
            lblStatus->BackColor = Color::Transparent;
            lblStatus->Location  = Point(640, 32);
            lblStatus->Size      = System::Drawing::Size(400, 22);
            bottomPanel->Controls->Add(lblStatus);

            lblHolding = gcnew Label();
            lblHolding->Text      = L"В руках: (пусто)";
            lblHolding->Font      = gcnew Drawing::Font("Consolas", 10);
            lblHolding->ForeColor = Theme::TextSecondary;
            lblHolding->BackColor = Color::Transparent;
            lblHolding->Location  = Point(640, 56);
            lblHolding->AutoSize  = true;
            bottomPanel->Controls->Add(lblHolding);

            // Back to menu
            btnBackToMenu = gcnew Button();
            btnBackToMenu->Text      = L"← МЕНЮ";
            btnBackToMenu->Font      = gcnew Drawing::Font("Consolas", 9, FontStyle::Bold);
            btnBackToMenu->ForeColor = Theme::TextSecondary;
            btnBackToMenu->BackColor = Theme::PanelLight;
            btnBackToMenu->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            btnBackToMenu->FlatAppearance->BorderColor = Theme::TextMuted;
            btnBackToMenu->Size      = System::Drawing::Size(90, 35);
            btnBackToMenu->Location  = Point(1155, 10);
            btnBackToMenu->Cursor    = Cursors::Hand;
            btnBackToMenu->Click    += gcnew EventHandler(this, &GameForm::OnBackClick);
            bottomPanel->Controls->Add(btnBackToMenu);

            this->Controls->Add(bottomPanel);
        }

        Button^ MakeControlButton(String^ text, Point loc) {
            Button^ btn = gcnew Button();
            btn->Text      = text;
            btn->Font      = gcnew Drawing::Font("Consolas", 11, FontStyle::Bold);
            btn->ForeColor = Theme::TextPrimary;
            btn->BackColor = Theme::PanelLight;
            btn->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            btn->FlatAppearance->BorderSize = 0;
            btn->Size      = System::Drawing::Size(95, 40);
            btn->Location  = loc;
            btn->Cursor    = Cursors::Hand;
            return btn;
        }

        // =======================================================
        //  Таймеры
        // =======================================================
        void CreateTimers() {
            animTimer = gcnew Timer(components);
            animTimer->Interval = 20;
            animTimer->Tick += gcnew EventHandler(this, &GameForm::OnAnimTick);

            execTimer = gcnew Timer(components);
            execTimer->Interval = 400;
            execTimer->Tick += gcnew EventHandler(this, &GameForm::OnExecTick);
        }

        // =======================================================
        //  Палитра — обработка кликов и Drag-and-Drop
        // =======================================================
        void OnPaletteClick(Object^ sender, EventArgs^) {
            if (autoRunning) return;
            Button^ btn = safe_cast<Button^>(sender);
            OpCode op = (OpCode)(int)btn->Tag;
            AddCommandFromPalette(op);
        }

        void OnPaletteMouseDown(Object^ sender, MouseEventArgs^ e) {
            if (e->Button == System::Windows::Forms::MouseButtons::Left) {
                Button^ btn = safe_cast<Button^>(sender);
                btn->DoDragDrop(btn->Tag, DragDropEffects::Copy);
            }
        }

        void OnCodeDragEnter(Object^, DragEventArgs^ e) {
            if (e->Data->GetDataPresent(Int32::typeid))
                e->Effect = DragDropEffects::Copy;
        }

        void OnCodeDragDrop(Object^, DragEventArgs^ e) {
            if (autoRunning) return;
            if (e->Data->GetDataPresent(Int32::typeid)) {
                int opInt = (int)e->Data->GetData(Int32::typeid);
                OpCode op = (OpCode)opInt;
                AddCommandFromPalette(op);
            }
        }

        void AddCommandFromPalette(OpCode op) {
            if (Instruction::NeedsArgument(op)) {
                int arg = 0;
                bool isJump = (op == OpCode::JUMP || op == OpCode::JUMP_IF_ZERO || op == OpCode::JUMP_IF_NEGATIVE);
                String^ prompt = isJump
                    ? L"Введите номер строки для перехода:"
                    : L"Введите индекс ячейки пола [0–23]:";
                int maxVal = isJump ? 99 : (engine->FloorSize - 1);

                if (!ShowArgumentDialog(Instruction::OpCodeName(op), prompt, maxVal, arg))
                    return;

                engine->Program->Add(gcnew Instruction(op, arg));
            }
            else {
                engine->Program->Add(gcnew Instruction(op));
            }
            RefreshCodeList();
        }

        // =======================================================
        //  Диалог ввода аргумента
        // =======================================================
        bool ShowArgumentDialog(String^ title, String^ prompt, int maxValue, int% result) {
            Form^ dlg = gcnew Form();
            dlg->Text            = title;
            dlg->Size            = System::Drawing::Size(320, 170);
            dlg->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
            dlg->StartPosition   = FormStartPosition::CenterParent;
            dlg->MaximizeBox     = false;
            dlg->MinimizeBox     = false;
            dlg->BackColor       = Theme::Panel;

            Label^ lbl = gcnew Label();
            lbl->Text      = prompt;
            lbl->Font      = gcnew Drawing::Font("Segoe UI", 10);
            lbl->ForeColor = Theme::TextPrimary;
            lbl->Location  = Point(15, 12);
            lbl->Size      = System::Drawing::Size(280, 22);

            NumericUpDown^ nud = gcnew NumericUpDown();
            nud->Font      = gcnew Drawing::Font("Consolas", 14);
            nud->Minimum   = 0;
            nud->Maximum   = maxValue;
            nud->Value     = 0;
            nud->Location  = Point(15, 40);
            nud->Size      = System::Drawing::Size(100, 30);
            nud->BackColor = Theme::BackgroundAlt;
            nud->ForeColor = Theme::TextPrimary;

            Button^ btnOK = gcnew Button();
            btnOK->Text         = "OK";
            btnOK->DialogResult = System::Windows::Forms::DialogResult::OK;
            btnOK->Font         = gcnew Drawing::Font("Segoe UI", 10, FontStyle::Bold);
            btnOK->BackColor    = Theme::Accent;
            btnOK->ForeColor    = Theme::Background;
            btnOK->FlatStyle    = System::Windows::Forms::FlatStyle::Flat;
            btnOK->Location     = Point(60, 85);
            btnOK->Size         = System::Drawing::Size(80, 34);

            Button^ btnCancel = gcnew Button();
            btnCancel->Text         = L"Отмена";
            btnCancel->DialogResult = System::Windows::Forms::DialogResult::Cancel;
            btnCancel->Font         = gcnew Drawing::Font("Segoe UI", 10);
            btnCancel->BackColor    = Theme::PanelLight;
            btnCancel->ForeColor    = Theme::TextPrimary;
            btnCancel->FlatStyle    = System::Windows::Forms::FlatStyle::Flat;
            btnCancel->Location     = Point(155, 85);
            btnCancel->Size         = System::Drawing::Size(80, 34);

            dlg->Controls->Add(lbl);
            dlg->Controls->Add(nud);
            dlg->Controls->Add(btnOK);
            dlg->Controls->Add(btnCancel);
            dlg->AcceptButton = btnOK;
            dlg->CancelButton = btnCancel;

            if (dlg->ShowDialog(this) == System::Windows::Forms::DialogResult::OK) {
                result = (int)nud->Value;
                return true;
            }
            return false;
        }

        // =======================================================
        //  Код — управление списком
        // =======================================================
        void RefreshCodeList() {
            codeListBox->Items->Clear();
            for (int i = 0; i < engine->Program->Count; i++) {
                codeListBox->Items->Add(String::Format("{0:D2}: {1}", i, engine->Program[i]->ToString()));
            }
        }

        void OnMoveUpClick(Object^, EventArgs^) {
            int idx = codeListBox->SelectedIndex;
            if (idx <= 0) return;
            auto tmp = engine->Program[idx];
            engine->Program[idx]     = engine->Program[idx - 1];
            engine->Program[idx - 1] = tmp;
            RefreshCodeList();
            codeListBox->SelectedIndex = idx - 1;
        }

        void OnMoveDownClick(Object^, EventArgs^) {
            int idx = codeListBox->SelectedIndex;
            if (idx < 0 || idx >= engine->Program->Count - 1) return;
            auto tmp = engine->Program[idx];
            engine->Program[idx]     = engine->Program[idx + 1];
            engine->Program[idx + 1] = tmp;
            RefreshCodeList();
            codeListBox->SelectedIndex = idx + 1;
        }

        void OnDeleteClick(Object^, EventArgs^) {
            int idx = codeListBox->SelectedIndex;
            if (idx < 0) return;
            engine->Program->RemoveAt(idx);
            RefreshCodeList();
        }

        void OnClearClick(Object^, EventArgs^) {
            engine->Program->Clear();
            RefreshCodeList();
        }

        // =======================================================
        //  Owner-draw для ListBox (подсветка активной строки)
        // =======================================================
        void OnCodeListDrawItem(Object^, DrawItemEventArgs^ e) {
            if (e->Index < 0) return;
            e->DrawBackground();

            bool isActive = (engine->IsRunning && e->Index == engine->ProgramCounter);
            Color bgColor = isActive ? Color::FromArgb(60, 255, 215, 0) : Theme::CodeNormal;
            Color fgColor = isActive ? Theme::AccentGold : Theme::TextPrimary;

            e->Graphics->FillRectangle(gcnew SolidBrush(bgColor), e->Bounds);

            String^ text = codeListBox->Items[e->Index]->ToString();
            Drawing::Font^ font = gcnew Drawing::Font("Consolas", 11, isActive ? FontStyle::Bold : FontStyle::Regular);
            e->Graphics->DrawString(text, font, gcnew SolidBrush(fgColor),
                                    (float)e->Bounds.X + 4, (float)e->Bounds.Y + 3);

            if (isActive) {
                Pen^ pen = gcnew Pen(Theme::AccentGold, 2);
                e->Graphics->DrawRectangle(pen, e->Bounds.X, e->Bounds.Y,
                                           e->Bounds.Width - 1, e->Bounds.Height - 1);
            }
        }

        // =======================================================
        //  Управление (Play / Step / Stop / Reset)
        // =======================================================
        void OnPlayClick(Object^, EventArgs^) {
            if (engine->Program->Count == 0) {
                MessageBox::Show(L"Добавьте команды в программу!", L"Ошибка",
                                 MessageBoxButtons::OK, MessageBoxIcon::Warning);
                return;
            }
            if (!engine->IsRunning) {
                engine->LoadLevel(currentLevel);
                engine->IsRunning = true;
            }
            autoRunning = true;
            int speed = trackSpeed->Value;
            execTimer->Interval = Math::Max(50, 600 - speed * 55);
            animTimer->Start();
            execTimer->Start();
            UpdateStatus(L"Выполняется...");
        }

        void OnStepClick(Object^, EventArgs^) {
            if (engine->Program->Count == 0) return;
            if (!engine->IsRunning) {
                engine->LoadLevel(currentLevel);
                engine->IsRunning = true;
            }
            autoRunning = false;
            execTimer->Stop();
            ExecuteOneStep();
        }

        void OnStopClick(Object^, EventArgs^) {
            autoRunning = false;
            engine->IsRunning = false;
            execTimer->Stop();
            animTimer->Stop();
            UpdateStatus(L"Остановлено");
        }

        void OnResetClick(Object^, EventArgs^) {
            autoRunning = false;
            execTimer->Stop();
            animTimer->Stop();
            engine->LoadLevel(currentLevel);
            animState = AnimState::IDLE;
            workerPos = PointF(380, 310);
            lastFloorIndex = -1;
            RefreshVisualization();
            UpdateStatus(L"Сброшено");
            UpdateHolding();
        }

        void OnBackClick(Object^, EventArgs^) {
            autoRunning = false;
            execTimer->Stop();
            animTimer->Stop();
            this->Close();
        }

        // =======================================================
        //  Выполнение одной команды
        // =======================================================
        void ExecuteOneStep() {
            if (!engine->IsRunning || engine->ProgramCounter >= engine->Program->Count) {
                FinishExecution();
                return;
            }

            Instruction^ instr = engine->Program[engine->ProgramCounter];
            PointF target = GetTargetPosition(instr);
            workerStart = workerPos;
            workerTarget = target;
            animFrame = 0;
            animTotalFrames = Math::Max(5, 15 - trackSpeed->Value);
            animState = AnimState::MOVING;
            animTimer->Start();
        }

        PointF GetTargetPosition(Instruction^ instr) {
            switch (instr->Code) {
            case OpCode::INBOX:
                return PointF(60, 30);
            case OpCode::OUTBOX:
                return PointF(60, 560);
            case OpCode::COPYFROM:
            case OpCode::COPYTO:
            case OpCode::ADD:
            case OpCode::SUB:
                lastFloorIndex = instr->Argument;
                return GetFloorCellCenter(instr->Argument);
            default:
                return workerPos;
            }
        }

        PointF GetFloorCellCenter(int index) {
            if (index < 0 || index >= engine->FloorSize)
                return PointF(380, 310);
            int col = index % GRID_COLS;
            int row = index / GRID_COLS;
            float x = GRID_X + col * (CELL_SIZE + CELL_GAP) + CELL_SIZE / 2.0f;
            float y = GRID_Y + row * (CELL_SIZE + CELL_GAP) + CELL_SIZE / 2.0f;
            return PointF(x, y);
        }

        // =======================================================
        //  Таймер анимации
        // =======================================================
        void OnAnimTick(Object^, EventArgs^) {
            if (animState == AnimState::MOVING) {
                animFrame++;
                float t = (float)animFrame / animTotalFrames;
                if (t >= 1.0f) t = 1.0f;
                // Ease-in-out
                float ease = t < 0.5f ? 2 * t * t : 1 - (float)Math::Pow(-2 * t + 2, 2) / 2;
                workerPos = PointF(
                    workerStart.X + (workerTarget.X - workerStart.X) * ease,
                    workerStart.Y + (workerTarget.Y - workerStart.Y) * ease
                );

                if (t >= 1.0f) {
                    workerPos = workerTarget;
                    animState = AnimState::PAUSE;
                    // Execute the actual command
                    int result = engine->Step();
                    RefreshVisualization();
                    if (result != 0) {
                        FinishExecution();
                    }
                    animState = AnimState::IDLE;
                }
                pictureBox->Invalidate();
                codeListBox->Invalidate();
            }
        }

        void OnExecTick(Object^, EventArgs^) {
            if (!autoRunning) {
                execTimer->Stop();
                return;
            }
            if (animState != AnimState::IDLE) return;  // wait for animation
            int speed = trackSpeed->Value;
            execTimer->Interval = Math::Max(50, 600 - speed * 55);
            ExecuteOneStep();
        }

        // =======================================================
        //  Завершение выполнения
        // =======================================================
        void FinishExecution() {
            autoRunning = false;
            engine->IsRunning = false;
            execTimer->Stop();
            animTimer->Stop();

            if (engine->HasError) {
                UpdateStatus(String::Format(L"ОШИБКА: {0}", engine->ErrorMessage));
                MessageBox::Show(engine->ErrorMessage, L"Ошибка выполнения",
                                 MessageBoxButtons::OK, MessageBoxIcon::Error);
                return;
            }

            if (engine->CheckSolution()) {
                UpdateStatus(L"РЕШЕНИЕ ВЕРНОЕ!");
                String^ msg = String::Format(
                    L"Уровень пройден!\n\n"
                    L"Шагов: {0}  (цель: {1})\n"
                    L"Команд: {2}  (цель: {3})",
                    engine->StepCount, currentLevel->GoalSteps,
                    engine->Program->Count, currentLevel->GoalInstructions);
                MessageBox::Show(msg, L"Победа!", MessageBoxButtons::OK, MessageBoxIcon::Information);
            }
            else {
                UpdateStatus(L"Неправильный результат!");
                String^ expected = "";
                for each (int v in currentLevel->ExpectedOutbox)
                    expected += v.ToString() + " ";
                String^ got = "";
                for each (int v in engine->Outbox)
                    got += v.ToString() + " ";
                String^ msg = String::Format(
                    L"Выход не совпадает с ожиданием.\n\n"
                    L"Ожидалось: {0}\n"
                    L"Получено:  {1}",
                    expected->TrimEnd(), got->TrimEnd());
                MessageBox::Show(msg, L"Неверный результат", MessageBoxButtons::OK, MessageBoxIcon::Warning);
            }
        }

        // =======================================================
        //  Обновление UI
        // =======================================================
        void RefreshVisualization() {
            pictureBox->Invalidate();
            codeListBox->Invalidate();
            UpdateHolding();
        }

        void UpdateStatus(String^ text) {
            lblStatus->Text = text;
        }

        void UpdateHolding() {
            if (engine->HoldingValue.HasValue)
                lblHolding->Text = String::Format(L"В руках: [{0}]", engine->HoldingValue.Value);
            else
                lblHolding->Text = L"В руках: (пусто)";
        }

        // =======================================================
        //  PictureBox — отрисовка
        // =======================================================
        void OnPictureBoxPaint(Object^, PaintEventArgs^ e) {
            Graphics^ g = e->Graphics;
            g->SmoothingMode     = SmoothingMode::AntiAlias;
            g->TextRenderingHint = TextRenderingHint::ClearTypeGridFit;

            int w = pictureBox->Width;
            int h = pictureBox->Height;

            // Background
            g->Clear(Color::FromArgb(13, 17, 23));

            DrawInbox(g, w);
            DrawOutbox(g, w, h);
            DrawFloor(g, w, h);
            DrawWorker(g);
        }

        // ---- INBOX ----
        void DrawInbox(Graphics^ g, int w) {
            Drawing::Font^ lblFont = gcnew Drawing::Font("Consolas", 14, FontStyle::Bold);
            Drawing::Font^ valFont = gcnew Drawing::Font("Consolas", 12, FontStyle::Bold);

            g->DrawString(L"INBOX ▼", lblFont, gcnew SolidBrush(Theme::InboxColor), 10.0f, 5.0f);

            array<int>^ arr = engine->Inbox->ToArray();
            float x = 120;
            for (int i = 0; i < arr->Length; i++) {
                RectangleF rect(x, 5, (float)BOX_SIZE, (float)BOX_SIZE);
                Color fill = (i == 0)
                    ? Color::FromArgb(0, 180, 90)
                    : Color::FromArgb(20, 60, 40);
                g->FillRectangle(gcnew SolidBrush(fill), rect);
                g->DrawRectangle(gcnew Pen(Theme::InboxColor, 1.5f),
                                 rect.X, rect.Y, rect.Width, rect.Height);

                String^ val = arr[i].ToString();
                SizeF sz = g->MeasureString(val, valFont);
                g->DrawString(val, valFont, Brushes::White,
                              rect.X + (rect.Width - sz.Width) / 2,
                              rect.Y + (rect.Height - sz.Height) / 2);
                x += BOX_SIZE + 4;
            }
        }

        // ---- OUTBOX ----
        void DrawOutbox(Graphics^ g, int w, int h) {
            Drawing::Font^ lblFont = gcnew Drawing::Font("Consolas", 14, FontStyle::Bold);
            Drawing::Font^ valFont = gcnew Drawing::Font("Consolas", 12, FontStyle::Bold);

            float baseY = (float)(h - BOX_SIZE - 30);
            g->DrawString(L"OUTBOX ▼", lblFont, gcnew SolidBrush(Theme::OutboxColor), 10.0f, baseY);

            float x = 130;
            for (int i = 0; i < engine->Outbox->Count; i++) {
                RectangleF rect(x, baseY, (float)BOX_SIZE, (float)BOX_SIZE);
                g->FillRectangle(gcnew SolidBrush(Color::FromArgb(120, 50, 25)), rect);
                g->DrawRectangle(gcnew Pen(Theme::OutboxColor, 1.5f),
                                 rect.X, rect.Y, rect.Width, rect.Height);

                String^ val = engine->Outbox[i].ToString();
                SizeF sz = g->MeasureString(val, valFont);
                g->DrawString(val, valFont, Brushes::White,
                              rect.X + (rect.Width - sz.Width) / 2,
                              rect.Y + (rect.Height - sz.Height) / 2);
                x += BOX_SIZE + 4;
            }
        }

        // ---- FLOOR GRID ----
        void DrawFloor(Graphics^ g, int w, int h) {
            Drawing::Font^ idxFont = gcnew Drawing::Font("Consolas", 8);
            Drawing::Font^ valFont = gcnew Drawing::Font("Consolas", 14, FontStyle::Bold);

            // Floor title
            Drawing::Font^ titleFont = gcnew Drawing::Font("Consolas", 12, FontStyle::Bold);
            g->DrawString(L"FLOOR", titleFont, gcnew SolidBrush(Theme::FloorBorder),
                          (float)GRID_X, (float)(GRID_Y - 22));

            for (int i = 0; i < engine->FloorSize; i++) {
                int col = i % GRID_COLS;
                int row = i / GRID_COLS;
                float cx = GRID_X + col * (CELL_SIZE + CELL_GAP);
                float cy = GRID_Y + row * (CELL_SIZE + CELL_GAP);

                RectangleF cellRect(cx, cy, (float)CELL_SIZE, (float)CELL_SIZE);

                bool isActive = (i == lastFloorIndex && animState != AnimState::IDLE);
                Color borderColor = isActive ? Theme::FloorActive : Theme::FloorBorder;
                float borderWidth = isActive ? 2.5f : 1.0f;

                // Cell background
                Color cellBg = engine->FloorUsed[i]
                    ? Color::FromArgb(30, 50, 75)
                    : Theme::FloorCell;
                g->FillRectangle(gcnew SolidBrush(cellBg), cellRect);
                g->DrawRectangle(gcnew Pen(borderColor, borderWidth),
                                 cellRect.X, cellRect.Y, cellRect.Width, cellRect.Height);

                // Index number (top-left)
                g->DrawString(i.ToString(), idxFont, gcnew SolidBrush(Theme::TextMuted),
                              cx + 3, cy + 2);

                // Value (center)
                if (engine->FloorUsed[i]) {
                    String^ val = engine->Floor[i].ToString();
                    SizeF sz = g->MeasureString(val, valFont);
                    g->DrawString(val, valFont, Brushes::White,
                                  cx + (CELL_SIZE - sz.Width) / 2,
                                  cy + (CELL_SIZE - sz.Height) / 2 + 4);
                }
            }
        }

        // ---- WORKER ----
        void DrawWorker(Graphics^ g) {
            float wx = workerPos.X - WORKER_SIZE / 2.0f;
            float wy = workerPos.Y - WORKER_SIZE / 2.0f;

            Color workerColor = engine->HoldingValue.HasValue
                ? Theme::WorkerFull
                : Theme::WorkerEmpty;

            // Glow
            if (engine->HoldingValue.HasValue) {
                for (int i = 3; i >= 1; i--) {
                    float r = WORKER_SIZE / 2.0f + i * 4;
                    g->FillEllipse(
                        gcnew SolidBrush(Color::FromArgb(20 * i, workerColor)),
                        workerPos.X - r, workerPos.Y - r, r * 2, r * 2);
                }
            }

            // Circle
            g->FillEllipse(gcnew SolidBrush(workerColor),
                           wx, wy, (float)WORKER_SIZE, (float)WORKER_SIZE);
            g->DrawEllipse(gcnew Pen(Color::White, 2),
                           wx, wy, (float)WORKER_SIZE, (float)WORKER_SIZE);

            // Holding value
            if (engine->HoldingValue.HasValue) {
                Drawing::Font^ font = gcnew Drawing::Font("Consolas", 11, FontStyle::Bold);
                String^ val = engine->HoldingValue.Value.ToString();
                SizeF sz = g->MeasureString(val, font);
                g->DrawString(val, font, Brushes::White,
                              workerPos.X - sz.Width / 2,
                              workerPos.Y - sz.Height / 2);
            }

            // Label under worker
            Drawing::Font^ lblFont = gcnew Drawing::Font("Segoe UI", 8);
            String^ label = engine->HoldingValue.HasValue
                ? String::Format(L"[{0}]", engine->HoldingValue.Value)
                : L"(пусто)";
            SizeF lsz = g->MeasureString(label, lblFont);
            g->DrawString(label, lblFont, gcnew SolidBrush(Theme::TextSecondary),
                          workerPos.X - lsz.Width / 2,
                          workerPos.Y + WORKER_SIZE / 2.0f + 4);
        }
    };
}
