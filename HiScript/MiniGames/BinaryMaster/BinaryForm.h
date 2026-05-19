#pragma once
// ============================================================
// BinaryForm.h — Форма «Binary Master»
// ============================================================

#include "../../Theme.h"
#include "BinaryLogic.h"

using namespace System;
using namespace System::Drawing;
using namespace System::Windows::Forms;
using namespace HiScript;

namespace BinaryMaster {

    public ref class BinaryForm : public Form {
    private:
        BinaryGame^ game;
        Timer^ gameTimer;

        // Элементы UI
        Label^ lblTitle;
        Label^ lblNumber;
        Label^ lblScore;
        Label^ lblRound;
        Label^ lblResult;
        Label^ lblBinary;
        ProgressBar^ progressTime;
        array<CheckBox^>^ bitChecks;
        Button^ btnCheck;
        Button^ btnStart;
        Button^ btnBack;
        Panel^ bitsPanel;

    public:
        BinaryForm() {
            game = gcnew BinaryGame();
            InitializeComponent();
        }

    private:
        void InitializeComponent() {
            this->Text = L"Binary Master";
            this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::None;
            this->WindowState = FormWindowState::Maximized;
            this->BackColor = Theme::Background;

            int screenWidth = Screen::PrimaryScreen->Bounds.Width;
            int screenHeight = Screen::PrimaryScreen->Bounds.Height;

            // Заголовок
            lblTitle = gcnew Label();
            lblTitle->Text = L"BINARY MASTER";
            lblTitle->Font = gcnew System::Drawing::Font("Segoe UI", 28, FontStyle::Bold);
            lblTitle->ForeColor = Theme::AccentPrimary;
            lblTitle->Location = Point(screenWidth / 2 - 200, 30);
            lblTitle->Size = Drawing::Size(400, 50);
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
            btnBack->Click += gcnew EventHandler(this, &BinaryForm::OnBack);
            this->Controls->Add(btnBack);

            // Число для перевода
            lblNumber = gcnew Label();
            lblNumber->Text = L"---";
            lblNumber->Font = gcnew System::Drawing::Font("Segoe UI", 72, FontStyle::Bold);
            lblNumber->ForeColor = Theme::AccentPrimary;
            lblNumber->TextAlign = ContentAlignment::MiddleCenter;
            lblNumber->Size = Drawing::Size(500, 120);
            lblNumber->Location = Point(screenWidth / 2 - 250, 120);
            this->Controls->Add(lblNumber);

            Label^ lblHint = gcnew Label();
            lblHint->Text = L"Переведите это число в двоичную систему";
            lblHint->Font = gcnew System::Drawing::Font("Segoe UI", 14);
            lblHint->ForeColor = Theme::TextSecondary;
            lblHint->TextAlign = ContentAlignment::MiddleCenter;
            lblHint->Size = Drawing::Size(600, 35);
            lblHint->Location = Point(screenWidth / 2 - 300, 250);
            this->Controls->Add(lblHint);

            // Панель с битами
            bitsPanel = gcnew Panel();
            bitsPanel->Size = Drawing::Size(900, 140);
            bitsPanel->Location = Point(screenWidth / 2 - 450, 320);
            bitsPanel->BackColor = Theme::Panel;
            bitsPanel->BorderStyle = BorderStyle::None;
            this->Controls->Add(bitsPanel);

            // Подписи разрядов
            bitChecks = gcnew array<CheckBox^>(8);
            for (int i = 7; i >= 0; i--) {
                int visualIdx = 7 - i;

                // Подпись разряда
                Label^ lblBit = gcnew Label();
                lblBit->Text = L"2^" + i;
                lblBit->Font = gcnew System::Drawing::Font("Segoe UI", 11, FontStyle::Bold);
                lblBit->ForeColor = Theme::AccentPrimary;
                lblBit->TextAlign = ContentAlignment::MiddleCenter;
                lblBit->Size = Drawing::Size(100, 25);
                lblBit->Location = Point(20 + visualIdx * 110, 5);
                bitsPanel->Controls->Add(lblBit);

                // Подпись значения
                Label^ lblVal = gcnew Label();
                lblVal->Text = ((int)Math::Pow(2, i)).ToString();
                lblVal->Font = gcnew System::Drawing::Font("Segoe UI", 10);
                lblVal->ForeColor = Theme::TextSecondary;
                lblVal->TextAlign = ContentAlignment::MiddleCenter;
                lblVal->Size = Drawing::Size(100, 22);
                lblVal->Location = Point(20 + visualIdx * 110, 30);
                bitsPanel->Controls->Add(lblVal);

                // Переключатель бита
                bitChecks[i] = gcnew CheckBox();
                bitChecks[i]->Appearance = Appearance::Button;
                bitChecks[i]->Text = L"0";
                bitChecks[i]->Font = gcnew System::Drawing::Font("Consolas", 24, FontStyle::Bold);
                bitChecks[i]->ForeColor = Theme::TextPrimary;
                bitChecks[i]->BackColor = Color::FromArgb(30, 40, 55);
                bitChecks[i]->FlatStyle = FlatStyle::Flat;
                bitChecks[i]->FlatAppearance->BorderColor = Theme::AccentPrimary;
                bitChecks[i]->FlatAppearance->BorderSize = 2;
                bitChecks[i]->FlatAppearance->CheckedBackColor = Theme::AccentPrimary;
                bitChecks[i]->TextAlign = ContentAlignment::MiddleCenter;
                bitChecks[i]->Size = Drawing::Size(100, 60);
                bitChecks[i]->Location = Point(20 + visualIdx * 110, 58);
                bitChecks[i]->Tag = i;
                bitChecks[i]->CheckedChanged += gcnew EventHandler(this, &BinaryForm::OnBitChanged);
                bitsPanel->Controls->Add(bitChecks[i]);
            }

            // Текущее двоичное представление
            lblBinary = gcnew Label();
            lblBinary->Text = L"0b 0000 0000 = 0";
            lblBinary->Font = gcnew System::Drawing::Font("Consolas", 18, FontStyle::Bold);
            lblBinary->ForeColor = Theme::AccentGold;
            lblBinary->TextAlign = ContentAlignment::MiddleCenter;
            lblBinary->Size = Drawing::Size(600, 40);
            lblBinary->Location = Point(screenWidth / 2 - 300, 480);
            this->Controls->Add(lblBinary);

            // Шкала времени
            progressTime = gcnew ProgressBar();
            progressTime->Size = Drawing::Size(900, 35);
            progressTime->Location = Point(screenWidth / 2 - 450, 550);
            progressTime->Maximum = BinaryGame::TIME_PER_ROUND;
            progressTime->Value = BinaryGame::TIME_PER_ROUND;
            progressTime->Style = ProgressBarStyle::Continuous;
            progressTime->ForeColor = Theme::AccentPrimary;
            this->Controls->Add(progressTime);

            Label^ lblTimeLbl = gcnew Label();
            lblTimeLbl->Text = L"ВРЕМЯ:";
            lblTimeLbl->Font = gcnew System::Drawing::Font("Segoe UI", 12, FontStyle::Bold);
            lblTimeLbl->ForeColor = Theme::TextSecondary;
            lblTimeLbl->Location = Point(screenWidth / 2 - 520, 555);
            lblTimeLbl->AutoSize = true;
            this->Controls->Add(lblTimeLbl);

            // Кнопки
            btnCheck = gcnew Button();
            btnCheck->Text = L"✓ ПРОВЕРИТЬ";
            btnCheck->Size = Drawing::Size(200, 55);
            btnCheck->Location = Point(screenWidth / 2 - 220, 620);
            btnCheck->Font = gcnew System::Drawing::Font("Segoe UI", 14, FontStyle::Bold);
            Theme::StyleButton(btnCheck);
            btnCheck->BackColor = Theme::AccentPrimary;
            btnCheck->ForeColor = Color::Black;
            btnCheck->Click += gcnew EventHandler(this, &BinaryForm::OnCheck);
            btnCheck->Enabled = false;
            this->Controls->Add(btnCheck);

            btnStart = gcnew Button();
            btnStart->Text = L"▶ НАЧАТЬ ИГРУ";
            btnStart->Size = Drawing::Size(200, 55);
            btnStart->Location = Point(screenWidth / 2 + 20, 620);
            btnStart->Font = gcnew System::Drawing::Font("Segoe UI", 14, FontStyle::Bold);
            btnStart->BackColor = Theme::AccentGold;
            btnStart->ForeColor = Color::Black;
            btnStart->Click += gcnew EventHandler(this, &BinaryForm::OnStart);
            this->Controls->Add(btnStart);

            // Результат
            lblResult = gcnew Label();
            lblResult->Text = L"";
            lblResult->Font = gcnew System::Drawing::Font("Segoe UI", 16, FontStyle::Bold);
            lblResult->ForeColor = Theme::AccentGold;
            lblResult->TextAlign = ContentAlignment::MiddleCenter;
            lblResult->Size = Drawing::Size(800, 40);
            lblResult->Location = Point(screenWidth / 2 - 400, 700);
            this->Controls->Add(lblResult);

            // Счёт и раунд
            lblScore = gcnew Label();
            lblScore->Text = L"ОЧКИ: 0";
            lblScore->Font = gcnew System::Drawing::Font("Segoe UI", 18, FontStyle::Bold);
            lblScore->ForeColor = Theme::AccentGold;
            lblScore->Location = Point(screenWidth / 2 - 450, screenHeight - 100);
            lblScore->AutoSize = true;
            this->Controls->Add(lblScore);

            lblRound = gcnew Label();
            lblRound->Text = L"РАУНД: 0";
            lblRound->Font = gcnew System::Drawing::Font("Segoe UI", 18, FontStyle::Bold);
            lblRound->ForeColor = Theme::AccentPrimary;
            lblRound->Location = Point(screenWidth / 2 + 250, screenHeight - 100);
            lblRound->AutoSize = true;
            this->Controls->Add(lblRound);

            // Таймер
            gameTimer = gcnew Timer();
            gameTimer->Interval = 100;
            gameTimer->Tick += gcnew EventHandler(this, &BinaryForm::OnTimerTick);
        }

        void OnBitChanged(Object^ sender, EventArgs^ e) {
            CheckBox^ cb = safe_cast<CheckBox^>(sender);
            cb->Text = cb->Checked ? L"1" : L"0";
            UpdateBinaryLabel();
        }

        void UpdateBinaryLabel() {
            String^ binary = L"0b ";
            int value = 0;
            for (int i = 7; i >= 0; i--) {
                binary += bitChecks[i]->Checked ? L"1" : L"0";
                if (i == 4) binary += L" ";
                if (bitChecks[i]->Checked) value |= (1 << i);
            }
            lblBinary->Text = binary + L" = " + value;
        }

        void ClearBits() {
            for (int i = 0; i < 8; i++) {
                bitChecks[i]->Checked = false;
                bitChecks[i]->Text = L"0";
            }
            UpdateBinaryLabel();
        }

        void OnStart(Object^ sender, EventArgs^ e) {
            game->Reset();
            NextRound();
        }

        void NextRound() {
            ClearBits();
            game->GenerateNewNumber();
            lblNumber->Text = game->CurrentNumber.ToString();
            lblResult->Text = L"";
            progressTime->Value = game->MaxTime;
            btnCheck->Enabled = true;
            lblScore->Text = L"Очки: " + game->Score;
            lblRound->Text = L"Раунд: " + game->Round;
            gameTimer->Start();
        }

        void OnCheck(Object^ sender, EventArgs^ e) {
            if (!game->IsActive) return;

            auto bits = gcnew array<bool>(8);
            for (int i = 0; i < 8; i++)
                bits[i] = bitChecks[i]->Checked;

            int answer = BinaryGame::BitsToNumber(bits);
            if (game->CheckAnswer(answer)) {
                lblResult->Text = L"Верно! +" + game->TimeLeft + L" очков";
                lblResult->ForeColor = Theme::Success;
                gameTimer->Stop();
                lblScore->Text = L"Очки: " + game->Score;
                // Следующий раунд через 1 секунду
                Timer^ delayTimer = gcnew Timer();
                delayTimer->Interval = 1000;
                delayTimer->Tick += gcnew EventHandler(this, &BinaryForm::OnNextRound);
                delayTimer->Start();
            }
            else {
                lblResult->Text = L"Неверно! Правильный ответ: " +
                    Convert::ToString(game->CurrentNumber, 2)->PadLeft(8, '0');
                lblResult->ForeColor = Theme::Error;
            }
        }

        void OnNextRound(Object^ sender, EventArgs^ e) {
            Timer^ t = safe_cast<Timer^>(sender);
            t->Stop();
            NextRound();
        }

        void OnTimerTick(Object^ sender, EventArgs^ e) {
            if (!game->TimerTick()) {
                gameTimer->Stop();
                btnCheck->Enabled = false;
                lblResult->Text = L"Время вышло! Ответ: " +
                    Convert::ToString(game->CurrentNumber, 2)->PadLeft(8, '0');
                lblResult->ForeColor = Theme::Error;
                // Следующий раунд через 2 секунды
                Timer^ delayTimer = gcnew Timer();
                delayTimer->Interval = 2000;
                delayTimer->Tick += gcnew EventHandler(this, &BinaryForm::OnNextRound);
                delayTimer->Start();
            }
            progressTime->Value = Math::Max(0, game->TimeLeft);
        }

        void OnBack(Object^ sender, EventArgs^ e) {
            gameTimer->Stop();
            this->Close();
        }
    };
}
