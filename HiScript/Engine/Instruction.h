#pragma once
// =============================================================
// HRM Clone — Instruction (OpCode + аргумент)
// Разработчики: Hamroqulov Samirbek, Avezjanov Bobur, Sultonov Husan
// =============================================================

using namespace System;

namespace HiScript {

    public enum class OpCode {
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

    public ref class Instruction {
    public:
        OpCode  Code;
        int     Argument;
        bool    HasArgument;

        Instruction(OpCode code)
            : Code(code), Argument(0), HasArgument(false) {}

        Instruction(OpCode code, int arg)
            : Code(code), Argument(arg), HasArgument(true) {}

        static bool NeedsArgument(OpCode code) {
            return code != OpCode::INBOX && code != OpCode::OUTBOX;
        }

        static String^ OpCodeName(OpCode code) {
            switch (code) {
            case OpCode::INBOX:             return "INBOX";
            case OpCode::OUTBOX:            return "OUTBOX";
            case OpCode::COPYFROM:          return "COPYFROM";
            case OpCode::COPYTO:            return "COPYTO";
            case OpCode::ADD:               return "ADD";
            case OpCode::SUB:               return "SUB";
            case OpCode::JUMP:              return "JUMP";
            case OpCode::JUMP_IF_ZERO:      return "JUMP_IF_ZERO";
            case OpCode::JUMP_IF_NEGATIVE:  return "JUMP_IF_NEG";
            default: return "???";
            }
        }

        static String^ ShortName(OpCode code) {
            switch (code) {
            case OpCode::INBOX:             return "INB";
            case OpCode::OUTBOX:            return "OUT";
            case OpCode::COPYFROM:          return "CPF";
            case OpCode::COPYTO:            return "CPT";
            case OpCode::ADD:               return "ADD";
            case OpCode::SUB:               return "SUB";
            case OpCode::JUMP:              return "JMP";
            case OpCode::JUMP_IF_ZERO:      return "JZR";
            case OpCode::JUMP_IF_NEGATIVE:  return "JNG";
            default: return "?";
            }
        }

        String^ ToString() override {
            if (HasArgument) {
                if (Code == OpCode::JUMP ||
                    Code == OpCode::JUMP_IF_ZERO ||
                    Code == OpCode::JUMP_IF_NEGATIVE)
                    return String::Format("{0} {1}", OpCodeName(Code), Argument);
                else
                    return String::Format("{0} [{1}]", OpCodeName(Code), Argument);
            }
            return OpCodeName(Code);
        }
    };
}
