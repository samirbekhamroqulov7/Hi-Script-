//
// GameCore.cpp — implementation of the unmanaged HRM engine and the
// 5-level catalogue. See GameCore.h for the documented public API.
//

#include "GameCore.h"

namespace HRM {

    // ===== Engine ====================================================

    Engine::Engine()
        : pc_(0), inboxIndex_(0), state_(State::Idle),
          workerCell_(-1), lastMove_(Target::None), lastMoveCell_(0)
    {
    }

    void Engine::loadLevel(const Level& lvl) {
        level_ = lvl;
        program_.clear();
        reset();
    }

    void Engine::setProgram(const std::vector<Instruction>& p) {
        program_ = p;
        reset();
    }

    void Engine::reset() {
        // Re-populate the floor from the level's initial layout.
        const int sz = floorSize();
        floor_.assign(sz, Value());
        for (int i = 0; i < (int)level_.floorInitial.size() && i < sz; ++i) {
            floor_[i] = level_.floorInitial[i];
        }

        outbox_.clear();
        hand_         = Value();
        pc_           = 0;
        inboxIndex_   = 0;
        state_        = State::Idle;
        error_.clear();
        workerCell_   = -1;
        lastMove_     = Target::None;
        lastMoveCell_ = 0;
    }

    void Engine::fail(const std::wstring& e) {
        error_ = e;
        state_ = State::Error;
    }

    bool Engine::checkTile(int idx, std::wstring& err) const {
        if (idx < 0 || idx >= floorSize()) {
            err = L"Bad tile index";
            return false;
        }
        return true;
    }

    bool Engine::step() {
        if (state_ == State::Halted ||
            state_ == State::Error  ||
            state_ == State::Won)
            return false;

        // Past the end of the program -> halt cleanly.
        if (pc_ < 0 || pc_ >= (int)program_.size()) {
            state_ = State::Halted;
            checkWin();
            return false;
        }

        Instruction ins = program_[pc_];
        state_ = State::Running;
        lastMove_ = Target::None;

        switch (ins.op) {
        case OpCode::INBOX: {
            if (inboxIndex_ >= (int)level_.inbox.size()) {
                // No more input -> end of program.
                state_ = State::Halted;
                checkWin();
                return false;
            }
            hand_ = level_.inbox[inboxIndex_++];
            workerCell_   = -1;
            lastMove_     = Target::Inbox;
            lastMoveCell_ = -1;
            ++pc_;
            break;
        }

        case OpCode::OUTBOX: {
            if (hand_.empty) { fail(L"Hand is empty (OUTBOX)"); return false; }
            outbox_.push_back(hand_);
            hand_         = Value();
            workerCell_   = -2;
            lastMove_     = Target::Outbox;
            lastMoveCell_ = -2;
            ++pc_;
            checkWin();
            if (state_ == State::Won || state_ == State::Error) return true;
            break;
        }

        case OpCode::COPYFROM: {
            std::wstring err;
            if (!checkTile(ins.arg, err)) { fail(err); return false; }
            const Value& tile = floor_[ins.arg];
            if (tile.empty) { fail(L"Tile is empty (COPYFROM)"); return false; }
            hand_         = tile;
            workerCell_   = ins.arg;
            lastMove_     = Target::Floor;
            lastMoveCell_ = ins.arg;
            ++pc_;
            break;
        }

        case OpCode::COPYTO: {
            std::wstring err;
            if (!checkTile(ins.arg, err)) { fail(err); return false; }
            if (hand_.empty) { fail(L"Hand is empty (COPYTO)"); return false; }
            floor_[ins.arg] = hand_;
            workerCell_   = ins.arg;
            lastMove_     = Target::Floor;
            lastMoveCell_ = ins.arg;
            ++pc_;
            break;
        }

        case OpCode::ADD: {
            std::wstring err;
            if (!checkTile(ins.arg, err)) { fail(err); return false; }
            if (hand_.empty) { fail(L"Hand is empty (ADD)"); return false; }
            const Value& tile = floor_[ins.arg];
            if (tile.empty) { fail(L"Tile is empty (ADD)"); return false; }
            if (hand_.isChar || tile.isChar) {
                fail(L"ADD does not work on characters");
                return false;
            }
            hand_.n      += tile.n;
            workerCell_   = ins.arg;
            lastMove_     = Target::Floor;
            lastMoveCell_ = ins.arg;
            ++pc_;
            break;
        }

        case OpCode::SUB: {
            std::wstring err;
            if (!checkTile(ins.arg, err)) { fail(err); return false; }
            if (hand_.empty) { fail(L"Hand is empty (SUB)"); return false; }
            const Value& tile = floor_[ins.arg];
            if (tile.empty) { fail(L"Tile is empty (SUB)"); return false; }
            if (hand_.isChar != tile.isChar) {
                fail(L"SUB cannot mix int and char");
                return false;
            }
            int diff = hand_.n - tile.n;
            hand_         = Value::makeInt(diff);
            workerCell_   = ins.arg;
            lastMove_     = Target::Floor;
            lastMoveCell_ = ins.arg;
            ++pc_;
            break;
        }

        case OpCode::BUMP_UP: {
            std::wstring err;
            if (!checkTile(ins.arg, err)) { fail(err); return false; }
            Value& tile = floor_[ins.arg];
            if (tile.empty) { fail(L"Tile is empty (BUMP+)"); return false; }
            if (tile.isChar) { fail(L"BUMP+ does not work on characters"); return false; }
            tile.n      += 1;
            hand_         = tile;
            workerCell_   = ins.arg;
            lastMove_     = Target::Floor;
            lastMoveCell_ = ins.arg;
            ++pc_;
            break;
        }

        case OpCode::BUMP_DN: {
            std::wstring err;
            if (!checkTile(ins.arg, err)) { fail(err); return false; }
            Value& tile = floor_[ins.arg];
            if (tile.empty) { fail(L"Tile is empty (BUMP-)"); return false; }
            if (tile.isChar) { fail(L"BUMP- does not work on characters"); return false; }
            tile.n      -= 1;
            hand_         = tile;
            workerCell_   = ins.arg;
            lastMove_     = Target::Floor;
            lastMoveCell_ = ins.arg;
            ++pc_;
            break;
        }

        case OpCode::JUMP: {
            if (ins.arg < 0 || ins.arg >= (int)program_.size()) {
                fail(L"JUMP target out of range");
                return false;
            }
            pc_ = ins.arg;
            break;
        }

        case OpCode::JUMP_IF_ZERO: {
            if (hand_.empty) { fail(L"Hand is empty (JUMP_IF_ZERO)"); return false; }
            if (hand_.isZero()) {
                if (ins.arg < 0 || ins.arg >= (int)program_.size()) {
                    fail(L"JUMP target out of range");
                    return false;
                }
                pc_ = ins.arg;
            } else {
                ++pc_;
            }
            break;
        }

        case OpCode::JUMP_IF_NEGATIVE: {
            if (hand_.empty) { fail(L"Hand is empty (JUMP_IF_NEGATIVE)"); return false; }
            if (hand_.isNegative()) {
                if (ins.arg < 0 || ins.arg >= (int)program_.size()) {
                    fail(L"JUMP target out of range");
                    return false;
                }
                pc_ = ins.arg;
            } else {
                ++pc_;
            }
            break;
        }

        case OpCode::NOP:
        default:
            ++pc_;
            break;
        }

        return true;
    }

