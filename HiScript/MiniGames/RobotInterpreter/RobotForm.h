#pragma once
// ============================================================
// RobotForm.h — Форма «Robot Interpreter»
// ============================================================

#include "../../Theme.h"
#include "RobotLogic.h"

using namespace System;
using namespace System::Drawing;
using namespace System::Windows::Forms;
using namespace System::Collections::Generic;
using namespace HiScript;

namespace RobotInterpreter {

    public ref class RobotForm : public Form {
    private:
        // Логика
        Robot^ robot;
        List<Command^>^ flatCommands;
        int currentStep;
        bool isRunning;

        // Элементы UI
        RichTextBox^ codeEditor;
        Panel^ gridPanel;
        Button^ btnRun;
        Button^ btnStop;
        Button^ btnReset;
        Button^ btnBack;
        Label^ lblStatus;
        Label^ lblTitle;
        Panel^ editorPanel;
        Timer^ animTimer;

        static const int GRID_SIZE = 10;
        static const int CELL_SIZE = 45;

    public:
        RobotForm() {
            robot = gcnew Robot();
            flatCommands = gcnew List<Command^>();
            currentStep = 0;
            isRunning = false;
            InitializeComponent();
        }

    private:
        void InitializeComponent() {
            // Настройка формы
            this->Text = L"Robot Interpreter";
            this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::None;
            this->WindowState = FormWindowState::Maximized;
            this->BackColor = Theme::Background;

            int screenWidth = Screen::PrimaryScreen->Bounds.Width;
            int screenHeight = Screen::PrimaryScreen->Bounds.Height;

            // Заголовок
            lblTitle = gcnew Label();
            lblTitle->Text = L"ROBOT INTERPRETER";
            lblTitle->Font = gcnew System::Drawing::Font("Segoe UI", 28, FontStyle::Bold);
            lblTitle->ForeColor = Theme::AccentPrimary;
            lblTitle->Location = Point(screenWidth / 2 - 250, 30);
            lblTitle->Size = Drawing::Size(500, 50);
            lblTitle->TextAlign = ContentAlignment::MiddleCenter;
            this->Controls->Add(lblTitle);

            // Кнопка «Назад»
            btnBack = gcnew Button();
            btnBack->Text = L"← НАЗАД";
            btnBack->Size = Drawing::Size(140, 45);
            btnBack->Location = Point(30, 30);
            btnBack->Font = gcnew System::Drawing::Font("Segoe UI", 12, FontStyle::Bold);
            Theme::StyleButton(btnBack);
            btnBack->BackColor = Color::FromArgb(40, 50, 70);
            btnBack->ForeColor = Theme::TextPrimary;
            btnBack->Click += gcnew EventHandler(this, &RobotForm::OnBack);
            this->Controls->Add(btnBack);

            // Панель редактора кода (левая часть)
            editorPanel = gcnew Panel();
            editorPanel->Location = Point(40, 120);
            editorPanel->Size = Drawing::Size(screenWidth / 2 - 80, screenHeight - 180);
            editorPanel->BackColor = Theme::Panel;
            editorPanel->BorderStyle = BorderStyle::None;
            this->Controls->Add(editorPanel);

            Label^ lblEditor = gcnew Label();
            lblEditor->Text = L"РЕДАКТОР КОМАНД";
            lblEditor->Font = gcnew System::Drawing::Font("Segoe UI", 14, FontStyle::Bold);
            lblEditor->ForeColor = Theme::AccentPrimary;
            lblEditor->Location = Point(15, 15);
            lblEditor->AutoSize = true;
            editorPanel->Controls->Add(lblEditor);

            codeEditor = gcnew RichTextBox();
            codeEditor->Location = Point(15, 55);
            codeEditor->Size = Drawing::Size(screenWidth / 2 - 110, screenHeight - 360);
            codeEditor->BackColor = Color::FromArgb(20, 25, 35);
            codeEditor->ForeColor = Theme::AccentGold;
            codeEditor->Font = gcnew System::Drawing::Font("Consolas", 14);
            codeEditor->Text = L"FORWARD\nFORWARD\nRIGHT\nLOOP 3 {\n  FORWARD\n  FORWARD\n  LEFT\n}\nFORWARD";
            editorPanel->Controls->Add(codeEditor);

            // Кнопки управления
            btnRun = gcnew Button();
            btnRun->Text = L"▶ ЗАПУСК";
            btnRun->Size = Drawing::Size(150, 50);
            btnRun->Location = Point(15, screenHeight - 280);
            btnRun->Font = gcnew System::Drawing::Font("Segoe UI", 12, FontStyle::Bold);
            Theme::StyleButton(btnRun);
            btnRun->BackColor = Theme::AccentPrimary;
            btnRun->ForeColor = Color::Black;
            btnRun->Click += gcnew EventHandler(this, &RobotForm::OnRun);
            editorPanel->Controls->Add(btnRun);

            btnStop = gcnew Button();
            btnStop->Text = L"■ СТОП";
            btnStop->Size = Drawing::Size(150, 50);
            btnStop->Location = Point(180, screenHeight - 280);
            btnStop->Font = gcnew System::Drawing::Font("Segoe UI", 12, FontStyle::Bold);
            Theme::StyleButton(btnStop);
            btnStop->BackColor = Theme::AccentDanger;
            btnStop->ForeColor = Color::White;
            btnStop->Click += gcnew EventHandler(this, &RobotForm::OnStop);
            editorPanel->Controls->Add(btnStop);

            btnReset = gcnew Button();
            btnReset->Text = L"↻ СБРОС";
            btnReset->Size = Drawing::Size(150, 50);
            btnReset->Location = Point(345, screenHeight - 280);
            btnReset->Font = gcnew System::Drawing::Font("Segoe UI", 12, FontStyle::Bold);
            Theme::StyleButton(btnReset);
            btnReset->BackColor = Color::FromArgb(60, 70, 90);
            btnReset->ForeColor = Theme::TextPrimary;
            btnReset->Click += gcnew EventHandler(this, &RobotForm::OnReset);
            editorPanel->Controls->Add(btnReset);

            // Статус
            lblStatus = gcnew Label();
            lblStatus->Text = L"Готов к запуску";
            lblStatus->Font = gcnew System::Drawing::Font("Segoe UI", 12);
            lblStatus->ForeColor = Theme::AccentGold;
            lblStatus->Location = Point(15, screenHeight - 210);
            lblStatus->AutoSize = true;
            editorPanel->Controls->Add(lblStatus);

            // Панель сетки (правая часть)
            int cellSize = Math::Min(60, (screenHeight - 200) / GRID_SIZE);
            gridPanel = gcnew Panel();
            gridPanel->Location = Point(screenWidth / 2 + 40, 120);
            gridPanel->Size = Drawing::Size(cellSize * GRID_SIZE + 4, cellSize * GRID_SIZE + 4);
            gridPanel->BackColor = Theme::Panel;
            gridPanel->BorderStyle = BorderStyle::None;
            gridPanel->Paint += gcnew PaintEventHandler(this, &RobotForm::OnGridPaint);
            this->Controls->Add(gridPanel);

            // Подсказка (команды)
            Label^ lblHelp = gcnew Label();
            lblHelp->Text = L"Команды: FORWARD, LEFT, RIGHT, LOOP n { ... }";
            lblHelp->Font = gcnew System::Drawing::Font("Segoe UI", 12);
            lblHelp->ForeColor = Theme::TextSecondary;
            lblHelp->Location = Point(screenWidth / 2 + 40, screenHeight - 100);
            lblHelp->AutoSize = true;
            this->Controls->Add(lblHelp);

            // Таймер анимации
            animTimer = gcnew Timer();
            animTimer->Interval = 300;
            animTimer->Tick += gcnew EventHandler(this, &RobotForm::OnTimerTick);
        }

        // Отрисовка сетки и робота
        void OnGridPaint(Object^ sender, PaintEventArgs^ e) {
            Graphics^ g = e->Graphics;
            int cellSize = Math::Min(60, (Screen::PrimaryScreen->Bounds.Height - 200) / GRID_SIZE);
            g->SmoothingMode = Drawing2D::SmoothingMode::AntiAlias;
            int ox = 2, oy = 2; // отступ

            // Рисуем сетку
            Pen^ gridPen = gcnew Pen(Theme::GridLine, 2);
            for (int i = 0; i <= GRID_SIZE; i++) {
                g->DrawLine(gridPen, ox + i * cellSize, oy, ox + i * cellSize, oy + GRID_SIZE * cellSize);
                g->DrawLine(gridPen, ox, oy + i * cellSize, ox + GRID_SIZE * cellSize, oy + i * cellSize);
            }

            // Рисуем след робота
            SolidBrush^ trailBrush = gcnew SolidBrush(Color::FromArgb(80, Theme::AccentBlue.R, Theme::AccentBlue.G, Theme::AccentBlue.B));
            for each (Point p in robot->Trail) {
                g->FillRectangle(trailBrush, ox + p.X * cellSize + 3, oy + p.Y * cellSize + 3,
                    cellSize - 6, cellSize - 6);
            }

            // Рисуем робота
            SolidBrush^ robotBrush = gcnew SolidBrush(Theme::AccentPrimary);
            int rx = ox + robot->X * cellSize + 8;
            int ry = oy + robot->Y * cellSize + 8;
            int rs = cellSize - 16;
            g->FillEllipse(robotBrush, (float)rx, (float)ry, (float)rs, (float)rs);

            // Стрелка направления
            Pen^ arrowPen = gcnew Pen(Theme::Text, 2);
            int cx = rx + rs / 2, cy = ry + rs / 2;
            int ax = cx, ay = cy;
            switch (robot->Dir) {
                case Direction::Up:    ay = cy - rs / 3; break;
                case Direction::Right: ax = cx + rs / 3; break;
                case Direction::Down:  ay = cy + rs / 3; break;
                case Direction::Left:  ax = cx - rs / 3; break;
            }
            g->DrawLine(arrowPen, cx, cy, ax, ay);

            delete gridPen;
            delete trailBrush;
            delete robotBrush;
            delete arrowPen;
        }

        // Запуск выполнения
        void OnRun(Object^ sender, EventArgs^ e) {
            if (isRunning) return;
            try {
                auto parsed = CommandParser::Parse(codeEditor->Text);
                flatCommands = CommandFlattener::Flatten(parsed);
                currentStep = 0;
                robot->Reset();
                isRunning = true;
                lblStatus->Text = L"Выполнение... шаг 0/" + flatCommands->Count;
                lblStatus->ForeColor = Theme::Success;
                animTimer->Start();
            }
            catch (Exception^ ex) {
                lblStatus->Text = L"Ошибка: " + ex->Message;
                lblStatus->ForeColor = Theme::Error;
            }
        }

        // Остановка
        void OnStop(Object^ sender, EventArgs^ e) {
            animTimer->Stop();
            isRunning = false;
            lblStatus->Text = L"Остановлено";
            lblStatus->ForeColor = Theme::Text;
        }

        // Сброс
        void OnReset(Object^ sender, EventArgs^ e) {
            animTimer->Stop();
            isRunning = false;
            robot->Reset();
            currentStep = 0;
            lblStatus->Text = L"Готов к запуску";
            lblStatus->ForeColor = Theme::Text;
            gridPanel->Invalidate();
        }

        // Тик таймера — выполнение одного шага
        void OnTimerTick(Object^ sender, EventArgs^ e) {
            if (currentStep >= flatCommands->Count) {
                animTimer->Stop();
                isRunning = false;
                lblStatus->Text = L"Выполнено! Шагов: " + flatCommands->Count;
                lblStatus->ForeColor = Theme::Success;
                return;
            }

            Command^ cmd = flatCommands[currentStep];
            switch (cmd->Type) {
                case CommandType::Forward: robot->MoveForward(); break;
                case CommandType::Left:    robot->TurnLeft();    break;
                case CommandType::Right:   robot->TurnRight();   break;
            }
            currentStep++;
            lblStatus->Text = L"Шаг " + currentStep + L"/" + flatCommands->Count;
            gridPanel->Invalidate();
        }

        // Возврат в главное меню
        void OnBack(Object^ sender, EventArgs^ e) {
            animTimer->Stop();
            this->Close();
        }
    };
}
