#pragma once
// =============================================================
// HRM Clone — HRMEngine (виртуальная машина)
// Разработчики: Hamroqulov Samirbek, Avezjanov Bobur, Sultonov Husan
// =============================================================

using namespace System;
using namespace System::Collections::Generic;

#include "Instruction.h"
#include "Level.h"

namespace HiScript {

    public ref class HRMEngine {
    public:
        property System::Collections::Generic::Queue<int>^          Inbox;
        property System::Collections::Generic::List<int>^           Outbox;
        property array<int>^          Floor;
        property array<bool>^         FloorUsed;
        property int                  FloorSize;
        property Nullable<int>        HoldingValue;
        property System::Collections::Generic::List<Instruction^>^  Program;
        property int                  ProgramCounter;
        property bool                 IsRunning;
        property bool                 HasError;
        property String^              ErrorMessage;
        property int                  StepCount;
        property Level^               CurrentLevel;

        HRMEngine() {
            FloorSize = 24;
            Floor     = gcnew array<int>(FloorSize);
            FloorUsed = gcnew array<bool>(FloorSize);
            Inbox     = gcnew System::Collections::Generic::Queue<int>();
            Outbox    = gcnew System::Collections::Generic::List<int>();
            Program   = gcnew System::Collections::Generic::List<Instruction^>();
            Reset();
        }

        void Reset() {
            Inbox->Clear();
            Outbox->Clear();
            for (int i = 0; i < FloorSize; i++) {
                Floor[i]     = 0;
                FloorUsed[i] = false;
            }
            HoldingValue   = Nullable<int>();
            ProgramCounter = 0;
            IsRunning      = false;
            HasError       = false;
            ErrorMessage   = "";
            StepCount      = 0;
        }

        void LoadLevel(Level^ level) {
            CurrentLevel = level;
            Reset();
            for each (int val in level->InboxValues)
                Inbox->Enqueue(val);
            for (int i = 0; i < level->FloorSize && i < FloorSize; i++) {
                if (level->FloorUsed[i]) {
                    Floor[i]     = level->InitialFloor[i];
                    FloorUsed[i] = true;
                }
            }
        }

        /// Возвращает:  0 = продолжаем,  1 = программа завершена,  -1 = ошибка
        int Step() {
            if (HasError) return -1;
            if (ProgramCounter < 0 || ProgramCounter >= Program->Count) {
                IsRunning = false;
                return 1;
            }

            Instruction^ instr = Program[ProgramCounter];
            StepCount++;

            switch (instr->Code) {

            // ---------- INBOX ----------
            case OpCode::INBOX:
                if (Inbox->Count == 0) {
                    IsRunning = false;
                    return 1;               // inbox пуст → программа завершена
                }
                HoldingValue = Inbox->Dequeue();
                ProgramCounter++;
                break;

            // ---------- OUTBOX ----------
            case OpCode::OUTBOX:
                if (!HoldingValue.HasValue) {
                    SetError(L"OUTBOX: руки пусты!");
                    return -1;
                }
                Outbox->Add(HoldingValue.Value);
                HoldingValue = Nullable<int>();
                ProgramCounter++;
                break;

            // ---------- COPYFROM ----------
            case OpCode::COPYFROM:
                if (!ValidFloorIndex(instr->Argument)) return -1;
                if (!FloorUsed[instr->Argument]) {
                    SetError(String::Format(L"COPYFROM: ячейка [{0}] пуста!", instr->Argument));
                    return -1;
                }
                HoldingValue = Floor[instr->Argument];
                ProgramCounter++;
                break;

            // ---------- COPYTO ----------
            case OpCode::COPYTO:
                if (!HoldingValue.HasValue) {
                    SetError(L"COPYTO: руки пусты!");
                    return -1;
                }
                if (!ValidFloorIndex(instr->Argument)) return -1;
                Floor[instr->Argument]     = HoldingValue.Value;
                FloorUsed[instr->Argument] = true;
                ProgramCounter++;
                break;

            // ---------- ADD ----------
            case OpCode::ADD:
                if (!HoldingValue.HasValue) {
                    SetError(L"ADD: руки пусты!");
                    return -1;
                }
                if (!ValidFloorRead(instr->Argument)) return -1;
                HoldingValue = HoldingValue.Value + Floor[instr->Argument];
                ProgramCounter++;
                break;

            // ---------- SUB ----------
            case OpCode::SUB:
                if (!HoldingValue.HasValue) {
                    SetError(L"SUB: руки пусты!");
                    return -1;
                }
                if (!ValidFloorRead(instr->Argument)) return -1;
                HoldingValue = HoldingValue.Value - Floor[instr->Argument];
                ProgramCounter++;
                break;

            // ---------- JUMP ----------
            case OpCode::JUMP:
                if (instr->Argument < 0 || instr->Argument >= Program->Count) {
                    SetError(String::Format(L"JUMP: строка {0} не существует!", instr->Argument));
                    return -1;
                }
                ProgramCounter = instr->Argument;
                break;

            // ---------- JUMP_IF_ZERO ----------
            case OpCode::JUMP_IF_ZERO:
                if (!HoldingValue.HasValue) {
                    SetError(L"JUMP_IF_ZERO: руки пусты!");
                    return -1;
                }
                if (HoldingValue.Value == 0) {
                    if (instr->Argument < 0 || instr->Argument >= Program->Count) {
                        SetError(String::Format(L"JUMP_IF_ZERO: строка {0} не существует!", instr->Argument));
                        return -1;
                    }
                    ProgramCounter = instr->Argument;
                } else {
                    ProgramCounter++;
                }
                break;

            // ---------- JUMP_IF_NEGATIVE ----------
            case OpCode::JUMP_IF_NEGATIVE:
                if (!HoldingValue.HasValue) {
                    SetError(L"JUMP_IF_NEGATIVE: руки пусты!");
                    return -1;
                }
                if (HoldingValue.Value < 0) {
                    if (instr->Argument < 0 || instr->Argument >= Program->Count) {
                        SetError(String::Format(L"JUMP_IF_NEGATIVE: строка {0} не существует!", instr->Argument));
                        return -1;
                    }
                    ProgramCounter = instr->Argument;
                } else {
                    ProgramCounter++;
                }
                break;

            default:
                SetError(L"Неизвестная команда!");
                return -1;
            }
            return 0;
        }

        bool CheckSolution() {
            if (CurrentLevel == nullptr) return false;
            if (Outbox->Count != CurrentLevel->ExpectedOutbox->Length) return false;
            for (int i = 0; i < Outbox->Count; i++) {
                if (Outbox[i] != CurrentLevel->ExpectedOutbox[i]) return false;
            }
            return true;
        }

        OpCode LastExecutedOpCode() {
            int idx = ProgramCounter - 1;
            if (idx < 0) idx = 0;
            if (idx >= Program->Count) idx = Program->Count - 1;
            if (idx < 0) return OpCode::INBOX;
            return Program[idx]->Code;
        }

        int LastExecutedArgument() {
            int idx = ProgramCounter - 1;
            if (idx < 0) idx = 0;
            if (idx >= Program->Count) idx = Program->Count - 1;
            if (idx < 0) return 0;
            return Program[idx]->Argument;
        }

    private:
        void SetError(String^ msg) {
            HasError     = true;
            ErrorMessage = msg;
            IsRunning    = false;
        }

        bool ValidFloorIndex(int idx) {
            if (idx < 0 || idx >= FloorSize) {
                SetError(String::Format(L"Индекс [{0}] вне диапазона (0-{1})!", idx, FloorSize - 1));
                return false;
            }
            return true;
        }

        bool ValidFloorRead(int idx) {
            if (!ValidFloorIndex(idx)) return false;
            if (!FloorUsed[idx]) {
                SetError(String::Format(L"Ячейка [{0}] пуста — нельзя читать!", idx));
                return false;
            }
            return true;
        }
    };
}
