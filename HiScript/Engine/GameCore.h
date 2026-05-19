#pragma once
//
// GameCore.h
// =====================================================================
// Pure unmanaged C++ core of the HRM game. Lives outside any /clr
// reference type so we can reuse it from a console build, unit tests,
// or any other backend. The managed UI layer (MyForm.h) only talks to
// this engine through the public Engine API below.
//
// Implements:
//   * The 11 HRM instructions (INBOX, OUTBOX, COPYFROM, COPYTO, ADD,
//     SUB, BUMP+, BUMP-, JUMP, JUMP_IF_ZERO, JUMP_IF_NEGATIVE).
//   * A step-by-step interpreter (step / reset / state machine).
//   * A floor of memory tiles that can hold ints OR characters.
//   * 5 hand-tuned levels with allowed-instructions whitelists and
//     expected outbox arrays.
// =====================================================================

#include <vector>
#include <string>
#include <set>
#include <cstdint>

namespace HRM {

    // ---- Op codes ---------------------------------------------------
    enum class OpCode : int {
        INBOX = 0,
        OUTBOX,
        COPYFROM,
        COPYTO,
        ADD,
        SUB,
        BUMP_UP,           // BUMP+
        BUMP_DN,           // BUMP-
        JUMP,
        JUMP_IF_ZERO,
        JUMP_IF_NEGATIVE,
        NOP
    };

    // ---- Cell value (int or single character) -----------------------
    struct Value {
        bool empty;
        bool isChar;
        int  n;            // when isChar==true, n holds the unicode code point

        Value() : empty(true), isChar(false), n(0) {}

        static Value makeInt(int v) {
            Value x;
            x.empty = false;
            x.isChar = false;
            x.n = v;
            return x;
        }
        static Value makeChar(wchar_t c) {
            Value x;
            x.empty = false;
            x.isChar = true;
            x.n = (int)c;
            return x;
        }

        bool isZero()      const { return !empty && n == 0; }
        bool isNegative()  const { return !empty && !isChar && n < 0; }

        std::wstring toStr() const {
            if (empty) return L"";
            if (isChar) {
                std::wstring s;
                s.push_back((wchar_t)n);
                return s;
            }
            // std::to_wstring works on MSVC v14x.
            return std::to_wstring(n);
        }

        bool equals(const Value& o) const {
            if (empty != o.empty) return false;
            if (empty) return true;
            return isChar == o.isChar && n == o.n;
        }
    };

    // ---- Single instruction -----------------------------------------
    struct Instruction {
        OpCode op;
        int    arg;        // tile index for COPY*/ADD/SUB/BUMP, target line for JUMP*

        Instruction() : op(OpCode::NOP), arg(-1) {}
        Instruction(OpCode o) : op(o), arg(-1) {}
        Instruction(OpCode o, int a) : op(o), arg(a) {}

        // True if the op uses an argument.
        static bool needsArg(OpCode o) {
            switch (o) {
                case OpCode::COPYFROM: case OpCode::COPYTO:
                case OpCode::ADD:      case OpCode::SUB:
                case OpCode::BUMP_UP:  case OpCode::BUMP_DN:
                case OpCode::JUMP:     case OpCode::JUMP_IF_ZERO:
                case OpCode::JUMP_IF_NEGATIVE:
                    return true;
                default: return false;
            }
        }

        // True if arg of this op refers to a program line index.
        static bool argIsJumpTarget(OpCode o) {
            return o == OpCode::JUMP
                || o == OpCode::JUMP_IF_ZERO
                || o == OpCode::JUMP_IF_NEGATIVE;
        }

        static const wchar_t* opName(OpCode o) {
            switch (o) {
                case OpCode::INBOX:            return L"INBOX";
                case OpCode::OUTBOX:           return L"OUTBOX";
                case OpCode::COPYFROM:         return L"COPYFROM";
                case OpCode::COPYTO:           return L"COPYTO";
                case OpCode::ADD:              return L"ADD";
                case OpCode::SUB:              return L"SUB";
                case OpCode::BUMP_UP:          return L"BUMP+";
                case OpCode::BUMP_DN:          return L"BUMP-";
                case OpCode::JUMP:             return L"JUMP";
                case OpCode::JUMP_IF_ZERO:     return L"JUMP_IF_ZERO";
                case OpCode::JUMP_IF_NEGATIVE: return L"JUMP_IF_NEGATIVE";
                default:                       return L"NOP";
            }
        }

