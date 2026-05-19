#pragma once
// =============================================================
// Hi Script! — Human Resource Machine inspired logic puzzle.
// Оригинальная реализация виртуальной машины и WinForms UI:
// Inbox / Outbox / Floor memory / Worker register / Instruction Set.
// =============================================================

#include <queue>
#include <vector>
#include <stdexcept>

#include "../Data/PlayerProgress.h"
#include "../Theme.h"
#include "../Services/SoundService.h"
#include "../Localization/LocalizationManager.h"

namespace HiScript {

    using namespace System;
    using namespace System::Collections::Generic;
    using namespace System::Drawing;
    using namespace System::Drawing::Drawing2D;
    using namespace System::Windows::Forms;

    enum class HRMOp {
        INBOX,
        OUTBOX,
        COPYFROM,
        COPYTO,
        ADD,
        SUB,
        JUMP,
        JUMP_IF_ZERO,
        JUMP_IF_NEGATIVE
    };

    struct HRMInstruction {
        HRMOp Op;
        int Arg;
        bool HasArg;

        HRMInstruction() : Op(HRMOp::INBOX), Arg(0), HasArg(false) {}
        HRMInstruction(HRMOp op, int arg, bool hasArg) : Op(op), Arg(arg), HasArg(hasArg) {}
    };

    class HRMEngine {
    public:
        std::queue<int> Inbox;
        std::vector<int> Outbox;
        std::vector<int> ExpectedOutbox;
        std::vector<int> Floor;
        std::vector<bool> FloorHasValue;
        std::vector<HRMInstruction> Program;

        bool HasHolding;
        int HoldingValue;
        int ProgramCounter;
        int LastTarget;
        bool Halted;

        HRMEngine() {
            Floor.resize(25, 0);
            FloorHasValue.resize(25, false);
            ResetRuntime();
        }

        void LoadPuzzle(const std::vector<int>& values) {
            while (!Inbox.empty()) Inbox.pop();
            Outbox.clear();
            ExpectedOutbox.clear();
            for (int v : values) {
                Inbox.push(v);
                ExpectedOutbox.push_back(v);
            }
            for (int i = 0; i < 25; i++) {
                Floor[i] = 0;
                FloorHasValue[i] = false;
            }
            ResetRuntime();
        }

        void ResetRuntime() {
            Outbox.clear();
            HasHolding = false;
            HoldingValue = 0;
            ProgramCounter = 0;
            LastTarget = -1;
            Halted = false;
        }

        std::vector<int> InboxSnapshot() const {
            std::queue<int> copy = Inbox;
            std::vector<int> result;
            while (!copy.empty()) {
                result.push_back(copy.front());
                copy.pop();
            }
            return result;
        }

        void ValidateCell(int index) {
            if (index < 0 || index >= 25) throw std::runtime_error("Floor index is out of range.");
        }

        void ValidateLine(int line) {
            if (line < 0 || line >= (int)Program.size()) throw std::runtime_error("Jump line is out of range.");
        }

        bool IsProgramFinished() const {
            return Halted || ProgramCounter < 0 || ProgramCounter >= (int)Program.size();
        }

        bool IsSolved() const {
            if (!Inbox.empty()) return false;
            if (HasHolding) return false;
            if (Outbox.size() != ExpectedOutbox.size()) return false;
            for (size_t i = 0; i < Outbox.size(); i++) {
                if (Outbox[i] != ExpectedOutbox[i]) return false;
            }
            return true;
        }

