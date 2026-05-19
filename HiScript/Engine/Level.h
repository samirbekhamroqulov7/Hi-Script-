#pragma once
// =============================================================
// HRM Clone — Level (определение уровней)
// Разработчики: Hamroqulov Samirbek, Avezjanov Bobur, Sultonov Husan
// =============================================================

using namespace System;
using namespace System::Collections::Generic;

#include "Instruction.h"

namespace HiScript {

    public ref class Level {
    public:
        int             Id;
        String^         Title;
        String^         Description;
        array<int>^     InboxValues;
        array<int>^     ExpectedOutbox;
        array<int>^     InitialFloor;
        array<bool>^    FloorUsed;
        int             FloorSize;
        List<OpCode>^   AvailableCommands;
        int             GoalSteps;
        int             GoalInstructions;

        Level() {
            FloorSize        = 24;
            InitialFloor     = gcnew array<int>(FloorSize);
            FloorUsed        = gcnew array<bool>(FloorSize);
            AvailableCommands = gcnew List<OpCode>();
            GoalSteps        = 999;
            GoalInstructions = 999;
        }
    };

    // ---------------------------------------------------------
    // 10 уровней, прогрессивно вводящих все команды
    // ---------------------------------------------------------
    public ref class LevelData abstract sealed {
    public:
        static List<Level^>^ GetAllLevels() {
            auto levels = gcnew List<Level^>();

            // 1 — Почтовый Зал
            {
                auto lv          = gcnew Level();
                lv->Id           = 1;
                lv->Title        = L"Почтовый Зал";
                lv->Description  = L"Перенеси все элементы из INBOX в OUTBOX.\n"
                                   L"Используй команды INBOX и OUTBOX.";
                lv->InboxValues    = gcnew array<int>{ 1, 9, 4 };
                lv->ExpectedOutbox = gcnew array<int>{ 1, 9, 4 };
                lv->AvailableCommands->Add(OpCode::INBOX);
                lv->AvailableCommands->Add(OpCode::OUTBOX);
                lv->GoalSteps        = 6;
                lv->GoalInstructions = 6;
                levels->Add(lv);
            }

            // 2 — Загруженный Почтовый Зал
            {
                auto lv          = gcnew Level();
                lv->Id           = 2;
                lv->Title        = L"Загруженный Почтовый Зал";
                lv->Description  = L"Перенеси ВСЕ элементы из INBOX в OUTBOX.\n"
                                   L"Используй JUMP для создания цикла!";
                lv->InboxValues    = gcnew array<int>{ 3, 7, 2, 5, 1 };
                lv->ExpectedOutbox = gcnew array<int>{ 3, 7, 2, 5, 1 };
                lv->AvailableCommands->Add(OpCode::INBOX);
                lv->AvailableCommands->Add(OpCode::OUTBOX);
                lv->AvailableCommands->Add(OpCode::JUMP);
                lv->GoalSteps        = 10;
                lv->GoalInstructions = 3;
                levels->Add(lv);
            }

            // 3 — Копирование с Пола
            {
                auto lv          = gcnew Level();
                lv->Id           = 3;
                lv->Title        = L"Копирование с Пола";
                lv->Description  = L"На полу лежат числа в ячейках 0, 1, 2.\n"
                                   L"Скопируй их в OUTBOX по порядку.";
                lv->InboxValues    = gcnew array<int>(0);
                lv->ExpectedOutbox = gcnew array<int>{ 5, 3, 7 };
                lv->InitialFloor[0] = 5;  lv->FloorUsed[0] = true;
                lv->InitialFloor[1] = 3;  lv->FloorUsed[1] = true;
                lv->InitialFloor[2] = 7;  lv->FloorUsed[2] = true;
                lv->AvailableCommands->Add(OpCode::COPYFROM);
                lv->AvailableCommands->Add(OpCode::OUTBOX);
                lv->GoalSteps        = 6;
                lv->GoalInstructions = 6;
                levels->Add(lv);
            }

            // 4 — Перемешиватель
            {
                auto lv          = gcnew Level();
                lv->Id           = 4;
                lv->Title        = L"Перемешиватель";
                lv->Description  = L"Для каждой ПАРЫ чисел из INBOX выведи\n"
                                   L"их в обратном порядке.";
                lv->InboxValues    = gcnew array<int>{ 3, 7, 2, 5 };
                lv->ExpectedOutbox = gcnew array<int>{ 7, 3, 5, 2 };
                lv->AvailableCommands->Add(OpCode::INBOX);
                lv->AvailableCommands->Add(OpCode::OUTBOX);
                lv->AvailableCommands->Add(OpCode::COPYTO);
                lv->AvailableCommands->Add(OpCode::COPYFROM);
                lv->AvailableCommands->Add(OpCode::JUMP);
                lv->GoalSteps        = 12;
                lv->GoalInstructions = 7;
                levels->Add(lv);
            }

            // 5 — Дупликатор
            {
                auto lv          = gcnew Level();
                lv->Id           = 5;
                lv->Title        = L"Дупликатор";
                lv->Description  = L"Для каждого числа из INBOX выведи его\n"
                                   L"ДВАЖДЫ в OUTBOX.";
                lv->InboxValues    = gcnew array<int>{ 3, 7, 2 };
                lv->ExpectedOutbox = gcnew array<int>{ 3, 3, 7, 7, 2, 2 };
                lv->AvailableCommands->Add(OpCode::INBOX);
                lv->AvailableCommands->Add(OpCode::OUTBOX);
                lv->AvailableCommands->Add(OpCode::COPYTO);
                lv->AvailableCommands->Add(OpCode::COPYFROM);
                lv->AvailableCommands->Add(OpCode::JUMP);
                lv->GoalSteps        = 18;
                lv->GoalInstructions = 6;
                levels->Add(lv);
            }

            // 6 — Уничтожитель Нулей
            {
                auto lv          = gcnew Level();
                lv->Id           = 6;
                lv->Title        = L"Уничтожитель Нулей";
                lv->Description  = L"Отправь в OUTBOX все числа, КРОМЕ нулей.\n"
                                   L"Нули — отбрасывай.";
                lv->InboxValues    = gcnew array<int>{ 3, 0, 7, 0, 2 };
                lv->ExpectedOutbox = gcnew array<int>{ 3, 7, 2 };
                lv->AvailableCommands->Add(OpCode::INBOX);
                lv->AvailableCommands->Add(OpCode::OUTBOX);
                lv->AvailableCommands->Add(OpCode::JUMP);
                lv->AvailableCommands->Add(OpCode::JUMP_IF_ZERO);
                lv->GoalSteps        = 10;
                lv->GoalInstructions = 4;
                levels->Add(lv);
            }

            // 7 — Утроитель
            {
                auto lv          = gcnew Level();
                lv->Id           = 7;
                lv->Title        = L"Утроитель";
                lv->Description  = L"Утрой каждое число (x*3) и выведи результат.\n"
                                   L"Подсказка: COPYTO + ADD + ADD.";
                lv->InboxValues    = gcnew array<int>{ 3, 5, 2 };
                lv->ExpectedOutbox = gcnew array<int>{ 9, 15, 6 };
                lv->AvailableCommands->Add(OpCode::INBOX);
                lv->AvailableCommands->Add(OpCode::OUTBOX);
                lv->AvailableCommands->Add(OpCode::COPYTO);
                lv->AvailableCommands->Add(OpCode::COPYFROM);
                lv->AvailableCommands->Add(OpCode::ADD);
                lv->AvailableCommands->Add(OpCode::JUMP);
                lv->GoalSteps        = 18;
                lv->GoalInstructions = 7;
                levels->Add(lv);
            }

            // 8 — Сохранение Нулей
            {
                auto lv          = gcnew Level();
                lv->Id           = 8;
                lv->Title        = L"Сохранение Нулей";
                lv->Description  = L"Отправь в OUTBOX ТОЛЬКО нули.\n"
                                   L"Все остальные числа — отбрасывай.";
                lv->InboxValues    = gcnew array<int>{ 3, 0, 7, 0, 2, 0 };
                lv->ExpectedOutbox = gcnew array<int>{ 0, 0, 0 };
                lv->AvailableCommands->Add(OpCode::INBOX);
                lv->AvailableCommands->Add(OpCode::OUTBOX);
                lv->AvailableCommands->Add(OpCode::JUMP);
                lv->AvailableCommands->Add(OpCode::JUMP_IF_ZERO);
                lv->GoalSteps        = 12;
                lv->GoalInstructions = 5;
                levels->Add(lv);
            }

            // 9 — Модуль Числа
            {
                auto lv          = gcnew Level();
                lv->Id           = 9;
                lv->Title        = L"Модуль Числа";
                lv->Description  = L"Выведи |x| (абсолютное значение) каждого числа.\n"
                                   L"На полу[0] лежит 0 — используй SUB.";
                lv->InboxValues    = gcnew array<int>{ 3, -5, 0, -2, 7 };
                lv->ExpectedOutbox = gcnew array<int>{ 3, 5, 0, 2, 7 };
                lv->InitialFloor[0] = 0;  lv->FloorUsed[0] = true;
                lv->AvailableCommands->Add(OpCode::INBOX);
                lv->AvailableCommands->Add(OpCode::OUTBOX);
                lv->AvailableCommands->Add(OpCode::COPYTO);
                lv->AvailableCommands->Add(OpCode::COPYFROM);
                lv->AvailableCommands->Add(OpCode::SUB);
                lv->AvailableCommands->Add(OpCode::JUMP);
                lv->AvailableCommands->Add(OpCode::JUMP_IF_NEGATIVE);
                lv->GoalSteps        = 20;
                lv->GoalInstructions = 10;
                levels->Add(lv);
            }

            // 10 — Обратный Отсчёт
            {
                auto lv          = gcnew Level();
                lv->Id           = 10;
                lv->Title        = L"Обратный Отсчёт";
                lv->Description  = L"Для каждого числа считай от него до 0 включительно.\n"
                                   L"На полу[0] лежит 1.";
                lv->InboxValues    = gcnew array<int>{ 3, 2 };
                lv->ExpectedOutbox = gcnew array<int>{ 3, 2, 1, 0, 2, 1, 0 };
                lv->InitialFloor[0] = 1;  lv->FloorUsed[0] = true;
                lv->AvailableCommands->Add(OpCode::INBOX);
                lv->AvailableCommands->Add(OpCode::OUTBOX);
                lv->AvailableCommands->Add(OpCode::COPYTO);
                lv->AvailableCommands->Add(OpCode::COPYFROM);
                lv->AvailableCommands->Add(OpCode::SUB);
                lv->AvailableCommands->Add(OpCode::JUMP);
                lv->AvailableCommands->Add(OpCode::JUMP_IF_ZERO);
                lv->GoalSteps        = 25;
                lv->GoalInstructions = 10;
                levels->Add(lv);
            }

            return levels;
        }
    };
}