        std::wstring toString() const {
            std::wstring s = opName(op);
            if (needsArg(op)) {
                s += L" ";
                s += std::to_wstring(arg);
            }
            return s;
        }
    };

    // ---- Level description ------------------------------------------
    struct Level {
        int          id;
        std::wstring name;
        std::wstring description;
        std::wstring hint;

        std::vector<Value> inbox;          // input queue
        std::vector<Value> expectedOutbox; // exact match required

        int floorRows;
        int floorCols;
        std::vector<Value>        floorInitial; // size = rows*cols
        std::vector<std::wstring> floorLabels;  // size = rows*cols, label per tile

        std::set<OpCode> allowedOps;       // commands present in palette

        Level()
            : id(0), floorRows(5), floorCols(5) {}
    };

    // ---- Engine state -----------------------------------------------
    enum class State : int {
        Idle = 0,    // ready to run / can be edited
        Running,     // executing
        Halted,      // program finished naturally
        Error,       // runtime error (empty hand etc.)
        Won          // outbox matched expected
    };

    // ---- Where the worker is / where it last moved ------------------
    enum class Target : int {
        None = 0,
        Inbox,
        Outbox,
        Floor
    };

    // =================================================================
    // Engine — the actual HRM virtual machine.
    // Workflow:
    //     loadLevel(lvl);            // populates floor, inbox, expected
    //     setProgram(instructions);  // user's program from the listbox
    //     reset();                   // optional, setProgram already does
    //     while (engine.state() == State::Running ||
    //            engine.state() == State::Idle) {
    //         engine.step();
    //     }
    // =================================================================
    class Engine {
    public:
        Engine();

        void loadLevel(const Level& lvl);
        void setProgram(const std::vector<Instruction>& p);
        void reset();

        // Execute exactly one instruction. Returns true if a step
        // occurred, false if the engine is halted/won/errored or out
        // of program.
        bool step();

        // Compares current outbox against the level's expected outbox.
        // Updates state_ -> Won if matched (after expected length is
        // reached) or Error if outbox already diverged.
        void checkWin();

        // ----- accessors --------------------------------------------
        State                state()        const { return state_; }
        const std::wstring&  errorMsg()     const { return error_; }
        int                  pc()           const { return pc_; }
        int                  inboxIndex()   const { return inboxIndex_; }
        const Value&         hand()         const { return hand_; }
        bool                 hasHand()      const { return !hand_.empty; }
        const std::vector<Value>& floor()   const { return floor_; }
        const std::vector<Value>& outbox()  const { return outbox_; }
        const std::vector<Value>& inbox()   const { return level_.inbox; }
        const Level&         level()        const { return level_; }
        const std::vector<Instruction>& program() const { return program_; }

        // ----- animation hints --------------------------------------
        Target lastMoveTarget() const { return lastMove_; }
        int    lastMoveCell()   const { return lastMoveCell_; }
        int    workerCell()     const { return workerCell_; }

    private:
        Level                    level_;
        std::vector<Instruction> program_;
        std::vector<Value>       floor_;
        std::vector<Value>       outbox_;
        Value                    hand_;
        int                      pc_;
        int                      inboxIndex_;
        State                    state_;
        std::wstring             error_;
        int                      workerCell_;     // -1 inbox, -2 outbox, >=0 floor
        Target                   lastMove_;
        int                      lastMoveCell_;

        int  floorSize() const { return level_.floorRows * level_.floorCols; }
        bool checkTile(int idx, std::wstring& err) const;
        void fail(const std::wstring& e);
    };

    // =================================================================
    // LevelManager — built-in catalogue of 5 progressively harder
    // missions. Mirrors the structure of HRM but uses our own teaching
    // sequence.
    // =================================================================
    class LevelManager {
    public:
        static std::vector<Level> getAllLevels();
        static Level              getLevel(int id);
    };

} // namespace HRM