        void Step() {
            if (IsProgramFinished()) {
                Halted = true;
                return;
            }

            HRMInstruction ins = Program[ProgramCounter];
            LastTarget = -1;

            switch (ins.Op) {
                case HRMOp::INBOX:
                    if (Inbox.empty()) {
                        Halted = true;
                        return;
                    }
                    HoldingValue = Inbox.front();
                    Inbox.pop();
                    HasHolding = true;
                    LastTarget = -2;
                    ProgramCounter++;
                    break;

                case HRMOp::OUTBOX:
                    if (!HasHolding) throw std::runtime_error("OUTBOX requires a value in worker hands.");
                    Outbox.push_back(HoldingValue);
                    HasHolding = false;
                    LastTarget = -3;
                    ProgramCounter++;
                    break;

                case HRMOp::COPYFROM:
                    ValidateCell(ins.Arg);
                    if (!FloorHasValue[ins.Arg]) throw std::runtime_error("COPYFROM requires a value on the floor tile.");
                    HoldingValue = Floor[ins.Arg];
                    HasHolding = true;
                    LastTarget = ins.Arg;
                    ProgramCounter++;
                    break;

                case HRMOp::COPYTO:
                    ValidateCell(ins.Arg);
                    if (!HasHolding) throw std::runtime_error("COPYTO requires a value in worker hands.");
                    Floor[ins.Arg] = HoldingValue;
                    FloorHasValue[ins.Arg] = true;
                    LastTarget = ins.Arg;
                    ProgramCounter++;
                    break;

                case HRMOp::ADD:
                    ValidateCell(ins.Arg);
                    if (!HasHolding) throw std::runtime_error("ADD requires a value in worker hands.");
                    if (!FloorHasValue[ins.Arg]) throw std::runtime_error("ADD requires a value on the floor tile.");
                    HoldingValue += Floor[ins.Arg];
                    LastTarget = ins.Arg;
                    ProgramCounter++;
                    break;

                case HRMOp::SUB:
                    ValidateCell(ins.Arg);
                    if (!HasHolding) throw std::runtime_error("SUB requires a value in worker hands.");
                    if (!FloorHasValue[ins.Arg]) throw std::runtime_error("SUB requires a value on the floor tile.");
                    HoldingValue -= Floor[ins.Arg];
                    LastTarget = ins.Arg;
                    ProgramCounter++;
                    break;

                case HRMOp::JUMP:
                    ValidateLine(ins.Arg);
                    LastTarget = -4;
                    ProgramCounter = ins.Arg;
                    break;

                case HRMOp::JUMP_IF_ZERO:
                    if (!HasHolding) throw std::runtime_error("JUMP_IF_ZERO requires a value in worker hands.");
                    ValidateLine(ins.Arg);
                    LastTarget = -4;
                    ProgramCounter = HoldingValue == 0 ? ins.Arg : ProgramCounter + 1;
                    break;

                case HRMOp::JUMP_IF_NEGATIVE:
                    if (!HasHolding) throw std::runtime_error("JUMP_IF_NEGATIVE requires a value in worker hands.");
                    ValidateLine(ins.Arg);
                    LastTarget = -4;
                    ProgramCounter = HoldingValue < 0 ? ins.Arg : ProgramCounter + 1;
                    break;
            }
        }
    };

