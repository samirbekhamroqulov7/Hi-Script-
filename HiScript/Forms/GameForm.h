#pragma once
//
// GameForm.h
// =====================================================================
// HRM Clone — Main game window (managed C++/CLI). Glues the unmanaged
// HRM::Engine to the GDI+ render panel (GameRenderPanel.h) and a
// drag-and-droppable program editor.
//
// Major UI areas:
//   - Top toolbar: level selector, Run / Step / Pause / Reset / Hint,
//     speed slider.
//   - Center: GameRenderPanel — animated worker, floor, inbox, outbox.
//   - Right column: owner-drawn program ListBox (yellow highlight on
//     the currently-executing line) plus a per-level command palette.
// =====================================================================

#include "../Engine/GameCore.h"
#include "GameRenderPanel.h"
#include "../Theme.h"
#include "../AppIcon.h"

namespace HiScript {

    using namespace System;
    using namespace System::ComponentModel;
    using namespace System::Collections;
    using namespace System::Collections::Generic;
    using namespace System::Windows::Forms;
    using namespace System::Data;
    using namespace System::Drawing;

    public ref class GameForm : public System::Windows::Forms::Form
    {
    public:
        GameForm(void) {
            m_engine = new HRM::Engine();
            m_running = false;
            m_paused  = false;
            m_currentExecLine = -1;
            m_tickCounter = 0;
            m_dragSrcIdx = -1;
            m_dragging   = false;

            InitializeComponent();
            AppIcon::ApplyToForm(this);
            buildLevels();
            loadLevel(0);
        }

    protected:
        ~GameForm() {
            if (components) { delete components; components = nullptr; }
            this->!GameForm();
        }
        !GameForm() {
            if (m_engine) { delete m_engine; m_engine = nullptr; }
            if (m_levels) { delete m_levels; m_levels = nullptr; }
        }

    // ---------------------------------------------------------------
    // Native engine + level cache
    // ---------------------------------------------------------------
    private:
        HRM::Engine*               m_engine;
        // We hide the std::vector behind a plain C++ pointer so the
        // managed metadata of MyForm doesn't have to mention the STL
        // template name (which can confuse some toolchains).
        std::vector<HRM::Level>*   m_levels;
        bool                       m_running;
        bool                       m_paused;
        int                        m_currentExecLine;
        int                        m_tickCounter;

        // Drag-and-drop tracking (so a plain click doesn't start a drag).
        int                        m_dragSrcIdx;
        System::Drawing::Point     m_dragStartPt;
        bool                       m_dragging;

    // ---------------------------------------------------------------
    // Managed UI fields
    // ---------------------------------------------------------------
    private:
        System::ComponentModel::Container^ components;

        Panel^             pnlTop;
        Panel^             pnlRight;
        Panel^             pnlPalette;
        Label^             lblLevel;
        ComboBox^          cmbLevel;
        Button^            btnLoad;
        Button^            btnRun;
        Button^            btnStep;
        Button^            btnPause;
        Button^            btnReset;
        Button^            btnHint;
        Button^            btnBack;
        Label^             lblSpeed;
        TrackBar^          trkSpeed;
        Label^             lblProgramHeader;
        Label^             lblPaletteHeader;
        ListBox^           listProgram;
        GameRenderPanel^   gamePanel;
        Timer^             gameTimer;

#pragma region Designer-style InitializeComponent
        void InitializeComponent(void)
        {
            this->components = gcnew System::ComponentModel::Container();
            this->SuspendLayout();

            // ----- Form
            this->Text = L"HRM Game — " + Theme::AppName;
            this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::None;
            this->WindowState = FormWindowState::Maximized;
            this->BackColor = Theme::Background;
            this->ForeColor = Color::White;
            this->Font = gcnew System::Drawing::Font(L"Segoe UI", 9.0f);
            this->KeyPreview = true;
            this->KeyDown += gcnew KeyEventHandler(this, &GameForm::onFormKeyDown);

            int screenWidth  = Screen::PrimaryScreen->Bounds.Width;
            int screenHeight = Screen::PrimaryScreen->Bounds.Height;

            // ----- Top toolbar
            pnlTop = gcnew Panel();
            pnlTop->Dock = DockStyle::Top;
            pnlTop->Height = 64;
            pnlTop->BackColor = Color::FromArgb(33, 37, 43);

            lblLevel = gcnew Label();
            lblLevel->Text = L"Level:";
            lblLevel->Location = System::Drawing::Point(14, 22);
            lblLevel->AutoSize = true;
            lblLevel->ForeColor = Color::White;

            cmbLevel = gcnew ComboBox();
            cmbLevel->Location = System::Drawing::Point(60, 18);
            cmbLevel->Width = 240;
            cmbLevel->DropDownStyle = ComboBoxStyle::DropDownList;
            cmbLevel->FlatStyle = FlatStyle::Flat;
            cmbLevel->BackColor = Color::FromArgb(50, 54, 62);
            cmbLevel->ForeColor = Color::White;

            btnLoad   = makeFlatButton(L"Load",  Color::FromArgb(0,   123, 255));
            btnLoad->Location = System::Drawing::Point(310, 16);
            btnLoad->Width = 70;
            btnLoad->Click += gcnew EventHandler(this, &GameForm::onLoad);

            btnRun    = makeFlatButton(L"Run",   Color::FromArgb(40, 167, 69));
            btnRun->Location = System::Drawing::Point(400, 16);
            btnRun->Width = 70;
            btnRun->Click += gcnew EventHandler(this, &GameForm::onRun);

            btnStep   = makeFlatButton(L"Step",  Color::FromArgb(108, 117, 125));
            btnStep->Location = System::Drawing::Point(480, 16);
            btnStep->Width = 70;
            btnStep->Click += gcnew EventHandler(this, &GameForm::onStep);

            btnPause  = makeFlatButton(L"Pause", Color::FromArgb(255, 193, 7));
            btnPause->Location = System::Drawing::Point(560, 16);
            btnPause->Width = 70;
            btnPause->ForeColor = Color::Black;
            btnPause->Click += gcnew EventHandler(this, &GameForm::onPause);

            btnReset  = makeFlatButton(L"Reset", Color::FromArgb(220, 53, 69));
            btnReset->Location = System::Drawing::Point(640, 16);
            btnReset->Width = 70;
            btnReset->Click += gcnew EventHandler(this, &GameForm::onReset);

            btnHint   = makeFlatButton(L"Hint",  Color::FromArgb(155, 89, 182));
            btnHint->Location = System::Drawing::Point(720, 16);
            btnHint->Width = 70;
            btnHint->Click += gcnew EventHandler(this, &GameForm::onHint);

            btnBack   = makeFlatButton(L"← Назад", Theme::Panel);
            btnBack->Location = System::Drawing::Point(screenWidth - 150, 16);
            btnBack->Width = 130;
            btnBack->ForeColor = Theme::TextPrimary;
            btnBack->Click += gcnew EventHandler(this, &GameForm::onBack);

            lblSpeed = gcnew Label();
            lblSpeed->Text = L"Speed:";
            lblSpeed->Location = System::Drawing::Point(820, 22);
            lblSpeed->AutoSize = true;
            lblSpeed->ForeColor = Color::White;

            trkSpeed = gcnew TrackBar();
            trkSpeed->Location = System::Drawing::Point(870, 12);
            trkSpeed->Width = 220;
            trkSpeed->Minimum = 1;
            trkSpeed->Maximum = 10;
            trkSpeed->Value   = 5;
            trkSpeed->TickFrequency = 1;
            trkSpeed->BackColor = pnlTop->BackColor;

            pnlTop->Controls->Add(lblLevel);
            pnlTop->Controls->Add(cmbLevel);
            pnlTop->Controls->Add(btnLoad);
            pnlTop->Controls->Add(btnRun);
            pnlTop->Controls->Add(btnStep);
            pnlTop->Controls->Add(btnPause);
            pnlTop->Controls->Add(btnReset);
            pnlTop->Controls->Add(btnHint);
            pnlTop->Controls->Add(btnBack);
            pnlTop->Controls->Add(lblSpeed);
            pnlTop->Controls->Add(trkSpeed);

            // ----- Right column
            pnlRight = gcnew Panel();
            pnlRight->Dock = DockStyle::Right;
            pnlRight->Width = 360;
            pnlRight->BackColor = Color::FromArgb(33, 37, 43);
            pnlRight->Padding = System::Windows::Forms::Padding(8);

            lblProgramHeader = gcnew Label();
            lblProgramHeader->Text = L"PROGRAM (drag to reorder, Del to remove)";
            lblProgramHeader->Dock = DockStyle::Top;
            lblProgramHeader->Height = 24;
            lblProgramHeader->ForeColor = Color::FromArgb(180, 200, 230);
            lblProgramHeader->TextAlign = ContentAlignment::MiddleLeft;
            lblProgramHeader->Font = gcnew System::Drawing::Font(L"Segoe UI", 9.0f, FontStyle::Bold);

            listProgram = gcnew ListBox();
            listProgram->Dock = DockStyle::Top;
            listProgram->Height = 380;
            listProgram->BackColor = Color::FromArgb(20, 22, 26);
            listProgram->ForeColor = Color::White;
            listProgram->Font = gcnew System::Drawing::Font(L"Consolas", 11.0f);
            listProgram->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
            listProgram->DrawMode = DrawMode::OwnerDrawFixed;
            listProgram->ItemHeight = 26;
            listProgram->IntegralHeight = false;
            listProgram->AllowDrop = true;
            listProgram->DrawItem  += gcnew DrawItemEventHandler(this, &GameForm::onListDrawItem);
            listProgram->MouseDown += gcnew MouseEventHandler(this, &GameForm::onListMouseDown);
            listProgram->MouseMove += gcnew MouseEventHandler(this, &GameForm::onListMouseMove);
            listProgram->MouseUp   += gcnew MouseEventHandler(this, &GameForm::onListMouseUp);
            listProgram->DragOver  += gcnew DragEventHandler(this, &GameForm::onListDragOver);
            listProgram->DragDrop  += gcnew DragEventHandler(this, &GameForm::onListDragDrop);
            listProgram->KeyDown   += gcnew KeyEventHandler(this, &GameForm::onListKeyDown);
            listProgram->DoubleClick += gcnew EventHandler(this, &GameForm::onListDoubleClick);

            lblPaletteHeader = gcnew Label();
            lblPaletteHeader->Text = L"COMMANDS (click to add, double-click line to edit arg)";
            lblPaletteHeader->Dock = DockStyle::Top;
            lblPaletteHeader->Height = 24;
            lblPaletteHeader->ForeColor = Color::FromArgb(180, 200, 230);
            lblPaletteHeader->TextAlign = ContentAlignment::MiddleLeft;
            lblPaletteHeader->Font = gcnew System::Drawing::Font(L"Segoe UI", 9.0f, FontStyle::Bold);

            pnlPalette = gcnew Panel();
            pnlPalette->Dock = DockStyle::Fill;
            pnlPalette->BackColor = pnlRight->BackColor;
            pnlPalette->AutoScroll = true;
            pnlPalette->Padding = System::Windows::Forms::Padding(2);

            // Add in REVERSE so DockStyle::Top stacks correctly:
            //   palette -> palette header -> list -> list header.
            pnlRight->Controls->Add(pnlPalette);
            pnlRight->Controls->Add(lblPaletteHeader);
            pnlRight->Controls->Add(listProgram);
            pnlRight->Controls->Add(lblProgramHeader);

            // ----- Game render panel (Fill)
            gamePanel = gcnew GameRenderPanel();
            gamePanel->Dock = DockStyle::Fill;
            gamePanel->attachEngine(m_engine);

            // ----- Add to form: dock outermost LAST (Top, then Right,
            // then Fill).  Order: pnlGame, pnlRight, pnlTop.
            this->Controls->Add(gamePanel);
            this->Controls->Add(pnlRight);
            this->Controls->Add(pnlTop);

            // ----- Master 60-FPS timer
            gameTimer = gcnew Timer(this->components);
            gameTimer->Interval = 16;
            gameTimer->Tick += gcnew EventHandler(this, &GameForm::onGameTick);
            gameTimer->Start();

            this->ResumeLayout(false);
        }
#pragma endregion

    private:
        Button^ makeFlatButton(String^ text, Color c) {
            Button^ b = gcnew Button();
            b->Text = text;
            b->FlatStyle = FlatStyle::Flat;
            b->BackColor = c;
            b->ForeColor = Color::White;
            b->Font = gcnew System::Drawing::Font(L"Segoe UI", 9.0f, FontStyle::Bold);
            b->Height = 30;
            b->FlatAppearance->BorderSize = 0;
            b->Cursor = Cursors::Hand;
            return b;
        }

    // ---------------------------------------------------------------
    // Level loading / palette construction
    // ---------------------------------------------------------------
    private:
        void buildLevels() {
            m_levels = new std::vector<HRM::Level>(HRM::LevelManager::getAllLevels());
            cmbLevel->Items->Clear();
            for (size_t i = 0; i < m_levels->size(); ++i) {
                String^ s = gcnew String((*m_levels)[i].name.c_str());
                cmbLevel->Items->Add(s);
            }
            if (cmbLevel->Items->Count > 0) cmbLevel->SelectedIndex = 0;
        }

        void loadLevel(int idx) {
            if (idx < 0 || idx >= (int)m_levels->size()) return;
            m_engine->loadLevel((*m_levels)[idx]);
            listProgram->Items->Clear();
            m_running = false;
            m_paused  = false;
            m_currentExecLine = -1;
            gamePanel->setCurrentLine(-1);
            gamePanel->setWinOverlay(false);
            gamePanel->setFailOverlay(false);
            gamePanel->recenterWorker();
            buildPalette();
            updateButtons();
            this->Invalidate(true);
        }

        void buildPalette() {
            pnlPalette->Controls->Clear();
            int y = 6;
            const std::set<HRM::OpCode>& allowed = m_engine->level().allowedOps;

            // Display order matters for UX -- match a logical grouping.
            HRM::OpCode order[] = {
                HRM::OpCode::INBOX,
                HRM::OpCode::OUTBOX,
                HRM::OpCode::COPYFROM,
                HRM::OpCode::COPYTO,
                HRM::OpCode::ADD,
                HRM::OpCode::SUB,
                HRM::OpCode::BUMP_UP,
                HRM::OpCode::BUMP_DN,
                HRM::OpCode::JUMP,
                HRM::OpCode::JUMP_IF_ZERO,
                HRM::OpCode::JUMP_IF_NEGATIVE
            };

            for (int i = 0; i < (int)(sizeof(order) / sizeof(order[0])); ++i) {
                HRM::OpCode op = order[i];
                if (allowed.find(op) == allowed.end()) continue;
                addPaletteRow(op, y);
                y += 36;
            }
        }

        void addPaletteRow(HRM::OpCode op, int y) {
            String^ label = gcnew String(HRM::Instruction::opName(op));
            Button^ b = makeFlatButton(label, paletteColor(op));
            b->Location = System::Drawing::Point(8, y);
            b->Width = 168;
            b->Height = 30;
            b->TextAlign = ContentAlignment::MiddleLeft;
            b->Padding = System::Windows::Forms::Padding(8, 0, 0, 0);
            b->Tag = (int)op;
            b->Click += gcnew EventHandler(this, &GameForm::onPaletteClick);
            pnlPalette->Controls->Add(b);

            if (HRM::Instruction::needsArg(op)) {
                NumericUpDown^ n = gcnew NumericUpDown();
                n->Location = System::Drawing::Point(186, y);
                n->Width = 90;
                n->Height = 30;
                n->Minimum = 0;
                n->Maximum = 999;
                n->Value   = 0;
                n->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
                n->BackColor = Color::FromArgb(50, 54, 62);
                n->ForeColor = Color::White;
                n->Font = gcnew System::Drawing::Font(L"Consolas", 11.0f);
                n->Tag = (int)op;
                n->Name = String::Format(L"arg_{0}", (int)op);
                pnlPalette->Controls->Add(n);
            }
        }

        Color paletteColor(HRM::OpCode op) {
            switch (op) {
            case HRM::OpCode::INBOX:            return Color::FromArgb(0, 150, 200);
            case HRM::OpCode::OUTBOX:           return Color::FromArgb(0, 150, 200);
            case HRM::OpCode::COPYFROM:         return Color::FromArgb(80, 80, 200);
            case HRM::OpCode::COPYTO:           return Color::FromArgb(80, 80, 200);
            case HRM::OpCode::ADD:              return Color::FromArgb(0, 140, 80);
            case HRM::OpCode::SUB:              return Color::FromArgb(0, 140, 80);
            case HRM::OpCode::BUMP_UP:          return Color::FromArgb(20, 110, 110);
            case HRM::OpCode::BUMP_DN:          return Color::FromArgb(20, 110, 110);
            case HRM::OpCode::JUMP:             return Color::FromArgb(180, 90, 30);
            case HRM::OpCode::JUMP_IF_ZERO:     return Color::FromArgb(180, 90, 30);
            case HRM::OpCode::JUMP_IF_NEGATIVE: return Color::FromArgb(180, 90, 30);
            default:                            return Color::Gray;
            }
        }

    // ---------------------------------------------------------------
    // Toolbar handlers
    // ---------------------------------------------------------------
    private:
        void onLoad(Object^ /*s*/, EventArgs^ /*e*/) {
            int idx = cmbLevel->SelectedIndex;
            if (idx < 0) idx = 0;
            loadLevel(idx);
        }

        void onRun(Object^ /*s*/, EventArgs^ /*e*/) {
            // Compile listProgram into engine.program
            std::vector<HRM::Instruction> prog;
            if (!compileProgram(prog)) return;
            m_engine->setProgram(prog);
            m_currentExecLine = 0;
            gamePanel->setCurrentLine(0);
            gamePanel->setWinOverlay(false);
            gamePanel->setFailOverlay(false);
            gamePanel->recenterWorker();
            m_running = true;
            m_paused  = false;
            m_tickCounter = 0;
            updateButtons();
        }

        void onStep(Object^ /*s*/, EventArgs^ /*e*/) {
            // If program not yet running, compile.
            if (m_engine->state() == HRM::State::Idle) {
                std::vector<HRM::Instruction> prog;
                if (!compileProgram(prog)) return;
                m_engine->setProgram(prog);
                m_currentExecLine = 0;
            }
            m_running = false;
            m_paused  = true;
            doSingleStep();
            updateButtons();
        }

        void onPause(Object^ /*s*/, EventArgs^ /*e*/) {
            if (m_running) {
                m_running = false;
                m_paused  = true;
            } else if (m_paused) {
                m_running = true;
                m_paused  = false;
            }
            updateButtons();
        }

        void onReset(Object^ /*s*/, EventArgs^ /*e*/) {
            m_engine->reset();
            m_running = false;
            m_paused  = false;
            m_currentExecLine = -1;
            gamePanel->setCurrentLine(-1);
            gamePanel->setWinOverlay(false);
            gamePanel->setFailOverlay(false);
            gamePanel->recenterWorker();
            updateButtons();
            this->Invalidate(true);
        }

        void onHint(Object^ /*s*/, EventArgs^ /*e*/) {
            String^ desc = gcnew String(m_engine->level().description.c_str());
            String^ hint = gcnew String(m_engine->level().hint.c_str());
            String^ name = gcnew String(m_engine->level().name.c_str());
            MessageBox::Show(this,
                             String::Format(L"{0}\r\n\r\nHint:\r\n{1}", desc, hint),
                             name,
                             MessageBoxButtons::OK, MessageBoxIcon::Information);
        }

        void onBack(Object^ /*s*/, EventArgs^ /*e*/) {
            this->Close();
        }

        void onFormKeyDown(Object^ /*s*/, KeyEventArgs^ e) {
            if (e->Control && e->KeyCode == Keys::R) onReset(nullptr, nullptr);
            else if (e->KeyCode == Keys::F5)         onRun(nullptr,   nullptr);
            else if (e->KeyCode == Keys::F10)        onStep(nullptr,  nullptr);
            else if (e->KeyCode == Keys::F1)         onHint(nullptr,  nullptr);
        }

    // ---------------------------------------------------------------
    // Palette handlers
    // ---------------------------------------------------------------
    private:
        void onPaletteClick(Object^ s, EventArgs^ /*e*/) {
            Button^ b = (Button^)s;
            HRM::OpCode op = (HRM::OpCode)(int)b->Tag;
            int arg = -1;
            if (HRM::Instruction::needsArg(op)) {
                String^ argName = String::Format(L"arg_{0}", (int)op);
                cli::array<Control^>^ ctls = pnlPalette->Controls->Find(argName, false);
                if (ctls->Length > 0) {
                    NumericUpDown^ n = (NumericUpDown^)ctls[0];
                    arg = (int)n->Value;
                }
                if (arg < 0) arg = 0;
            }
            HRM::Instruction ins(op, arg);
            String^ s2 = gcnew String(ins.toString().c_str());
            int insertAt = listProgram->SelectedIndex;
            if (insertAt < 0 || insertAt >= listProgram->Items->Count - 1) {
                listProgram->Items->Add(s2);
                listProgram->SelectedIndex = listProgram->Items->Count - 1;
            } else {
                listProgram->Items->Insert(insertAt + 1, s2);
                listProgram->SelectedIndex = insertAt + 1;
                fixJumpTargetsAfterInsert(insertAt + 1);
            }
            listProgram->Invalidate();
        }

    // ---------------------------------------------------------------
    // List drag/drop/edit
    // ---------------------------------------------------------------
    private:
        void onListDrawItem(Object^ /*s*/, DrawItemEventArgs^ e) {
            if (e->Index < 0 || e->Index >= listProgram->Items->Count) return;

            bool isCurrent = (e->Index == m_currentExecLine);
            bool isSelected = ((e->State & DrawItemState::Selected) == DrawItemState::Selected);

            Color bg = Color::FromArgb(20, 22, 26);
            Color fg = Color::White;
            if (isCurrent) {
                bg = Color::FromArgb(255, 235, 59);   // bright yellow
                fg = Color::Black;
            } else if (isSelected) {
                bg = Color::FromArgb(60, 82, 140);
                fg = Color::White;
            }
            e->Graphics->FillRectangle(gcnew SolidBrush(bg), e->Bounds);

            String^ line = listProgram->Items[e->Index]->ToString();
            String^ num  = String::Format(L"{0:D2}:  ", e->Index);

            Drawing::Font^ f = listProgram->Font;
            Color numColor = isCurrent ? Color::FromArgb(80, 80, 80)
                                       : Color::FromArgb(160, 160, 160);
            e->Graphics->DrawString(num, f, gcnew SolidBrush(numColor),
                                    (float)(e->Bounds.X + 4),
                                    (float)(e->Bounds.Y + 4));
            e->Graphics->DrawString(line, f, gcnew SolidBrush(fg),
                                    (float)(e->Bounds.X + 44),
                                    (float)(e->Bounds.Y + 4));
        }

        // We don't start the drag in MouseDown -- otherwise DoDragDrop
        // would block the message pump and break double-click detection
        // and selection.  Instead we wait for the user to move the mouse
        // a few pixels with the button still held.
        void onListMouseDown(Object^ /*s*/, MouseEventArgs^ e) {
            if (e->Button != System::Windows::Forms::MouseButtons::Left) {
                m_dragSrcIdx = -1;
                return;
            }
            int idx = listProgram->IndexFromPoint(e->Location);
            m_dragSrcIdx  = idx;
            m_dragStartPt = e->Location;
            m_dragging    = false;
            if (idx >= 0) listProgram->SelectedIndex = idx;
        }

        void onListMouseMove(Object^ /*s*/, MouseEventArgs^ e) {
            if (m_dragSrcIdx < 0) return;
            if (m_dragging)       return;
            if (e->Button != System::Windows::Forms::MouseButtons::Left) return;
            int dx = e->X - m_dragStartPt.X;
            int dy = e->Y - m_dragStartPt.Y;
            if (dx < 0) dx = -dx;
            if (dy < 0) dy = -dy;
            if (dx > 4 || dy > 4) {
                m_dragging = true;
                int src = m_dragSrcIdx;
                m_dragSrcIdx = -1;
                listProgram->DoDragDrop(src, DragDropEffects::Move);
                m_dragging = false;
            }
        }

        void onListMouseUp(Object^ /*s*/, MouseEventArgs^ /*e*/) {
            m_dragSrcIdx = -1;
            m_dragging   = false;
        }

        void onListDragOver(Object^ /*s*/, DragEventArgs^ e) {
            e->Effect = DragDropEffects::Move;
        }

        void onListDragDrop(Object^ /*s*/, DragEventArgs^ e) {
            if (!e->Data->GetDataPresent(int::typeid)) return;
            int srcIdx = (int)e->Data->GetData(int::typeid);

            Point pt = listProgram->PointToClient(Point(e->X, e->Y));
            int dropIdx = listProgram->IndexFromPoint(pt);
            if (dropIdx < 0) dropIdx = listProgram->Items->Count - 1;
            if (dropIdx < 0 || srcIdx == dropIdx) return;

            Object^ item = listProgram->Items[srcIdx];
            listProgram->Items->RemoveAt(srcIdx);
            listProgram->Items->Insert(dropIdx, item);
            listProgram->SelectedIndex = dropIdx;
            fixJumpTargetsAfterMove(srcIdx, dropIdx);
            listProgram->Invalidate();
        }

        void onListKeyDown(Object^ /*s*/, KeyEventArgs^ e) {
            if (e->KeyCode == Keys::Delete &&
                listProgram->SelectedIndex >= 0)
            {
                int idx = listProgram->SelectedIndex;
                listProgram->Items->RemoveAt(idx);
                fixJumpTargetsAfterDelete(idx);
                if (idx < listProgram->Items->Count) {
                    listProgram->SelectedIndex = idx;
                } else if (listProgram->Items->Count > 0) {
                    listProgram->SelectedIndex = listProgram->Items->Count - 1;
                }
                listProgram->Invalidate();
                e->Handled = true;
            }
        }

        void onListDoubleClick(Object^ /*s*/, EventArgs^ /*e*/) {
            int idx = listProgram->SelectedIndex;
            if (idx < 0) return;
            String^ raw = listProgram->Items[idx]->ToString();
            HRM::Instruction ins = parseLine(raw);
            if (!HRM::Instruction::needsArg(ins.op)) return;
            String^ in = promptForInt(L"Edit argument", L"New argument value:", ins.arg);
            if (in == nullptr) return;
            int v = 0;
            if (!Int32::TryParse(in, v)) return;
            ins.arg = v;
            listProgram->Items[idx] = gcnew String(ins.toString().c_str());
            listProgram->Invalidate();
        }

    // ---------------------------------------------------------------
    // Jump-target maintenance after edits
    // ---------------------------------------------------------------
    private:
        void fixJumpTargetsAfterMove(int src, int dst) {
            for (int i = 0; i < listProgram->Items->Count; ++i) {
                String^ raw = listProgram->Items[i]->ToString();
                HRM::Instruction ins = parseLine(raw);
                if (!HRM::Instruction::argIsJumpTarget(ins.op)) continue;
                int t = ins.arg;
                int newT = t;
                if (t == src) newT = dst;
                else if (src < dst) {
                    if (t > src && t <= dst) newT = t - 1;
                } else /* src > dst */ {
                    if (t >= dst && t < src) newT = t + 1;
                }
                if (newT != t) {
                    ins.arg = newT;
                    listProgram->Items[i] = gcnew String(ins.toString().c_str());
                }
            }
        }

        void fixJumpTargetsAfterDelete(int idx) {
            for (int i = 0; i < listProgram->Items->Count; ++i) {
                String^ raw = listProgram->Items[i]->ToString();
                HRM::Instruction ins = parseLine(raw);
                if (!HRM::Instruction::argIsJumpTarget(ins.op)) continue;
                int t = ins.arg;
                if (t == idx) ins.arg = -1;        // dangling
                else if (t > idx) ins.arg = t - 1;
                if (ins.arg != t) {
                    listProgram->Items[i] = gcnew String(ins.toString().c_str());
                }
            }
        }

        void fixJumpTargetsAfterInsert(int idx) {
            for (int i = 0; i < listProgram->Items->Count; ++i) {
                if (i == idx) continue;
                String^ raw = listProgram->Items[i]->ToString();
                HRM::Instruction ins = parseLine(raw);
                if (!HRM::Instruction::argIsJumpTarget(ins.op)) continue;
                int t = ins.arg;
                if (t >= idx) {
                    ins.arg = t + 1;
                    listProgram->Items[i] = gcnew String(ins.toString().c_str());
                }
            }
        }

    // ---------------------------------------------------------------
    // Compile listProgram into a vector<Instruction> for the engine
    // ---------------------------------------------------------------
    private:
        bool compileProgram(std::vector<HRM::Instruction>& outProg) {
            outProg.clear();
            for (int i = 0; i < listProgram->Items->Count; ++i) {
                String^ raw = listProgram->Items[i]->ToString();
                HRM::Instruction ins = parseLine(raw);
                if (HRM::Instruction::needsArg(ins.op) && ins.arg < 0) {
                    MessageBox::Show(this,
                        String::Format(L"Line {0} has an invalid argument: {1}", i, raw),
                        L"Compile error",
                        MessageBoxButtons::OK, MessageBoxIcon::Error);
                    return false;
                }
                outProg.push_back(ins);
            }
            if (outProg.empty()) {
                MessageBox::Show(this,
                    "Program is empty. Add at least one command.",
                    "Compile error",
                    MessageBoxButtons::OK, MessageBoxIcon::Error);
                return false;
            }
            return true;
        }

        HRM::Instruction parseLine(String^ raw) {
            HRM::Instruction ins;
            if (raw == nullptr) return ins;
            cli::array<String^>^ parts = raw->Trim()->Split(' ');
            if (parts->Length == 0) return ins;
            String^ op = parts[0]->ToUpperInvariant();
            int arg = -1;
            if (parts->Length >= 2) Int32::TryParse(parts[1], arg);
            HRM::OpCode c = HRM::OpCode::NOP;
            if      (op == "INBOX")            c = HRM::OpCode::INBOX;
            else if (op == "OUTBOX")           c = HRM::OpCode::OUTBOX;
            else if (op == "COPYFROM")         c = HRM::OpCode::COPYFROM;
            else if (op == "COPYTO")           c = HRM::OpCode::COPYTO;
            else if (op == "ADD")              c = HRM::OpCode::ADD;
            else if (op == "SUB")              c = HRM::OpCode::SUB;
            else if (op == "BUMP+")            c = HRM::OpCode::BUMP_UP;
            else if (op == "BUMP-")            c = HRM::OpCode::BUMP_DN;
            else if (op == "JUMP")             c = HRM::OpCode::JUMP;
            else if (op == "JUMP_IF_ZERO")     c = HRM::OpCode::JUMP_IF_ZERO;
            else if (op == "JUMP_IF_NEGATIVE") c = HRM::OpCode::JUMP_IF_NEGATIVE;
            ins.op = c;
            ins.arg = arg;
            return ins;
        }

    // ---------------------------------------------------------------
    // Tick — animation + auto-step driver
    // ---------------------------------------------------------------
    private:
        void onGameTick(Object^ /*s*/, EventArgs^ /*e*/) {
            gamePanel->tick();

            if (!m_running) return;
            if (m_engine->state() == HRM::State::Won ||
                m_engine->state() == HRM::State::Error ||
                m_engine->state() == HRM::State::Halted)
            {
                m_running = false;
                showResultOverlay();
                updateButtons();
                return;
            }

            if (!gamePanel->isWorkerStill()) return;

            // Step at a rate determined by the speed slider.
            m_tickCounter++;
            int target = stepIntervalTicks();
            if (m_tickCounter < target) return;
            m_tickCounter = 0;
            doSingleStep();
        }

        int stepIntervalTicks() {
            // Convert slider value (1..10) to ticks-of-16ms.
            // 1 -> ~600ms (38 ticks), 10 -> ~60ms (4 ticks).
            int v = trkSpeed->Value;
            int ms = 660 - v * 60;
            int t  = ms / 16;
            if (t < 2) t = 2;
            return t;
        }

        void doSingleStep() {
            if (m_engine->state() == HRM::State::Won ||
                m_engine->state() == HRM::State::Error ||
                m_engine->state() == HRM::State::Halted)
            {
                showResultOverlay();
                return;
            }

            // Highlight the line that's *about to execute* (current PC
            // before the step). After step() advances, the worker walks
            // to visualise this line's effect; the highlight stays on the
            // executed line until the next step.
            int execLine = m_engine->pc();
            bool stepped = m_engine->step();

            if (stepped) {
                m_currentExecLine = execLine;
                if (m_engine->lastMoveTarget() != HRM::Target::None) {
                    gamePanel->moveTo(m_engine->lastMoveTarget(),
                                      m_engine->lastMoveCell());
                }
            }
            gamePanel->setCurrentLine(m_currentExecLine);
            listProgram->Invalidate();

            if (m_engine->state() == HRM::State::Won ||
                m_engine->state() == HRM::State::Error ||
                m_engine->state() == HRM::State::Halted)
            {
                m_running = false;
                showResultOverlay();
                updateButtons();
            }
        }

        void showResultOverlay() {
            if (m_engine->state() == HRM::State::Won) {
                gamePanel->setWinOverlay(true);
                gamePanel->setFailOverlay(false);
            } else if (m_engine->state() == HRM::State::Error) {
                gamePanel->setWinOverlay(false);
                gamePanel->setFailOverlay(true);
            } else {
                // Halted but not won -> failure (output mismatch)
                if (!sameAsExpected()) {
                    gamePanel->setWinOverlay(false);
                    gamePanel->setFailOverlay(true);
                }
            }
        }

        bool sameAsExpected() {
            const std::vector<HRM::Value>& a = m_engine->outbox();
            const std::vector<HRM::Value>& b = m_engine->level().expectedOutbox;
            if (a.size() != b.size()) return false;
            for (size_t i = 0; i < a.size(); ++i)
                if (!a[i].equals(b[i])) return false;
            return true;
        }

        void updateButtons() {
            btnRun->Enabled   = !m_running;
            btnPause->Enabled =  m_running || m_paused;
            // Step is always available unless terminal state.
            btnStep->Enabled =
                (m_engine->state() != HRM::State::Won) &&
                (m_engine->state() != HRM::State::Error);
        }

    // ---------------------------------------------------------------
    // Tiny modal input dialog (we don't link Microsoft.VisualBasic).
    // ---------------------------------------------------------------
    private:
        String^ promptForInt(String^ caption, String^ msg, int initial) {
            Form^ dlg = gcnew Form();
            dlg->StartPosition = FormStartPosition::CenterParent;
            dlg->Text = caption;
            dlg->Width = 320;
            dlg->Height = 160;
            dlg->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
            dlg->MinimizeBox = false;
            dlg->MaximizeBox = false;
            dlg->BackColor = Color::FromArgb(33, 37, 43);
            dlg->ForeColor = Color::White;

            Label^ lbl = gcnew Label();
            lbl->Text = msg;
            lbl->Location = System::Drawing::Point(12, 16);
            lbl->AutoSize = true;
            lbl->ForeColor = Color::White;

            TextBox^ tb = gcnew TextBox();
            tb->Location = System::Drawing::Point(12, 44);
            tb->Width = 280;
            tb->Text = initial.ToString();
            tb->BackColor = Color::FromArgb(50, 54, 62);
            tb->ForeColor = Color::White;
            tb->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;

            Button^ ok = gcnew Button();
            ok->Text = L"OK";
            ok->Location = System::Drawing::Point(140, 80);
            ok->Width = 70;
            ok->DialogResult = System::Windows::Forms::DialogResult::OK;
            ok->BackColor = Color::FromArgb(40, 167, 69);
            ok->ForeColor = Color::White;
            ok->FlatStyle = FlatStyle::Flat;

            Button^ cancel = gcnew Button();
            cancel->Text = L"Cancel";
            cancel->Location = System::Drawing::Point(220, 80);
            cancel->Width = 70;
            cancel->DialogResult = System::Windows::Forms::DialogResult::Cancel;
            cancel->BackColor = Color::FromArgb(108, 117, 125);
            cancel->ForeColor = Color::White;
            cancel->FlatStyle = FlatStyle::Flat;

            dlg->Controls->Add(lbl);
            dlg->Controls->Add(tb);
            dlg->Controls->Add(ok);
            dlg->Controls->Add(cancel);
            dlg->AcceptButton = ok;
            dlg->CancelButton = cancel;

            System::Windows::Forms::DialogResult r = dlg->ShowDialog(this);
            String^ result = nullptr;
            if (r == System::Windows::Forms::DialogResult::OK) result = tb->Text;
            delete dlg;
            return result;
        }
    };

} // namespace HiScript