    void Engine::checkWin() {
        const std::vector<Value>& expected = level_.expectedOutbox;

        // Diverged early?
        for (size_t i = 0; i < outbox_.size() && i < expected.size(); ++i) {
            if (!outbox_[i].equals(expected[i])) {
                fail(L"Outbox does not match expected output.");
                return;
            }
        }

        if (outbox_.size() < expected.size()) {
            // Not finished yet -> keep running.
            return;
        }

        if (outbox_.size() > expected.size()) {
            fail(L"Outbox has too many items.");
            return;
        }

        state_ = State::Won;
    }

    // ===== LevelManager ==============================================

    static std::set<OpCode> allOps() {
        std::set<OpCode> s;
        s.insert(OpCode::INBOX);
        s.insert(OpCode::OUTBOX);
        s.insert(OpCode::COPYFROM);
        s.insert(OpCode::COPYTO);
        s.insert(OpCode::ADD);
        s.insert(OpCode::SUB);
        s.insert(OpCode::BUMP_UP);
        s.insert(OpCode::BUMP_DN);
        s.insert(OpCode::JUMP);
        s.insert(OpCode::JUMP_IF_ZERO);
        s.insert(OpCode::JUMP_IF_NEGATIVE);
        return s;
    }

    std::vector<Level> LevelManager::getAllLevels() {
        std::vector<Level> levels;

        // ----- Level 1: Mail Room (basic copy from inbox to outbox)
        {
            Level l;
            l.id = 1;
            l.name        = L"1. Mail Room";
            l.description = L"Take all 3 items from INBOX and put them in OUTBOX.";
            l.hint        = L"Use INBOX to grab a value, OUTBOX to deliver it. Repeat 3 times.";
            l.inbox.push_back(Value::makeInt(7));
            l.inbox.push_back(Value::makeInt(3));
            l.inbox.push_back(Value::makeInt(5));
            l.expectedOutbox = l.inbox;
            l.floorRows = 3; l.floorCols = 3;
            l.floorInitial.assign(9, Value());
            l.floorLabels.assign(9, std::wstring());
            l.allowedOps.insert(OpCode::INBOX);
            l.allowedOps.insert(OpCode::OUTBOX);
            levels.push_back(l);
        }

        // ----- Level 2: Reverse pairs (uses floor as memory)
        {
            Level l;
            l.id = 2;
            l.name        = L"2. Reverse";
            l.description = L"Take 2 numbers from INBOX, output them in REVERSE order. Use the floor as memory!";
            l.hint        = L"INBOX, COPYTO 0, INBOX, OUTBOX, COPYFROM 0, OUTBOX, JUMP 0 (loop).";
            int seed1[] = { 2, 8, 1, 5, 9, 3 };
            for (int v : seed1) l.inbox.push_back(Value::makeInt(v));
            int exp1[]  = { 8, 2, 5, 1, 3, 9 };
            for (int v : exp1) l.expectedOutbox.push_back(Value::makeInt(v));
            l.floorRows = 3; l.floorCols = 3;
            l.floorInitial.assign(9, Value());
            l.floorLabels.assign(9, std::wstring());
            l.floorLabels[0] = L"tmp";
            l.allowedOps.insert(OpCode::INBOX);
            l.allowedOps.insert(OpCode::OUTBOX);
            l.allowedOps.insert(OpCode::COPYFROM);
            l.allowedOps.insert(OpCode::COPYTO);
            l.allowedOps.insert(OpCode::JUMP);
            levels.push_back(l);
        }

        // ----- Level 3: Zero Exterminator (filter out zeros)
        {
            Level l;
            l.id = 3;
            l.name        = L"3. Zero Exterminator";
            l.description = L"Send only NON-ZERO numbers to OUTBOX. Discard zeros.";
            l.hint        = L"After INBOX, use JUMP_IF_ZERO to skip the OUTBOX.";
            int seed[] = { 5, 0, 3, 0, 0, 7, 2 };
            for (int v : seed) l.inbox.push_back(Value::makeInt(v));
            int exp[]  = { 5, 3, 7, 2 };
            for (int v : exp) l.expectedOutbox.push_back(Value::makeInt(v));
            l.floorRows = 3; l.floorCols = 3;
            l.floorInitial.assign(9, Value());
            l.floorLabels.assign(9, std::wstring());
            l.allowedOps.insert(OpCode::INBOX);
            l.allowedOps.insert(OpCode::OUTBOX);
            l.allowedOps.insert(OpCode::JUMP);
            l.allowedOps.insert(OpCode::JUMP_IF_ZERO);
            l.allowedOps.insert(OpCode::JUMP_IF_NEGATIVE);
            levels.push_back(l);
        }

        // ----- Level 4: Multiplier x4 (only ADD allowed)
        {
            Level l;
            l.id = 4;
            l.name        = L"4. Multiplier x4";
            l.description = L"Multiply each input by 4 and output it. ADD only -- no SUB.";
            l.hint        = L"COPYTO 0, ADD 0 (=> 2n), ADD 0 (=> 3n), ADD 0 (=> 4n), OUTBOX.";
            int seed[] = { 3, 0, 7, 2, 5 };
            for (int v : seed) l.inbox.push_back(Value::makeInt(v));
            int exp[]  = { 12, 0, 28, 8, 20 };
            for (int v : exp) l.expectedOutbox.push_back(Value::makeInt(v));
            l.floorRows = 3; l.floorCols = 3;
            l.floorInitial.assign(9, Value());
            l.floorLabels.assign(9, std::wstring());
            l.floorLabels[0] = L"tmp";
            l.allowedOps.insert(OpCode::INBOX);
            l.allowedOps.insert(OpCode::OUTBOX);
            l.allowedOps.insert(OpCode::COPYFROM);
            l.allowedOps.insert(OpCode::COPYTO);
            l.allowedOps.insert(OpCode::ADD);
            l.allowedOps.insert(OpCode::JUMP);
            levels.push_back(l);
        }

        // ----- Level 5: Maximum of two (full instruction set)
        {
            Level l;
            l.id = 5;
            l.name        = L"5. The Maximum";
            l.description = L"For every PAIR of inputs, output the larger one.";
            l.hint        = L"Save first to tile 0, second to tile 1. SUB 0 -> sign tells you which was bigger. JUMP_IF_NEGATIVE -> first was bigger (output COPYFROM 0); else second was bigger or equal (output COPYFROM 1).";
            int seed[] = { 3, 7, 4, 1, 6, 6, 9, 2, 5, 8 };
            for (int v : seed) l.inbox.push_back(Value::makeInt(v));
            int exp[]  = { 7, 4, 6, 9, 8 };
            for (int v : exp) l.expectedOutbox.push_back(Value::makeInt(v));
            l.floorRows = 3; l.floorCols = 3;
            l.floorInitial.assign(9, Value());
            l.floorLabels.assign(9, std::wstring());
            l.floorLabels[0] = L"a";
            l.floorLabels[1] = L"b";
            l.allowedOps = allOps();
            levels.push_back(l);
        }

        return levels;
    }

    Level LevelManager::getLevel(int id) {
        std::vector<Level> all = getAllLevels();
        for (size_t i = 0; i < all.size(); ++i) {
            if (all[i].id == id) return all[i];
        }
        return all.front();
    }

} // namespace HRM