    public ref class HRMGameForm : public System::Windows::Forms::Form {
    public:
        HRMGameForm(PlayerProgress^ pp) {
            _pp = pp;
            _engine = new HRMEngine();
            _rng = gcnew Random(Environment::TickCount);
            InitializeComponent();
            BuildPalette();
            NewPuzzle();
            ApplyTheme();
            LayoutGame();
            UpdateStatus();
        }

    protected:
        ~HRMGameForm() {
            if (_engine != nullptr) {
                delete _engine;
                _engine = nullptr;
            }
            if (components) delete components;
        }

        virtual void OnResize(EventArgs^ e) override {
            Form::OnResize(e);
            LayoutGame();
            Invalidate();
        }

    private:
        PlayerProgress^ _pp;
        HRMEngine* _engine;
        Random^ _rng;
        System::ComponentModel::IContainer^ components;

        Label^ _title;
        Label^ _task;
        FlowLayoutPanel^ _palette;
        ListBox^ _codeList;
        PictureBox^ _canvas;
        Label^ _status;
        TrackBar^ _speed;
        Button^ _btnRun;
        Button^ _btnStep;
        Button^ _btnStop;
        Button^ _btnReset;
        Button^ _btnDelete;
        Button^ _btnBack;
        Timer^ _timer;

        void InitializeComponent() {
            components = gcnew System::ComponentModel::Container();
            _title = gcnew Label();
            _task = gcnew Label();
            _palette = gcnew FlowLayoutPanel();
            _codeList = gcnew ListBox();
            _canvas = gcnew PictureBox();
            _status = gcnew Label();
            _speed = gcnew TrackBar();
            _btnRun = gcnew Button();
            _btnStep = gcnew Button();
            _btnStop = gcnew Button();
            _btnReset = gcnew Button();
            _btnDelete = gcnew Button();
            _btnBack = gcnew Button();
            _timer = gcnew Timer(components);

            SuspendLayout();

            Text = Theme::AppName + " — Human Resource Machine";
            BackColor = Theme::Background;
            DoubleBuffered = true;
            MinimumSize = Drawing::Size(1080, 700);
            WindowState = FormWindowState::Maximized;
            StartPosition = FormStartPosition::CenterScreen;

            _title->Text = L"🏢 Human Resource Machine — логическая машина";
            _title->Font = gcnew Drawing::Font("Segoe UI", 22, FontStyle::Bold);
            _title->AutoSize = false;

            _task->Text = L"Задача: перенеси все значения из INBOX в OUTBOX. Собери программу из команд слева.";
            _task->Font = gcnew Drawing::Font("Segoe UI", 11, FontStyle::Regular);
            _task->AutoSize = false;

            _palette->AutoScroll = true;
            _palette->FlowDirection = FlowDirection::TopDown;
            _palette->WrapContents = false;
            _palette->AllowDrop = false;

            _codeList->Font = gcnew Drawing::Font("Cascadia Code", 11, FontStyle::Bold);
            _codeList->AllowDrop = true;
            _codeList->IntegralHeight = false;
            _codeList->DragEnter += gcnew DragEventHandler(this, &HRMGameForm::OnCodeDragEnter);
            _codeList->DragDrop += gcnew DragEventHandler(this, &HRMGameForm::OnCodeDragDrop);
            _codeList->DoubleClick += gcnew EventHandler(this, &HRMGameForm::OnDeleteLine);

            _canvas->BackColor = Theme::BackgroundAlt;
            _canvas->BorderStyle = BorderStyle::FixedSingle;
            _canvas->Paint += gcnew PaintEventHandler(this, &HRMGameForm::OnCanvasPaint);

            _status->Font = gcnew Drawing::Font("Segoe UI", 11, FontStyle::Bold);
            _status->AutoSize = false;

            _speed->Minimum = 80;
            _speed->Maximum = 1000;
            _speed->TickFrequency = 100;
            _speed->Value = 420;
            _speed->Scroll += gcnew EventHandler(this, &HRMGameForm::OnSpeedChanged);

            _btnRun->Text = L"▶ Запустить";
            _btnStep->Text = L"Шаг";
            _btnStop->Text = L"Стоп";
            _btnReset->Text = L"Новая задача";
            _btnDelete->Text = L"Удалить строку";
            _btnBack->Text = L"Назад";

            _btnRun->Click += gcnew EventHandler(this, &HRMGameForm::OnRun);
            _btnStep->Click += gcnew EventHandler(this, &HRMGameForm::OnStepButton);
            _btnStop->Click += gcnew EventHandler(this, &HRMGameForm::OnStop);
            _btnReset->Click += gcnew EventHandler(this, &HRMGameForm::OnReset);
            _btnDelete->Click += gcnew EventHandler(this, &HRMGameForm::OnDeleteLine);
            _btnBack->Click += gcnew EventHandler(this, &HRMGameForm::OnBack);

            _timer->Interval = _speed->Value;
            _timer->Tick += gcnew EventHandler(this, &HRMGameForm::OnTimerTick);

            Controls->Add(_title);
            Controls->Add(_task);
            Controls->Add(_palette);
            Controls->Add(_codeList);
            Controls->Add(_canvas);
            Controls->Add(_status);
            Controls->Add(_speed);
            Controls->Add(_btnRun);
            Controls->Add(_btnStep);
            Controls->Add(_btnStop);
            Controls->Add(_btnReset);
            Controls->Add(_btnDelete);
            Controls->Add(_btnBack);

            ResumeLayout(false);
        }

        void ApplyTheme() {
            BackColor = Theme::Background;
            ForeColor = Theme::TextPrimary;
            _title->ForeColor = Theme::AccentGold;
            _task->ForeColor = Theme::TextSecondary;
            _palette->BackColor = Theme::Panel;
            _codeList->BackColor = Theme::BackgroundAlt;
            _codeList->ForeColor = Theme::AccentPrimary;
            _status->ForeColor = Theme::TextPrimary;
            _canvas->BackColor = Theme::BackgroundAlt;
        }

        void LayoutGame() {
            int margin = 26;
            int top = 22;
            int titleH = 42;
            int taskH = 32;
            int buttonH = 38;
            int bottomH = 96;

            int w = ClientSize.Width;
            int h = ClientSize.Height;
            if (w < 900 || h < 600) return;

            _title->Location = Drawing::Point(margin, top);
            _title->Size = Drawing::Size(w - margin * 2, titleH);
            _task->Location = Drawing::Point(margin, top + titleH + 4);
            _task->Size = Drawing::Size(w - margin * 2, taskH);

            int contentTop = top + titleH + taskH + 20;
            int contentH = h - contentTop - bottomH;
            int paletteW = 220;
            int codeW = 360;
            int canvasW = w - margin * 2 - paletteW - codeW - 28;

            _palette->Location = Drawing::Point(margin, contentTop);
            _palette->Size = Drawing::Size(paletteW, contentH);
            _codeList->Location = Drawing::Point(margin + paletteW + 14, contentTop);
            _codeList->Size = Drawing::Size(codeW, contentH);
            _canvas->Location = Drawing::Point(margin + paletteW + codeW + 28, contentTop);
            _canvas->Size = Drawing::Size(canvasW, contentH);

            int controlsTop = h - bottomH + 12;
            _btnRun->Location = Drawing::Point(margin, controlsTop);
            _btnStep->Location = Drawing::Point(margin + 126, controlsTop);
            _btnStop->Location = Drawing::Point(margin + 214, controlsTop);
            _btnReset->Location = Drawing::Point(margin + 302, controlsTop);
            _btnDelete->Location = Drawing::Point(margin + 430, controlsTop);
            _btnBack->Location = Drawing::Point(w - margin - 120, controlsTop);

            _btnRun->Size = Drawing::Size(112, buttonH);
            _btnStep->Size = Drawing::Size(76, buttonH);
            _btnStop->Size = Drawing::Size(76, buttonH);
            _btnReset->Size = Drawing::Size(116, buttonH);
            _btnDelete->Size = Drawing::Size(140, buttonH);
            _btnBack->Size = Drawing::Size(120, buttonH);

            _speed->Location = Drawing::Point(margin, controlsTop + buttonH + 8);
            _speed->Size = Drawing::Size(360, 40);
            _status->Location = Drawing::Point(margin + 380, controlsTop + buttonH + 12);
            _status->Size = Drawing::Size(w - margin * 2 - 390, 32);
        }

        void BuildPalette() {
            array<String^>^ commands = gcnew array<String^> {
                "INBOX", "OUTBOX", "COPYFROM", "COPYTO", "ADD", "SUB",
                "JUMP", "JUMP_IF_ZERO", "JUMP_IF_NEGATIVE"
            };

            _palette->Controls->Clear();
            for each (String^ cmd in commands) {
                Button^ b = gcnew Button();
                b->Text = cmd;
                b->Tag = cmd;
                b->Width = 188;
                b->Height = 40;
                b->Margin = System::Windows::Forms::Padding(12, 10, 12, 0);
                b->BackColor = Theme::BackgroundAlt;
                b->ForeColor = Theme::TextPrimary;
                b->FlatStyle = FlatStyle::Flat;
                b->MouseDown += gcnew MouseEventHandler(this, &HRMGameForm::OnPaletteMouseDown);
                b->Click += gcnew EventHandler(this, &HRMGameForm::OnPaletteClick);
                _palette->Controls->Add(b);
            }
        }

        void NewPuzzle() {
            std::vector<int> values;
            int count = 5 + _rng->Next(3);
            for (int i = 0; i < count; i++) {
                int v = _rng->Next(-9, 18);
                if (v == 0) v = i + 1;
                values.push_back(v);
            }
            _engine->LoadPuzzle(values);
            _codeList->Items->Clear();
            UpdateStatus();
            _canvas->Invalidate();
        }

        bool NeedsArgument(String^ cmd) {
            return cmd == "COPYFROM" || cmd == "COPYTO" || cmd == "ADD" || cmd == "SUB" ||
                   cmd == "JUMP" || cmd == "JUMP_IF_ZERO" || cmd == "JUMP_IF_NEGATIVE";
        }

        int PromptInt(String^ title, String^ message, int defaultValue) {
            Form^ f = gcnew Form();
            f->Text = title;
            f->StartPosition = FormStartPosition::CenterParent;
            f->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
            f->MinimizeBox = false;
            f->MaximizeBox = false;
            f->ClientSize = Drawing::Size(320, 130);

            Label^ label = gcnew Label();
            label->Text = message;
            label->Location = Drawing::Point(14, 12);
            label->Size = Drawing::Size(292, 36);

            TextBox^ tb = gcnew TextBox();
            tb->Text = defaultValue.ToString();
            tb->Location = Drawing::Point(14, 54);
            tb->Size = Drawing::Size(292, 28);

            Button^ ok = gcnew Button();
            ok->Text = "OK";
            ok->DialogResult = System::Windows::Forms::DialogResult::OK;
            ok->Location = Drawing::Point(156, 92);
            ok->Size = Drawing::Size(70, 28);

            Button^ cancel = gcnew Button();
            cancel->Text = "Cancel";
            cancel->DialogResult = System::Windows::Forms::DialogResult::Cancel;
            cancel->Location = Drawing::Point(236, 92);
            cancel->Size = Drawing::Size(70, 28);

            f->Controls->Add(label);
            f->Controls->Add(tb);
            f->Controls->Add(ok);
            f->Controls->Add(cancel);
            f->AcceptButton = ok;
            f->CancelButton = cancel;

            if (f->ShowDialog(this) != System::Windows::Forms::DialogResult::OK) return Int32::MinValue;
            int result = defaultValue;
            if (!Int32::TryParse(tb->Text, result)) result = defaultValue;
            return result;
        }

        void AddCommand(String^ baseCommand) {
            String^ command = baseCommand;
            if (NeedsArgument(baseCommand)) {
                bool isJump = baseCommand->StartsWith("JUMP");
                int maxHint = isJump ? Math::Max(0, _codeList->Items->Count) : 24;
                String^ prompt = isJump ? L"Введите номер строки перехода:" : L"Введите индекс плитки пола 0..24:";
                int arg = PromptInt(baseCommand, prompt, 0);
                if (arg == Int32::MinValue) return;
                command += " " + arg.ToString();
            }
            _codeList->Items->Add(command);
            RenumberCode();
        }

        void RenumberCode() {
            List<String^>^ commands = gcnew List<String^>();
            for each (Object^ item in _codeList->Items) {
                String^ text = item->ToString();
                int colon = text->IndexOf(": ");
                if (colon >= 0) text = text->Substring(colon + 2);
                commands->Add(text);
            }
            _codeList->Items->Clear();
            for (int i = 0; i < commands->Count; i++) {
                _codeList->Items->Add(i.ToString("00") + ": " + commands[i]);
            }
        }

        String^ CommandPart(String^ item) {
            if (String::IsNullOrEmpty(item)) return "";
            int colon = item->IndexOf(": ");
            return colon >= 0 ? item->Substring(colon + 2) : item;
        }

        HRMInstruction ParseInstruction(String^ item) {
            String^ text = CommandPart(item)->Trim();
            array<String^>^ parts = text->Split(gcnew array<wchar_t>{ ' ' }, StringSplitOptions::RemoveEmptyEntries);
            if (parts->Length == 0) return HRMInstruction(HRMOp::INBOX, 0, false);

            String^ op = parts[0];
            int arg = 0;
            if (parts->Length > 1) Int32::TryParse(parts[1], arg);

            if (op == "INBOX") return HRMInstruction(HRMOp::INBOX, 0, false);
            if (op == "OUTBOX") return HRMInstruction(HRMOp::OUTBOX, 0, false);
            if (op == "COPYFROM") return HRMInstruction(HRMOp::COPYFROM, arg, true);
            if (op == "COPYTO") return HRMInstruction(HRMOp::COPYTO, arg, true);
            if (op == "ADD") return HRMInstruction(HRMOp::ADD, arg, true);
            if (op == "SUB") return HRMInstruction(HRMOp::SUB, arg, true);
            if (op == "JUMP") return HRMInstruction(HRMOp::JUMP, arg, true);
            if (op == "JUMP_IF_ZERO") return HRMInstruction(HRMOp::JUMP_IF_ZERO, arg, true);
            if (op == "JUMP_IF_NEGATIVE") return HRMInstruction(HRMOp::JUMP_IF_NEGATIVE, arg, true);
            throw std::runtime_error("Unknown instruction.");
        }

        void BuildProgram() {
            _engine->Program.clear();
            for each (Object^ item in _codeList->Items) {
                _engine->Program.push_back(ParseInstruction(item->ToString()));
            }
            _engine->ProgramCounter = 0;
            _engine->Halted = false;
        }

        void UpdateStatus() {
            String^ holding = _engine->HasHolding ? _engine->HoldingValue.ToString() : "empty";
            _status->Text = String::Format("PC: {0}   Holding: {1}   Speed: {2} ms", _engine->ProgramCounter, holding, _speed->Value);
        }

        void ExecuteOneStep() {
            if (_engine->Program.empty()) BuildProgram();
            if (_engine->IsProgramFinished()) {
                _timer->Stop();
                FinishRun();
                return;
            }

            if (_engine->ProgramCounter >= 0 && _engine->ProgramCounter < _codeList->Items->Count) {
                _codeList->SelectedIndex = _engine->ProgramCounter;
            }

            try {
                _engine->Step();
            } catch (const std::exception& ex) {
                _timer->Stop();
                SoundService::Error();
                MessageBox::Show(gcnew String(ex.what()), "HRM Engine Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
            }

            UpdateStatus();
            _canvas->Invalidate();

            if (_engine->IsProgramFinished()) {
                _timer->Stop();
                FinishRun();
            }
        }

        void FinishRun() {
            if (_engine->IsSolved()) {
                SoundService::Achievement();
                int coins = 15;
                int xp = 0;
                if (_pp != nullptr && _pp->Hero != nullptr) {
                    xp = _pp->Hero->AddXp(40);
                    _pp->Hero->Coins += coins;
                    _pp->Hero->PracticesCompleted++;
                    _pp->Save();
                }
                MessageBox::Show(String::Format(L"✅ Задача решена! +{0} XP, +{1} монет", xp, coins), "HRM", MessageBoxButtons::OK, MessageBoxIcon::Information);
            } else {
                SoundService::Error();
                MessageBox::Show(L"⚠️ Программа остановилась, но OUTBOX не совпал с целью. Улучши алгоритм.", "HRM", MessageBoxButtons::OK, MessageBoxIcon::Warning);
            }
        }

        Drawing::Point FloorCellCenter(int index, Rectangle grid) {
            int cell = Math::Min(grid.Width / 5, grid.Height / 5);
            int col = index % 5;
            int row = index / 5;
            return Drawing::Point(grid.X + col * cell + cell / 2, grid.Y + row * cell + cell / 2);
        }

        void DrawBox(Graphics^ g, Rectangle r, String^ text, Color c) {
            GraphicsPath^ path = gcnew GraphicsPath();
            int radius = 10;
            path->AddArc(r.X, r.Y, radius, radius, 180, 90);
            path->AddArc(r.Right - radius, r.Y, radius, radius, 270, 90);
            path->AddArc(r.Right - radius, r.Bottom - radius, radius, radius, 0, 90);
            path->AddArc(r.X, r.Bottom - radius, radius, radius, 90, 90);
            path->CloseFigure();
            SolidBrush^ b = gcnew SolidBrush(Color::FromArgb(210, c.R, c.G, c.B));
            Pen^ p = gcnew Pen(Color::FromArgb(240, c.R, c.G, c.B), 2);
            g->FillPath(b, path);
            g->DrawPath(p, path);
            StringFormat^ sf = gcnew StringFormat();
            sf->Alignment = StringAlignment::Center;
            sf->LineAlignment = StringAlignment::Center;
            SolidBrush^ tb = gcnew SolidBrush(Theme::TextPrimary);
            g->DrawString(text, gcnew Drawing::Font("Segoe UI", 10, FontStyle::Bold), tb, r, sf);
            delete tb; delete sf; delete p; delete b; delete path;
        }

        void OnCanvasPaint(Object^ sender, PaintEventArgs^ e) {
            Graphics^ g = e->Graphics;
            g->SmoothingMode = SmoothingMode::AntiAlias;
            g->Clear(Theme::BackgroundAlt);

            Rectangle bounds = _canvas->ClientRectangle;
            Rectangle inboxRect(18, 40, 110, bounds.Height - 90);
            Rectangle outboxRect(bounds.Width - 130, 40, 110, bounds.Height - 90);
            Rectangle gridRect(150, 80, Math::Max(220, bounds.Width - 320), Math::Max(220, bounds.Height - 190));

            SolidBrush^ titleBrush = gcnew SolidBrush(Theme::AccentGold);
            g->DrawString("INBOX", gcnew Drawing::Font("Segoe UI", 13, FontStyle::Bold), titleBrush, 28, 12);
            g->DrawString("OUTBOX", gcnew Drawing::Font("Segoe UI", 13, FontStyle::Bold), titleBrush, bounds.Width - 122, 12);
            g->DrawString("FLOOR / MEMORY", gcnew Drawing::Font("Segoe UI", 13, FontStyle::Bold), titleBrush, gridRect.X, 44);
            delete titleBrush;

            std::vector<int> inbox = _engine->InboxSnapshot();
            for (int i = 0; i < (int)inbox.size() && i < 10; i++) {
                DrawBox(g, Rectangle(inboxRect.X + 14, inboxRect.Y + i * 42, 72, 32), inbox[i].ToString(), Theme::AccentBlue);
            }
            for (int i = 0; i < (int)_engine->Outbox.size() && i < 10; i++) {
                DrawBox(g, Rectangle(outboxRect.X + 18, outboxRect.Y + i * 42, 72, 32), _engine->Outbox[i].ToString(), Theme::AccentPrimary);
            }

            int cell = Math::Min(gridRect.Width / 5, gridRect.Height / 5);
            Rectangle actualGrid(gridRect.X, gridRect.Y, cell * 5, cell * 5);
            Pen^ gridPen = gcnew Pen(Color::FromArgb(95, Theme::TextSecondary.R, Theme::TextSecondary.G, Theme::TextSecondary.B), 1.5f);
            SolidBrush^ muted = gcnew SolidBrush(Theme::TextSecondary);
            SolidBrush^ valueBrush = gcnew SolidBrush(Theme::AccentGold);
            Drawing::Font^ small = gcnew Drawing::Font("Cascadia Code", 8, FontStyle::Bold);
            Drawing::Font^ valueFont = gcnew Drawing::Font("Segoe UI", 15, FontStyle::Bold);
            StringFormat^ sf = gcnew StringFormat();
            sf->Alignment = StringAlignment::Center;
            sf->LineAlignment = StringAlignment::Center;

            for (int row = 0; row < 5; row++) {
                for (int col = 0; col < 5; col++) {
                    int idx = row * 5 + col;
                    Rectangle r(actualGrid.X + col * cell, actualGrid.Y + row * cell, cell, cell);
                    g->DrawRectangle(gridPen, r);
                    g->DrawString(idx.ToString(), small, muted, r.X + 5, r.Y + 4);
                    if (_engine->FloorHasValue[idx]) {
                        g->DrawString(_engine->Floor[idx].ToString(), valueFont, valueBrush, r, sf);
                    }
                }
            }

            Drawing::Point worker;
            if (_engine->LastTarget >= 0) worker = FloorCellCenter(_engine->LastTarget, actualGrid);
            else if (_engine->LastTarget == -2) worker = Drawing::Point(inboxRect.Right + 24, inboxRect.Y + 36);
            else if (_engine->LastTarget == -3) worker = Drawing::Point(outboxRect.X - 24, outboxRect.Y + 36);
            else worker = Drawing::Point(actualGrid.X + actualGrid.Width / 2, actualGrid.Bottom + 40);

            Rectangle body(worker.X - 22, worker.Y - 22, 44, 44);
            SolidBrush^ workerBrush = gcnew SolidBrush(Theme::AccentDanger);
            Pen^ workerPen = gcnew Pen(Color::White, 2);
            g->FillEllipse(workerBrush, body);
            g->DrawEllipse(workerPen, body);
            g->DrawString("W", gcnew Drawing::Font("Segoe UI", 16, FontStyle::Bold), Brushes::White, body, sf);
            if (_engine->HasHolding) {
                DrawBox(g, Rectangle(worker.X - 20, worker.Y - 62, 40, 28), _engine->HoldingValue.ToString(), Theme::AccentGold);
            }

            delete workerPen; delete workerBrush; delete sf; delete valueFont; delete small; delete valueBrush; delete muted; delete gridPen;
        }

        void OnPaletteMouseDown(Object^ sender, MouseEventArgs^ e) {
            Button^ b = dynamic_cast<Button^>(sender);
            if (b != nullptr && b->Tag != nullptr) b->DoDragDrop(b->Tag->ToString(), DragDropEffects::Copy);
        }

        void OnPaletteClick(Object^ sender, EventArgs^ e) {
            Button^ b = dynamic_cast<Button^>(sender);
            if (b != nullptr && b->Tag != nullptr) AddCommand(b->Tag->ToString());
        }

        void OnCodeDragEnter(Object^ sender, DragEventArgs^ e) {
            if (e->Data->GetDataPresent(String::typeid)) e->Effect = DragDropEffects::Copy;
            else e->Effect = DragDropEffects::None;
        }

        void OnCodeDragDrop(Object^ sender, DragEventArgs^ e) {
            String^ cmd = dynamic_cast<String^>(e->Data->GetData(String::typeid));
            if (!String::IsNullOrEmpty(cmd)) AddCommand(cmd);
        }

        void OnRun(Object^ sender, EventArgs^ e) {
            if (_codeList->Items->Count == 0) {
                MessageBox::Show(L"Сначала собери программу из команд.", "HRM", MessageBoxButtons::OK, MessageBoxIcon::Information);
                return;
            }
            BuildProgram();
            _timer->Interval = _speed->Value;
            _timer->Start();
        }

        void OnStepButton(Object^ sender, EventArgs^ e) {
            if (_engine->Program.empty()) BuildProgram();
            ExecuteOneStep();
        }

        void OnTimerTick(Object^ sender, EventArgs^ e) {
            ExecuteOneStep();
        }

        void OnStop(Object^ sender, EventArgs^ e) {
            _timer->Stop();
        }

        void OnReset(Object^ sender, EventArgs^ e) {
            _timer->Stop();
            NewPuzzle();
        }

        void OnDeleteLine(Object^ sender, EventArgs^ e) {
            int i = _codeList->SelectedIndex;
            if (i >= 0 && i < _codeList->Items->Count) {
                _codeList->Items->RemoveAt(i);
                RenumberCode();
            }
        }

        void OnSpeedChanged(Object^ sender, EventArgs^ e) {
            _timer->Interval = _speed->Value;
            UpdateStatus();
        }

        void OnBack(Object^ sender, EventArgs^ e) {
            Close();
        }
    };
}
