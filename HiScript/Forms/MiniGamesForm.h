#pragma once
// =============================================================
// Hi Script! — обучающие мини-игры по программированию.
// Добавлены 7 игровых направлений, вдохновлённых популярными
// programming games: CodeCombat, Human Resource Machine,
// CodinGame, Screeps, TIS-100 / Shenzhen I/O, while True: learn(),
// Bitburner. Контент генерируется оригинально: 1050+ заданий
// на выбранную связку «игровой режим + язык программирования».
// =============================================================

#include "../Controls/NeonButton.h"
#include "../Data/PlayerProgress.h"
#include "../Services/SoundService.h"
#include "../Theme.h"
#include "../Localization/LocalizationManager.h"
#include "LevelSelectForm.h"
#include "../MiniGames/BinaryMaster/BinaryForm.h"
#include "../MiniGames/RobotInterpreter/RobotForm.h"

namespace HiScript {

    using namespace System;
    using namespace System::Collections::Generic;
    using namespace System::Drawing;
    using namespace System::Drawing::Drawing2D;
    using namespace System::Drawing::Text;
    using namespace System::Windows::Forms;
    using namespace BinaryMaster;
    using namespace RobotInterpreter;

    public ref class MiniGameQuestion sealed {
    public:
        String^ Mode;
        String^ Prompt;
        String^ World;
        String^ Code;
        String^ SuccessText;
        String^ FailText;
        array<String^>^ Options;
        int Answer;
        String^ Explanation;
    };

    public ref class MiniGamesForm : public System::Windows::Forms::Form
    {
    public:
        MiniGamesForm(void) { InitializeComponent();
            AppIcon::ApplyToForm(this); }

        MiniGamesForm(PlayerProgress^ pp) {
            _pp = pp;
            _selectedGame = "";
            _selectedLanguage = "";
            _round = 0;
            _score = 0;
            _answered = false;
            _finished = false;
            _maxRounds = 6;
            _lastGainedXp = 0;
            _lastGainedCoins = 0;
            _rng = gcnew Random(Environment::TickCount);
            _questions = gcnew List<MiniGameQuestion^>();

            InitializeComponent();
            LocalizationManager::RegisterForm(this, gcnew System::Action(this, &MiniGamesForm::RefreshForLocale));
            ApplyTheme();
            ShowGameSelect();
        }

    protected:
        ~MiniGamesForm() {
            LocalizationManager::UnregisterForm(this);
            if (components) delete components;
        }

        virtual void OnPaint(PaintEventArgs^ e) override {
            Form::OnPaint(e);
            Graphics^ g = e->Graphics;
            g->SmoothingMode = SmoothingMode::AntiAlias;
            g->TextRenderingHint = TextRenderingHint::ClearTypeGridFit;

            LinearGradientBrush^ bg = gcnew LinearGradientBrush(
                ClientRectangle, Theme::Background, Theme::BackgroundAlt,
                LinearGradientMode::ForwardDiagonal);
            g->FillRectangle(bg, ClientRectangle);
            delete bg;

            DrawGlow(g, Rectangle(-100, -80, 300, 300), Theme::AccentPrimary, 42);
            DrawGlow(g, Rectangle(ClientSize.Width - 220, 70, 360, 360), Theme::AccentPurple, 28);
            DrawGlow(g, Rectangle(ClientSize.Width / 2 - 180, ClientSize.Height - 180, 420, 250), Theme::AccentBlue, 20);

            Rectangle shell(24, 92, Math::Max(10, ClientSize.Width - 48), Math::Max(10, ClientSize.Height - 178));
            GraphicsPath^ shellPath = RoundedRect(shell, 24);
            SolidBrush^ shellBrush = gcnew SolidBrush(Color::FromArgb(178, Theme::Panel.R, Theme::Panel.G, Theme::Panel.B));
            Pen^ shellPen = gcnew Pen(Color::FromArgb(135, Theme::AccentPrimary.R, Theme::AccentPrimary.G, Theme::AccentPrimary.B), 1.4f);
            g->FillPath(shellBrush, shellPath);
            g->DrawPath(shellPen, shellPath);
            delete shellPen;
            delete shellBrush;
            delete shellPath;
        }

        virtual void OnResize(EventArgs^ e) override {
            Form::OnResize(e);
            LayoutGame();
            Invalidate();
        }

    private:
        PlayerProgress^ _pp;
        List<MiniGameQuestion^>^ _questions;
        Random^ _rng;
        String^ _selectedGame;
        String^ _selectedLanguage;
        int _round;
        int _score;
        int _maxRounds;
        int _lastGainedXp;
        int _lastGainedCoins;
        bool _answered;
        bool _finished;

        System::ComponentModel::IContainer^ components;
        System::Windows::Forms::Label^ _title;
        System::Windows::Forms::Label^ _subtitle;
        System::Windows::Forms::FlowLayoutPanel^ _languagePanel;
        System::Windows::Forms::Label^ _mode;
        System::Windows::Forms::Label^ _progress;
        System::Windows::Forms::Label^ _prompt;
        System::Windows::Forms::Label^ _world;
        System::Windows::Forms::TextBox^ _code;
        System::Windows::Forms::TextBox^ _answerInput;
        System::Windows::Forms::Label^ _feedback;
        HiScript::NeonButton^ _option1;
        HiScript::NeonButton^ _option2;
        HiScript::NeonButton^ _option3;
        HiScript::NeonButton^ _option4;
        HiScript::NeonButton^ _btnNext;
        HiScript::NeonButton^ _btnBack;

        static GraphicsPath^ RoundedRect(Rectangle r, int radius) {
            GraphicsPath^ p = gcnew GraphicsPath();
            int d = radius * 2;
            if (d <= 0) { p->AddRectangle(r); return p; }
            p->AddArc(r.X, r.Y, d, d, 180, 90);
            p->AddArc(r.Right - d, r.Y, d, d, 270, 90);
            p->AddArc(r.Right - d, r.Bottom - d, d, d, 0, 90);
            p->AddArc(r.X, r.Bottom - d, d, d, 90, 90);
            p->CloseFigure();
            return p;
        }

        static void DrawGlow(Graphics^ g, Rectangle r, Color c, int alpha) {
            GraphicsPath^ p = gcnew GraphicsPath();
            p->AddEllipse(r);
            PathGradientBrush^ brush = gcnew PathGradientBrush(p);
            brush->CenterColor = Color::FromArgb(alpha, c.R, c.G, c.B);
            brush->SurroundColors = gcnew array<Color> { Color::FromArgb(0, c.R, c.G, c.B) };
            g->FillPath(brush, p);
            delete brush;
            delete p;
        }

        bool IsRu() {
            String^ c = LocalizationManager::CurrentCode;
            return !String::IsNullOrEmpty(c) && c->StartsWith("ru", StringComparison::OrdinalIgnoreCase);
        }

        array<String^>^ GameIds() {
            return gcnew array<String^> {
                "codecombat", "hrm", "binary", "robot"
            };
        }

        String^ GameTitle(String^ id) {
            if (id == "codecombat") return "CodeCombat";
            if (id == "hrm") return "Human Resource Machine";
            if (id == "binary") return "Binary Master";
            if (id == "life") return "Conway's Game of Life";
            if (id == "genetic") return "Genetic Dots";
            if (id == "robot") return "Robot Interpreter";
            if (id == "rpg") return "Terminal RPG";
            return id;
        }

        String^ GameIcon(String^ id) {
            if (id == "codecombat") return L"⚔️";
            if (id == "hrm") return L"🏢";
            if (id == "binary") return L"💾";
            if (id == "life") return L"🧬";
            if (id == "genetic") return L"🔬";
            if (id == "robot") return L"🤖";
            if (id == "rpg") return L"🎮";
            return L"🎮";
        }

        Color GameColor(String^ id) {
            if (id == "codecombat") return Theme::AccentGold;
            if (id == "hrm") return Color::FromArgb(255, 148, 77);
            if (id == "binary") return Color::FromArgb(100, 200, 255);
            if (id == "life") return Color::FromArgb(120, 255, 120);
            if (id == "genetic") return Color::FromArgb(255, 100, 200);
            if (id == "robot") return Theme::AccentPurple;
            if (id == "rpg") return Theme::AccentGold;
            return Theme::AccentPrimary;
        }

        String^ GameDescription(String^ id) {
            bool ru = IsRu();
            if (id == "codecombat") return ru ? L"RPG-бои: управляй героем кодом, изучай Python, JS и Lua." : L"RPG battles: control a hero with code and learn Python, JS and Lua.";
            if (id == "hrm") return ru ? L"Офисная логика: блоки команд, очереди, циклы и условия." : L"Office logic: command blocks, queues, loops and conditions.";
            if (id == "binary") return ru ? L"Двоичная математика: конвертация чисел, битовые операции." : L"Binary math: number conversion, bitwise operations.";
            if (id == "life") return ru ? L"Игра Жизнь Конвея: клеточный автомат, эволюция паттернов." : L"Conway's Game of Life: cellular automaton, pattern evolution.";
            if (id == "genetic") return ru ? L"Генетический алгоритм: эволюция точек к цели." : L"Genetic algorithm: dots evolving towards a goal.";
            if (id == "robot") return ru ? L"Интерпретатор команд: программируй движение робота." : L"Command interpreter: program robot movement.";
            if (id == "rpg") return ru ? L"Текстовая RPG: приключения в терминале." : L"Terminal RPG: text-based adventure.";
            return "";
        }

        String^ GameDifficulty(String^ id) {
            bool ru = IsRu();
            if (id == "codecombat") return ru ? L"абсолютные новички" : L"absolute beginners";
            if (id == "hrm") return ru ? L"новички / логика" : L"beginners / logic";
            if (id == "binary") return ru ? L"новички / математика" : L"beginners / math";
            if (id == "life") return ru ? L"средний / алгоритмы" : L"intermediate / algorithms";
            if (id == "genetic") return ru ? L"продвинутый / AI" : L"advanced / AI";
            if (id == "robot") return ru ? L"средний / интерпретаторы" : L"intermediate / interpreters";
            if (id == "rpg") return ru ? L"новички / игры" : L"beginners / games";
            return "";
        }

        array<String^>^ GameLanguageIds(String^ /*gameId*/) {
            return gcnew array<String^> {
                "cpp", "python", "java", "javascript", "typescript",
                "swift", "kotlin", "flutter", "go", "php", "lua", "asm", "visual"
            };
        }

        String^ LangName(String^ id) {
            if (id == "cpp") return "C++";
            if (id == "python") return "Python";
            if (id == "java") return "Java";
            if (id == "javascript") return "JavaScript";
            if (id == "typescript") return "TypeScript";
            if (id == "swift") return "Swift";
            if (id == "kotlin") return "Kotlin";
            if (id == "flutter") return "Flutter/Dart";
            if (id == "go") return "Go";
            if (id == "php") return "PHP";
            if (id == "lua") return "Lua";
            if (id == "asm") return "ASM";
            if (id == "visual") return IsRu() ? L"Визуальные блоки" : L"Visual Blocks";
            return id;
        }

        String^ LangIcon(String^ id) {
            if (id == "cpp") return L"⚙️";
            if (id == "python") return L"🐍";
            if (id == "java") return L"☕";
            if (id == "javascript") return L"JS";
            if (id == "typescript") return L"TS";
            if (id == "swift") return L"🦅";
            if (id == "kotlin") return L"🟣";
            if (id == "flutter") return L"💙";
            if (id == "go") return L"🐹";
            if (id == "php") return L"🐘";
            if (id == "lua") return L"🌙";
            if (id == "asm") return L"⚡";
            if (id == "visual") return L"🧩";
            return L"💻";
        }

        Color LangColor(String^ id) {
            if (id == "lua") return Color::FromArgb(0, 95, 170);
            if (id == "asm") return Color::FromArgb(185, 205, 225);
            if (id == "visual") return Color::FromArgb(170, 130, 255);
            return Theme::GetLanguageColor(id);
        }

        String^ PrintSyntax(String^ id, String^ text) {
            if (id == "python") return "print(\"" + text + "\")";
            if (id == "java") return "System.out.println(\"" + text + "\");";
            if (id == "javascript" || id == "typescript") return "console.log(\"" + text + "\");";
            if (id == "swift") return "print(\"" + text + "\")";
            if (id == "kotlin") return "println(\"" + text + "\")";
            if (id == "flutter") return "print(\"" + text + "\");";
            if (id == "go") return "fmt.Println(\"" + text + "\")";
            if (id == "php") return "echo \"" + text + "\";";
            if (id == "lua") return "print(\"" + text + "\")";
            if (id == "asm") return "OUT \"" + text + "\"";
            if (id == "visual") return "SHOW \"" + text + "\"";
            return "std::cout << \"" + text + "\";";
        }

        String^ VarSyntax(String^ id, int n) {
            String^ value = n.ToString();
            if (id == "python") return "score = " + value;
            if (id == "java") return "int score = " + value + ";";
            if (id == "javascript") return "let score = " + value + ";";
            if (id == "typescript") return "let score: number = " + value + ";";
            if (id == "swift") return "var score = " + value;
            if (id == "kotlin") return "var score = " + value;
            if (id == "flutter") return "int score = " + value + ";";
            if (id == "go") return "score := " + value;
            if (id == "php") return "$score = " + value + ";";
            if (id == "lua") return "local score = " + value;
            if (id == "asm") return "MOV SCORE, " + value;
            if (id == "visual") return "SET score TO " + value;
            return "int score = " + value + ";";
        }

        String^ ArraySyntax(String^ id) {
            if (id == "python") return "nums = [1, 2, 3]";
            if (id == "java") return "int[] nums = {1, 2, 3};";
            if (id == "javascript") return "let nums = [1, 2, 3];";
            if (id == "typescript") return "let nums: number[] = [1, 2, 3];";
            if (id == "swift") return "let nums = [1, 2, 3]";
            if (id == "kotlin") return "val nums = listOf(1, 2, 3)";
            if (id == "flutter") return "final nums = [1, 2, 3];";
            if (id == "go") return "nums := []int{1, 2, 3}";
            if (id == "php") return "$nums = [1, 2, 3];";
            if (id == "lua") return "nums = {1, 2, 3}";
            if (id == "asm") return "DATA nums: 1, 2, 3";
            if (id == "visual") return "LIST nums = [1, 2, 3]";
            return "int nums[] = {1, 2, 3};";
        }

        String^ IfSyntax(String^ id) {
            if (id == "python") return "if score >= 100:";
            if (id == "swift" || id == "kotlin") return "if score >= 100 {";
            if (id == "go") return "if score >= 100 {";
            if (id == "lua") return "if score >= 100 then";
            if (id == "asm") return "CMP SCORE, 100\nJGE WIN";
            if (id == "visual") return "IF score >= 100 THEN";
            return "if (score >= 100) {";
        }

        String^ LoopSyntax(String^ id, int count) {
            String^ n = count.ToString();
            if (id == "python") return "for i in range(" + n + "):";
            if (id == "java") return "for (int i = 0; i < " + n + "; i++) {";
            if (id == "javascript" || id == "typescript") return "for (let i = 0; i < " + n + "; i++) {";
            if (id == "swift") return "for i in 0..<" + n + " {";
            if (id == "kotlin") return "repeat(" + n + ") {";
            if (id == "flutter") return "for (var i = 0; i < " + n + "; i++) {";
            if (id == "go") return "for i := 0; i < " + n + "; i++ {";
            if (id == "php") return "for ($i = 0; $i < " + n + "; $i++) {";
            if (id == "lua") return "for i = 1, " + n + " do";
            if (id == "asm") return "MOV C, " + n + "\nLOOP:";
            if (id == "visual") return "REPEAT " + n + " TIMES";
            return "for (int i = 0; i < " + n + "; i++) {";
        }

        String^ OutputCode(String^ id, int a, int b) {
            String^ sa = a.ToString();
            String^ sb = b.ToString();
            String^ expr = "(" + sa + " + " + sb + ") * 2";
            if (id == "python") return "x = " + sa + "\ny = " + sb + "\nprint((x + y) * 2)";
            if (id == "php") return "$x = " + sa + ";\n$y = " + sb + ";\necho ($x + $y) * 2;";
            if (id == "go") return "x := " + sa + "\ny := " + sb + "\nfmt.Println((x + y) * 2)";
            if (id == "swift" || id == "kotlin") return "var x = " + sa + "\nvar y = " + sb + "\nprint((x + y) * 2)";
            if (id == "java") return "int x = " + sa + ";\nint y = " + sb + ";\nSystem.out.println((x + y) * 2);";
            if (id == "cpp") return "int x = " + sa + ";\nint y = " + sb + ";\nstd::cout << (x + y) * 2;";
            if (id == "lua") return "local x = " + sa + "\nlocal y = " + sb + "\nprint((x + y) * 2)";
            if (id == "asm") return "MOV A, " + sa + "\nADD A, " + sb + "\nMUL A, 2\nOUT A";
            if (id == "visual") return "SET x TO " + sa + "\nSET y TO " + sb + "\nSHOW (x + y) * 2";
            return "let x = " + sa + ";\nlet y = " + sb + ";\nconsole.log(" + expr + ");";
        }

        String^ GameMission(String^ gameId, int i, String^ lname) {
            bool ru = IsRu();
            int level = (i % 30) + 1;
            String^ levelText = level.ToString();
            String^ roomText = ((i % 9) + 1).ToString();
            if (gameId == "codecombat") return ru ? L"Подземелье " + levelText + L": герой выполняет команду на " + lname + L"." : L"Dungeon " + levelText + L": the hero follows a " + lname + L" command.";
            if (gameId == "hrm") return ru ? L"Этаж " + levelText + L": офисный робот сортирует входящие данные." : L"Floor " + levelText + L": the office robot sorts incoming data.";
            if (gameId == "codingame") return ru ? L"Арена " + levelText + L": бот должен ответить за один ход." : L"Arena " + levelText + L": the bot must answer in one turn.";
            if (gameId == "screeps") return ru ? L"Комната W" + levelText + L"N" + roomText + L": крип управляет энергией базы." : L"Room W" + levelText + L"N" + roomText + L": a creep manages base energy.";
            if (gameId == "lowlevel") return ru ? L"Плата " + levelText + L": регистры ограничены, инструкции дороги." : L"Board " + levelText + L": registers are limited and instructions are expensive.";
            if (gameId == "whiletrue") return ru ? L"Эксперимент " + levelText + L": агент учится на данных." : L"Experiment " + levelText + L": the agent learns from data.";
            if (gameId == "bitburner") return ru ? L"Сервер node-" + levelText + L": скрипт автоматизирует сеть." : L"Server node-" + levelText + L": the script automates the network.";
            return lname;
        }

        String^ ModeName(String^ gameId, String^ ruName, String^ enName) {
            return GameIcon(gameId) + " " + (IsRu() ? ruName : enName);
        }

        String^ ActionSnippet(String^ langId, String^ action, String^ target) {
            String^ arg = String::IsNullOrEmpty(target) ? "" : "\"" + target + "\"";
            if (langId == "python") return String::IsNullOrEmpty(arg) ? action + "()" : action + "(" + arg + ")";
            if (langId == "lua") return String::IsNullOrEmpty(arg) ? action + "()" : action + "(" + arg + ")";
            if (langId == "asm") return String::IsNullOrEmpty(target) ? action->ToUpperInvariant() : action->ToUpperInvariant() + " " + target->ToUpperInvariant();
            if (langId == "visual") return String::IsNullOrEmpty(target) ? L"БЛОК: " + action : L"БЛОК: " + action + L" → " + target;
            return String::IsNullOrEmpty(arg) ? action + "();" : action + "(" + arg + ");";
        }

        String^ VisualWorld(String^ gameId, int i) {
            int a = (i % 9) + 1;
            int b = ((i * 2) % 7) + 2;
            if (gameId == "codecombat") {
                int style = i % 5;
                if (style == 0) {
                    return L"QUEST: Crystal Gate\n"
                           L"╔════════════════╗\n"
                           L"║ 🧙  ·  💎  🚪  ║\n"
                           L"║ ##  ·  👹  ·  ║\n"
                           L"║ 🔑  ·  ·  🏁  ║\n"
                           L"╚════════════════╝\nHP: " + (70 + a).ToString() + L"  Mana: " + (20 + b).ToString() + L"  XP:+" + (10 + i % 20).ToString();
                }
                if (style == 1) {
                    return L"QUEST: Forest Loop\n"
                           L"╔════════════════╗\n"
                           L"║ 🌲  💎  🌲  💎 ║\n"
                           L"║ 🧙  ·  ·   👹 ║\n"
                           L"║ 🌲  💎  🚪  🏁 ║\n"
                           L"╚════════════════╝\nGoal: collect all gems with a loop";
                }
                if (style == 2) {
                    return L"QUEST: Ogre Bridge\n"
                           L"╔════════════════╗\n"
                           L"║ 🧙  ══  👹  🏁 ║\n"
                           L"║ 💧  ##  ##  🔥 ║\n"
                           L"║ 🛡️  ·   🔑  🚪 ║\n"
                           L"╚════════════════╝\nHP: " + (55 + a).ToString() + L"  Shield: ready";
                }
                if (style == 3) {
                    return L"QUEST: Desert Patrol\n"
                           L"╔════════════════╗\n"
                           L"║ 🐍  ·  🧙  ·  ║\n"
                           L"║ 💎  ##  💎  👹 ║\n"
                           L"║ ·   🔥  ·   🏁 ║\n"
                           L"╚════════════════╝\nGoal: survive and collect treasure";
                }
                return L"QUEST: Mountain Rescue\n"
                       L"╔════════════════╗\n"
                       L"║ 🧙  ·  🧑‍🚀  ## ║\n"
                       L"║ 💎  👹  ·   🔑 ║\n"
                       L"║ 🚪  ·   ·   🏁 ║\n"
                       L"╚════════════════╝\nGoal: complete the missing code fragment";
            }
            if (gameId == "hrm") {
                return L"INBOX  [" + a.ToString() + L", " + b.ToString() + L", ...]\n"
                       L"        ↓\n"
                       L"   🤵  FLOOR: [0]=_ [1]=_ [2]=_\n"
                       L"        ↓\n"
                       L"OUTBOX []\nACC: empty";
            }
            if (gameId == "codingame") {
                return L"ARENA TICK " + ((i % 99) + 1).ToString() + L"\n"
                       L"┌────────────┐\n"
                       L"│ 🤖 · · ⚑ · │\n"
                       L"│ · ██ · · 👾│\n"
                       L"│ · · 💠 · · │\n"
                       L"└────────────┘\nInput: x y enemyX enemyY";
            }
            if (gameId == "screeps") {
                return L"ROOM W" + a.ToString() + L"N" + b.ToString() + L"\n"
                       L"┌────────────┐\n"
                       L"│ ⛏️ source  │\n"
                       L"│   🧬 creep │\n"
                       L"│ 🏠 spawn ⚙ │\n"
                       L"└────────────┘\nEnergy: " + (120 + i % 80).ToString() + L"/300";
            }
            if (gameId == "lowlevel") {
                return L"RETRO BOARD\n"
                       L"REG A=" + a.ToString() + L"  B=" + b.ToString() + L"  C=0\n"
                       L"MEM [0]=" + a.ToString() + L" [1]=" + b.ToString() + L" [2]=_\n"
                       L"BUS: IN → ALU → OUT\n"
                       L"Goal: минимизировать инструкции";
            }
            if (gameId == "whiletrue") {
                return L"DATA LAB\n"
                       L"📦 raw.csv → 🧹 clean → ✂ split\n"
                       L"              ↓\n"
                       L"          🤖 model → 📈 metric\n"
                       L"samples=" + (200 + i).ToString() + L"  features=" + ((i % 6) + 3).ToString();
            }
            if (gameId == "bitburner") {
                return L"root@home:~$ scan\n"
                       L"home ─ n00dles ─ foodnstuff ─ sigma-cosmetics\n"
                       L"target: n00dles\n"
                       L"money=" + (50000 + i * 100).ToString() + L"  security=" + (10 + i % 5).ToString() + L"  RAM=8GB";
            }
            return L"QUIZ MODE";
        }

        MiniGameQuestion^ Q(String^ mode, String^ prompt, String^ code,
                            array<String^>^ options, int answer, String^ explanation) {
            MiniGameQuestion^ q = gcnew MiniGameQuestion();
            q->Mode = mode;
            q->Prompt = prompt;
            q->World = "";
            q->Code = code;
            q->SuccessText = "";
            q->FailText = "";
            q->Options = options;
            q->Answer = answer;
            q->Explanation = explanation;
            return q;
        }

        void ShuffleQuestionOptions(MiniGameQuestion^ q) {
            if (q == nullptr || q->Options == nullptr) return;
            for (int i = q->Options->Length - 1; i > 0; i--) {
                int j = _rng->Next(i + 1);
                String^ tmp = q->Options[i];
                q->Options[i] = q->Options[j];
                q->Options[j] = tmp;
                if (q->Answer == i) q->Answer = j;
                else if (q->Answer == j) q->Answer = i;
            }
        }

        void AddQuestion(List<MiniGameQuestion^>^ list, MiniGameQuestion^ q) {
            if (q != nullptr && q->Mode != nullptr && !q->Mode->Contains(L"Код-квест") && !q->Mode->Contains("Code Quest")) {
                ShuffleQuestionOptions(q);
            }
            list->Add(q);
        }

        String^ HeroCall(String^ langId, String^ action, String^ target, bool variableTarget) {
            String^ arg = "";
            if (!String::IsNullOrEmpty(target)) arg = variableTarget ? target : "\"" + target + "\"";
            if (langId == "python") return String::IsNullOrEmpty(arg) ? "hero." + action + "()" : "hero." + action + "(" + arg + ")";
            if (langId == "lua") return String::IsNullOrEmpty(arg) ? "hero:" + action + "()" : "hero:" + action + "(" + arg + ")";
            if (langId == "asm") return String::IsNullOrEmpty(arg) ? action->ToUpperInvariant() : action->ToUpperInvariant() + " " + target->ToUpperInvariant();
            if (langId == "visual") return String::IsNullOrEmpty(target) ? L"ГЕРОЙ: " + action : L"ГЕРОЙ: " + action + L" → " + target;
            return String::IsNullOrEmpty(arg) ? "hero." + action + "();" : "hero." + action + "(" + arg + ");";
        }

        String^ CodeCombatProgram(String^ langId, int kind) {
            if (langId == "cpp") {
                String^ body = kind == 0 ? "    hero.say(\"start\");\n    ____\n    hero.moveRight();" :
                    kind == 1 ? "    Enemy enemy = hero.findNearestEnemy();\n    if (enemy.exists()) {\n        ____\n    }" :
                    kind == 2 ? "    Item key = hero.findNearestItem();\n    if (key.exists()) {\n        ____\n        hero.openDoor();\n    }" :
                    kind == 3 ? "    auto gems = hero.findItems();\n    for (auto gem : gems) {\n        ____\n    }" :
                    kind == 4 ? "    if (hero.health < 40) {\n        ____\n    } else {\n        hero.attack(enemy);\n    }" :
                    kind == 5 ? "    Door door = hero.findNearestDoor();\n    if (hero.hasKey()) {\n        ____\n    }" :
                    "    Ally ally = hero.findNearestFriend();\n    if (ally.exists()) {\n        ____\n    }";
                return "#include <iostream>\n#include \"Hero.h\"\nusing namespace std;\n\nint main() {\n    Hero hero;\n" + body + "\n    cout << \"Quest finished\" << endl;\n    return 0;\n}";
            }
            if (langId == "python") {
                String^ body = kind == 0 ? "    hero.say(\"start\")\n    ____\n    hero.moveRight()" :
                    kind == 1 ? "    enemy = hero.findNearestEnemy()\n    if enemy:\n        ____" :
                    kind == 2 ? "    key = hero.findNearestItem()\n    if key:\n        ____\n        hero.openDoor()" :
                    kind == 3 ? "    gems = hero.findItems()\n    for gem in gems:\n        ____" :
                    kind == 4 ? "    if hero.health < 40:\n        ____\n    else:\n        hero.attack(enemy)" :
                    kind == 5 ? "    door = hero.findNearestDoor()\n    if hero.hasKey():\n        ____" :
                    "    ally = hero.findNearestFriend()\n    if ally:\n        ____";
                return "from hiscript.hero import Hero\n\ndef main():\n    hero = Hero()\n" + body + "\n    return 0\n\nif __name__ == \"__main__\":\n    main()";
            }
            if (langId == "java") {
                String^ body = kind == 0 ? "        hero.say(\"start\");\n        ____\n        hero.moveRight();" :
                    kind == 1 ? "        Enemy enemy = hero.findNearestEnemy();\n        if (enemy != null) {\n            ____\n        }" :
                    kind == 2 ? "        Item key = hero.findNearestItem();\n        if (key != null) {\n            ____\n            hero.openDoor();\n        }" :
                    kind == 3 ? "        for (Item gem : hero.findItems()) {\n            ____\n        }" :
                    kind == 4 ? "        if (hero.health < 40) {\n            ____\n        } else {\n            hero.attack(enemy);\n        }" :
                    kind == 5 ? "        Door door = hero.findNearestDoor();\n        if (hero.hasKey()) {\n            ____\n        }" :
                    "        Ally ally = hero.findNearestFriend();\n        if (ally != null) {\n            ____\n        }";
                return "import game.hero.*;\n\npublic class Quest {\n    public static int main(String[] args) {\n        Hero hero = new Hero();\n" + body + "\n        return 0;\n    }\n}";
            }
            if (langId == "lua") {
                String^ body = kind == 0 ? "    hero:say(\"start\")\n    ____\n    hero:moveRight()" :
                    kind == 1 ? "    enemy = hero:findNearestEnemy()\n    if enemy then\n        ____\n    end" :
                    kind == 2 ? "    key = hero:findNearestItem()\n    if key then\n        ____\n        hero:openDoor()\n    end" :
                    kind == 3 ? "    gems = hero:findItems()\n    for i, gem in ipairs(gems) do\n        ____\n    end" :
                    kind == 4 ? "    if hero.health < 40 then\n        ____\n    else\n        hero:attack(enemy)\n    end" :
                    kind == 5 ? "    door = hero:findNearestDoor()\n    if hero:hasKey() then\n        ____\n    end" :
                    "    ally = hero:findNearestFriend()\n    if ally then\n        ____\n    end";
                return "local Hero = require(\"Hero\")\n\nfunction main()\n    local hero = Hero:new()\n" + body + "\n    return 0\nend\n\nmain()";
            }
            if (langId == "asm") return "; Hi Script Code Quest\nSECTION .text\nGLOBAL _start\n_start:\n    INIT HERO\n    ____\n    PRINT QUEST_FINISHED\n    MOV R0, 0\n    RET";
            if (langId == "visual") return L"PROGRAM Code Quest\nSTART\n    CREATE HERO\n    ____\n    SHOW result\n    RETURN 0\nEND";
            String^ body2 = kind == 0 ? "    hero.say(\"start\");\n    ____\n    hero.moveRight();" :
                kind == 1 ? "    const enemy = hero.findNearestEnemy();\n    if (enemy) {\n        ____\n    }" :
                kind == 2 ? "    const key = hero.findNearestItem();\n    if (key) {\n        ____\n        hero.openDoor();\n    }" :
                kind == 3 ? "    const gems = hero.findItems();\n    for (const gem of gems) {\n        ____\n    }" :
                kind == 4 ? "    if (hero.health < 40) {\n        ____\n    } else {\n        hero.attack(enemy);\n    }" :
                kind == 5 ? "    const door = hero.findNearestDoor();\n    if (hero.hasKey()) {\n        ____\n    }" :
                "    const ally = hero.findNearestFriend();\n    if (ally) {\n        ____\n    }";
            return "import { Hero } from \"hiscript-game\";\n\nfunction main() {\n    const hero = new Hero();\n" + body2 + "\n    return 0;\n}\n\nmain();";
        }

        MiniGameQuestion^ BuildCodeCombatBlankMission(String^ langId, int i, int step) {
            bool ru = IsRu();
            int kind = step % 7;
            array<String^>^ answers = gcnew array<String^> {
                HeroCall(langId, "moveRight", "coin", false),
                HeroCall(langId, "attack", "enemy", true),
                HeroCall(langId, "collect", "key", true),
                HeroCall(langId, "collect", "gem", true),
                HeroCall(langId, "shield", "", false),
                HeroCall(langId, "open", "door", true),
                HeroCall(langId, "rescue", "ally", true)
            };
            array<String^>^ prompts = gcnew array<String^> {
                ru ? L"Впиши пропущенный фрагмент, чтобы герой дошёл до монеты." : L"Type the missing fragment so the hero reaches the coin.",
                ru ? L"Дополни код: если враг найден, герой должен атаковать." : L"Complete the code: if an enemy exists, the hero must attack.",
                ru ? L"Дополни код, чтобы герой взял ключ перед дверью." : L"Complete the code so the hero collects the key before the door.",
                ru ? L"В цикле пропущена команда сбора каждого кристалла." : L"The loop is missing the command that collects each gem.",
                ru ? L"HP низкий: впиши защитную команду." : L"HP is low: type the defensive command.",
                ru ? L"Ключ есть: впиши команду открытия двери." : L"The key is available: type the door-opening command.",
                ru ? L"Союзник найден: впиши команду спасения." : L"An ally is found: type the rescue command."
            };
            String^ answer = answers[kind];
            MiniGameQuestion^ q = Q(ModeName("codecombat", L"Код-квест", L"Code Quest"), prompts[kind], CodeCombatProgram(langId, kind),
                gcnew array<String^> { answer, "", "", "" }, 0,
                ru ? L"Фрагмент подходит к пропущенному месту и продвигает героя по карте." : L"The fragment fits the blank and advances the hero on the map.");
            q->World = VisualWorld("codecombat", i);
            array<String^>^ success = gcnew array<String^> {
                ru ? L"Вы победили: герой добрался до монеты и получил +HP." : L"You won: the hero reached the coin and gained HP.",
                ru ? L"Вы выжили: огр побеждён, путь свободен." : L"You survived: the ogre is defeated and the path is clear.",
                ru ? L"Вы победили: ключ получен, дверь открыта." : L"You won: the key is collected and the door is open.",
                ru ? L"Вы победили: все кристаллы собраны циклом." : L"You won: all gems were collected with a loop.",
                ru ? L"Вы выжили: щит сработал, HP стало больше." : L"You survived: the shield worked and HP increased.",
                ru ? L"Вы победили: дверь открылась, герой прошёл дальше." : L"You won: the door opened and the hero advanced.",
                ru ? L"Вы победили: союзник спасён, команда получила бонус." : L"You won: the ally was rescued and the team gained a bonus."
            };
            array<String^>^ fail = gcnew array<String^> {
                ru ? L"Герой не дошёл до монеты: не хватило действия движения." : L"The hero did not reach the coin: the movement action was missing.",
                ru ? L"HP закончилось: враг не был атакован вовремя." : L"HP ran out: the enemy was not attacked in time.",
                ru ? L"Дверь закрыта: ключ не был подобран." : L"The door stayed locked: the key was not collected.",
                ru ? L"Не хватило ресурсов: цикл не собрал кристаллы." : L"Resources were not enough: the loop did not collect gems.",
                ru ? L"HP закончилось: защитная команда не сработала." : L"HP ran out: the defensive command did not run.",
                ru ? L"Дверь не открылась: команда открытия неверная." : L"The door did not open: the open command is wrong.",
                ru ? L"Союзник потерян: команда спасения не выполнена." : L"The ally was lost: the rescue command did not execute."
            };
            q->SuccessText = success[kind];
            q->FailText = fail[kind];
            return q;
        }

        String^ NormalizeTypedAnswer(String^ s) {
            if (s == nullptr) return "";
            String^ t = s->Trim()->ToLowerInvariant();
            t = t->Replace("\r", "")->Replace("\n", "")->Replace(" ", "")->Replace("\t", "")->Replace(";", "");
            return t;
        }

        void SubmitTypedAnswer() {
            if (_answered || _finished || _round >= _maxRounds || _round >= _questions->Count) return;
            MiniGameQuestion^ q = _questions[_round];
            String^ expected = q->Options[q->Answer];
            String^ editedCode = _code->Text == nullptr ? "" : _code->Text;
            String^ expectedFullCode = (q->Code == nullptr ? "" : q->Code)->Replace("____", expected)->Replace("\n", Environment::NewLine);
            _answered = true;
            bool ok = NormalizeTypedAnswer(editedCode) == NormalizeTypedAnswer(expectedFullCode);
            if (ok) {
                _score++;
                String^ outcome = String::IsNullOrEmpty(q->SuccessText) ? q->Explanation : q->SuccessText;
                _feedback->Text = L"✅ " + (IsRu() ? L"Правильно! " : L"Correct! ") + outcome + L"  " + (IsRu() ? L"Это и есть геймификация обучения." : L"This is learning gamification.");
                _feedback->ForeColor = Theme::AccentGold;
                SoundService::Success();
            } else {
                String^ outcome = String::IsNullOrEmpty(q->FailText) ? q->Explanation : q->FailText;
                _feedback->Text = L"⚠️ " + (IsRu() ? L"Почти правильно. " : L"Almost correct. ") + outcome + L" " + (IsRu() ? L"Нужный фрагмент: " : L"Needed fragment: ") + expected;
                _feedback->ForeColor = Theme::AccentDanger;
                SoundService::Error();
            }
            _progress->Text = String::Format(LocalizationManager::T("minigames_progress"), _round + 1, _maxRounds, _score);
            _btnNext->Text = LocalizationManager::T("button_next");
            _btnNext->Enabled = true;
            _code->ReadOnly = true;
            _answerInput->Enabled = false;
        }

        MiniGameQuestion^ BuildStrategyQuestion(String^ gameId, String^ langId, int i) {
            bool ru = IsRu();
            String^ mission = GameMission(gameId, i, LangName(langId));

            if (gameId == "codecombat") {
                return Q(ModeName(gameId, L"Тактика героя", L"Hero tactics"),
                    ru ? L"Враг может отсутствовать. Что должен сделать безопасный боевой код?" : L"The enemy may be missing. What should safe combat code do?",
                    mission + L"\nhero.findNearestEnemy()",
                    gcnew array<String^> {
                        ru ? L"Сначала проверить, что enemy найден, затем атаковать" : L"First check that enemy exists, then attack",
                        ru ? L"Атаковать всегда, даже если enemy пустой" : L"Always attack, even when enemy is empty",
                        ru ? L"Удалить переменную enemy" : L"Delete the enemy variable",
                        ru ? L"Бесконечно ждать без условия" : L"Wait forever without a condition"
                    }, 0,
                    ru ? L"Проверка на пустое значение защищает программу от ошибки." : L"A null/empty check protects the program from crashing.");
            }

            if (gameId == "hrm") {
                return Q(ModeName(gameId, L"Офисный алгоритм", L"Office algorithm"),
                    ru ? L"Нужно обработать все письма из INBOX. Какой принцип самый важный?" : L"You must process every letter from INBOX. Which principle matters most?",
                    mission + L"\nINBOX → process → OUTBOX",
                    gcnew array<String^> {
                        ru ? L"Повторять шаги в цикле, пока вход не закончится" : L"Repeat the steps in a loop until input ends",
                        ru ? L"Считать только первое письмо" : L"Read only the first letter",
                        ru ? L"Писать результат до чтения входа" : L"Write output before reading input",
                        ru ? L"Игнорировать пустой вход" : L"Ignore empty input"
                    }, 0,
                    ru ? L"Алгоритм для потока данных должен работать для любого количества элементов." : L"A stream algorithm must work for any number of items.");
            }

            if (gameId == "codingame") {
                return Q(ModeName(gameId, L"Аркадная стратегия", L"Arcade strategy"),
                    ru ? L"В каждом ходу арены приходят новые координаты. Что делает правильный бот?" : L"Each arena turn provides new coordinates. What should a correct bot do?",
                    mission + L"\nturn: read input → decide → print action",
                    gcnew array<String^> {
                        ru ? L"На каждом ходу заново читать ввод и печатать действие" : L"Read input and print an action on every turn",
                        ru ? L"Читать ввод только один раз в начале игры" : L"Read input only once at the start",
                        ru ? L"Печатать два действия за один ход" : L"Print two actions in one turn",
                        ru ? L"Не учитывать границы карты" : L"Ignore map boundaries"
                    }, 0,
                    ru ? L"Игровой цикл требует свежего ввода и ровно одного решения на ход." : L"A game loop needs fresh input and exactly one decision per turn.");
            }

            if (gameId == "screeps") {
                return Q(ModeName(gameId, L"ИИ колонии", L"Colony AI"),
                    ru ? L"Крип то добывает энергию, то несёт её в spawn. Какое условие выбирает действие?" : L"A creep alternates between harvesting and delivering energy. Which condition chooses the action?",
                    mission + L"\ncreep.store.getFreeCapacity()",
                    gcnew array<String^> {
                        ru ? L"Если есть свободная ёмкость — добывать, иначе переносить" : L"If it has free capacity, harvest; otherwise transfer",
                        ru ? L"Всегда только двигаться к стене" : L"Always move to a wall",
                        ru ? L"Удалить память крипа каждый тик" : L"Delete creep memory every tick",
                        ru ? L"Игнорировать энергию комнаты" : L"Ignore room energy"
                    }, 0,
                    ru ? L"ИИ должен переключать состояние по данным мира." : L"AI should switch state based on world data.");
            }

            if (gameId == "lowlevel") {
                return Q(ModeName(gameId, L"Оптимизация ASM", L"ASM optimization"),
                    ru ? L"Инструкции дорогие, регистров мало. Что чаще всего ускоряет решение?" : L"Instructions are expensive and registers are scarce. What often speeds up a solution?",
                    mission + L"\nMOV / ADD / JNZ",
                    gcnew array<String^> {
                        ru ? L"Переиспользовать регистры и убрать лишние операции" : L"Reuse registers and remove unnecessary operations",
                        ru ? L"Дублировать один и тот же расчёт много раз" : L"Duplicate the same calculation many times",
                        ru ? L"Прыгать без условия в случайные места" : L"Jump randomly without conditions",
                        ru ? L"Хранить всё только в комментариях" : L"Store everything only in comments"
                    }, 0,
                    ru ? L"Low-level задачи учат видеть стоимость каждой инструкции." : L"Low-level puzzles teach the cost of every instruction.");
            }

            if (gameId == "whiletrue") {
                return Q(ModeName(gameId, L"ML-пайплайн", L"ML pipeline"),
                    ru ? L"Модель слишком хорошо запомнила обучающие данные. Как проверить качество честнее?" : L"The model memorized training data too well. How do you evaluate it more honestly?",
                    mission + L"\ntrain data → model → prediction",
                    gcnew array<String^> {
                        ru ? L"Разделить данные на обучение и проверку" : L"Split data into training and validation sets",
                        ru ? L"Проверять модель только на тех же примерах" : L"Evaluate only on the same examples",
                        ru ? L"Удалить все признаки" : L"Remove all features",
                        ru ? L"Увеличивать точность случайным числом" : L"Increase accuracy with a random number"
                    }, 0,
                    ru ? L"Валидация показывает, как модель работает на новых данных." : L"Validation shows how the model behaves on new data.");
            }

            return Q(ModeName(gameId, L"Хакерская автоматизация", L"Hacker automation"),
                ru ? L"Скрипт должен запускаться на сервере с ограниченной RAM. Что проверить перед запуском?" : L"A script must run on a server with limited RAM. What should you check before launching it?",
                mission + L"\nscript.js • threads • RAM",
                gcnew array<String^> {
                    ru ? L"Хватает ли RAM для выбранного числа потоков" : L"Whether RAM is enough for the selected thread count",
                    ru ? L"Только цвет терминала" : L"Only the terminal color",
                    ru ? L"Случайно ли назван файл" : L"Whether the filename is random",
                    ru ? L"Открыт ли магазин улучшений" : L"Whether the upgrade shop is open"
                }, 0,
                ru ? L"Автоматизация начинается с ресурсов: память, потоки, цель." : L"Automation starts with resources: memory, threads and target.");
        }

        MiniGameQuestion^ BuildPlayMission(String^ gameId, String^ langId, int i, int step) {
            bool ru = IsRu();
            String^ world = VisualWorld(gameId, i);
            String^ mode = ModeName(gameId, ru ? L"Игровой ход" : L"Game turn", ru ? L"Игровой ход" : L"Game turn");

            if (gameId == "codecombat") {
                return BuildCodeCombatBlankMission(langId, i, step);
            }

            if (gameId == "hrm") {
                array<String^>^ actions = gcnew array<String^> { ActionSnippet(langId, "inbox", ""), ActionSnippet(langId, "outbox", ""), ActionSnippet(langId, "copyTo", "0"), ActionSnippet(langId, "copyFrom", "0"), ActionSnippet(langId, "add", "0"), ActionSnippet(langId, "jumpIfZero", "done"), ActionSnippet(langId, "jump", "loop") };
                array<String^>^ prompts = gcnew array<String^> { ru ? L"Работник должен взять первый ящик с конвейера INBOX." : L"The worker must take the first box from INBOX.", ru ? L"В руках уже результат. Отправь его в OUTBOX." : L"The result is in hand. Send it to OUTBOX.", ru ? L"Нужно сохранить значение на плитку памяти 0." : L"Store the value on memory tile 0.", ru ? L"Нужно вернуть сохранённое значение из плитки 0." : L"Load the stored value from tile 0.", ru ? L"В руках число, на плитке 0 второе число. Сложи." : L"The hand has one number and tile 0 has another. Add them.", ru ? L"Если аккумулятор равен нулю, перейти к финалу." : L"If accumulator is zero, jump to finish.", ru ? L"Поток ещё не закончился. Верни программу к началу." : L"The stream is not finished. Jump back to the loop." };
                int correct = step % actions->Length;
                return Q(mode, prompts[correct], world, gcnew array<String^> { actions[correct], ActionSnippet(langId, "delete", "box"), ActionSnippet(langId, "sleep", "boss"), ActionSnippet(langId, "random", "tile") }, 0,
                    ru ? L"Это уже не тест, а офисный автомат: команда управляет INBOX, OUTBOX, памятью и аккумулятором." : L"This is an office automaton: commands control INBOX, OUTBOX, memory and accumulator.");
            }

            if (gameId == "codingame") {
                array<String^>^ actions = gcnew array<String^> { ActionSnippet(langId, "readInput", "turn"), ActionSnippet(langId, "targetClosest", "enemy"), ActionSnippet(langId, "print", "MOVE"), ActionSnippet(langId, "avoid", "wall"), ActionSnippet(langId, "distance", "enemy"), ActionSnippet(langId, "score", "best"), ActionSnippet(langId, "nextTurn", "") };
                int correct = step % actions->Length;
                return Q(mode, ru ? L"Аркадный бот должен выполнить правильный шаг игрового цикла." : L"The arcade bot must execute the correct game-loop step.", world, gcnew array<String^> { actions[correct], ActionSnippet(langId, "ignore", "input"), ActionSnippet(langId, "print", "two_actions"), ActionSnippet(langId, "crash", "arena") }, 0,
                    ru ? L"В аркадных задачах важны ввод каждого тика, расчёт и ровно одно действие." : L"Arcade coding needs per-tick input, computation and exactly one action.");
            }

            if (gameId == "screeps") {
                array<String^>^ actions = gcnew array<String^> { ActionSnippet(langId, "spawn", "worker"), ActionSnippet(langId, "harvest", "source"), ActionSnippet(langId, "transfer", "spawn"), ActionSnippet(langId, "upgrade", "controller"), ActionSnippet(langId, "build", "extension"), ActionSnippet(langId, "renew", "creep"), ActionSnippet(langId, "setRole", "harvester") };
                int correct = step % actions->Length;
                return Q(mode, ru ? L"Колония живёт по тикам. Выбери команду ИИ для текущего состояния комнаты." : L"The colony runs by ticks. Choose the AI command for the current room state.", world, gcnew array<String^> { actions[correct], ActionSnippet(langId, "idle", "forever"), ActionSnippet(langId, "deleteMemory", "all"), ActionSnippet(langId, "move", "swamp") }, 0,
                    ru ? L"Симулятор учит строить state-machine для юнитов: добыча, доставка, стройка, апгрейд." : L"The simulation teaches unit state machines: harvest, deliver, build, upgrade.");
            }

            if (gameId == "lowlevel") {
                array<String^>^ actions = gcnew array<String^> { ActionSnippet(langId, "in", "A"), ActionSnippet(langId, "add", "B"), ActionSnippet(langId, "mov", "C"), ActionSnippet(langId, "cmp", "0"), ActionSnippet(langId, "out", "A"), ActionSnippet(langId, "jnz", "loop"), ActionSnippet(langId, "optimize", "nop") };
                int correct = step % actions->Length;
                return Q(mode, ru ? L"Плата ограничена: выбери инструкцию, которая реально продвигает сигнал." : L"The board is constrained: choose the instruction that advances the signal.", world, gcnew array<String^> { actions[correct], ActionSnippet(langId, "nop", ""), ActionSnippet(langId, "overflow", "bus"), ActionSnippet(langId, "comment", "only") }, 0,
                    ru ? L"Low-level режим показывает регистры, память, переходы и цену инструкции." : L"Low-level mode visualizes registers, memory, jumps and instruction cost.");
            }

            if (gameId == "whiletrue") {
                array<String^>^ actions = gcnew array<String^> { ActionSnippet(langId, "load", "dataset"), ActionSnippet(langId, "clean", "missing"), ActionSnippet(langId, "split", "train_test"), ActionSnippet(langId, "train", "model"), ActionSnippet(langId, "predict", "sample"), ActionSnippet(langId, "validate", "accuracy"), ActionSnippet(langId, "tune", "features") };
                int correct = step % actions->Length;
                return Q(mode, ru ? L"Собери ML-пайплайн из правильных узлов." : L"Assemble the ML pipeline from correct nodes.", world, gcnew array<String^> { actions[correct], ActionSnippet(langId, "shuffleLabels", "bad"), ActionSnippet(langId, "train", "on_test"), ActionSnippet(langId, "delete", "features") }, 0,
                    ru ? L"ML-режим работает как визуальный конвейер: данные → модель → метрика." : L"ML mode works as a visual pipeline: data → model → metric.");
            }

            array<String^>^ hackActions = gcnew array<String^> { ActionSnippet(langId, "scan", "network"), ActionSnippet(langId, "nuke", "target"), ActionSnippet(langId, "checkRam", "script"), ActionSnippet(langId, "weaken", "target"), ActionSnippet(langId, "grow", "target"), ActionSnippet(langId, "hack", "target"), ActionSnippet(langId, "deploy", "loop") };
            int good = step % hackActions->Length;
            return Q(mode, ru ? L"Терминал ждёт команду автоматизации сети." : L"The terminal waits for a network automation command.", world, gcnew array<String^> { hackActions[good], ActionSnippet(langId, "spendAll", "money"), ActionSnippet(langId, "run", "without_ram"), ActionSnippet(langId, "format", "home") }, 0,
                ru ? L"Хакерский режим симулирует scan/nuke/weaken/grow/hack/deploy без копирования чужого контента." : L"Hacker mode simulates scan/nuke/weaken/grow/hack/deploy without copying proprietary content.");
        }

        List<MiniGameQuestion^>^ BuildSimulationMissions(String^ langId, String^ gameId) {
            List<MiniGameQuestion^>^ list = gcnew List<MiniGameQuestion^>();
            for (int i = 0; i < 150; i++) {
                for (int step = 0; step < 7; step++) {
                    AddQuestion(list, BuildPlayMission(gameId, langId, i, step));
                }
            }
            Shuffle(list);
            return list;
        }

        List<MiniGameQuestion^>^ BuildQuestions(String^ langId, String^ gameId) {
            if (gameId != "quiz") return BuildSimulationMissions(langId, gameId);
            bool ru = IsRu();
            String^ lname = LangName(langId);
            String^ gtitle = GameTitle(gameId);
            List<MiniGameQuestion^>^ list = gcnew List<MiniGameQuestion^>();

            for (int i = 0; i < 150; i++) {
                int n = 10 + i;
                int a = (i % 9) + 1;
                int b = ((i * 3) % 8) + 2;
                int loops = (i % 5) + 3;
                int result = (a + b) * 2;
                String^ text = "Hi " + gtitle + " #" + (i + 1).ToString();
                String^ mission = GameMission(gameId, i, lname);

                AddQuestion(list, Q(ModeName(gameId, L"Синтаксис", L"Syntax"),
                    ru ? L"Выбери правильный вывод строки в " + lname + L"." : L"Choose the correct output statement in " + lname + L".",
                    mission + L"\n" + (ru ? L"Нужно вывести: " : L"Print exactly: ") + text,
                    gcnew array<String^> { PrintSyntax(langId, text), "echo(" + text + ")", "print = \"" + text + "\"", "write \"" + text + "\"" },
                    0,
                    ru ? L"Правильный вариант использует стандартную команду вывода этого языка." : L"The correct option uses the language's standard output command."));

                AddQuestion(list, Q(ModeName(gameId, L"Переменные", L"Variables"),
                    ru ? L"Как правильно создать числовую переменную score?" : L"How do you correctly create numeric variable score?",
                    mission + L"\n" + (ru ? L"Значение должно быть " : L"The value must be ") + n.ToString(),
                    gcnew array<String^> { VarSyntax(langId, n), "score == " + n.ToString(), "number score: " + n.ToString(), "create score <- " + n.ToString() },
                    0,
                    ru ? L"Переменная создаётся через синтаксис объявления или присваивания конкретного языка." : L"A variable is created with that language's declaration or assignment syntax."));

                AddQuestion(list, Q(ModeName(gameId, L"Коллекции", L"Collections"),
                    ru ? L"Выбери корректный список/массив из чисел 1, 2, 3." : L"Choose the correct list/array with numbers 1, 2, 3.",
                    mission,
                    gcnew array<String^> { ArraySyntax(langId), "nums = (1; 2; 3)", "array nums -> 1, 2, 3", "nums := <1|2|3>" },
                    0,
                    ru ? L"У каждого языка свой синтаксис массива, списка или блока данных." : L"Each language has its own array, list or data-block syntax."));

                AddQuestion(list, Q(ModeName(gameId, L"Предскажи вывод", L"Output Guess"),
                    ru ? L"Что выведет код?" : L"What will this code output?",
                    OutputCode(langId, a, b),
                    gcnew array<String^> { result.ToString(), (result + 1).ToString(), (a + b).ToString(), (a * b).ToString() },
                    0,
                    ru ? L"Сначала складываем числа, затем умножаем результат на 2." : L"First add the numbers, then multiply the sum by 2."));

                AddQuestion(list, Q(ModeName(gameId, L"Найди баг", L"Bug Hunt"),
                    ru ? L"Как правильно записать условие «score больше или равен 100»?" : L"How do you write 'score is at least 100'?",
                    mission + L"\nscore ? 100",
                    gcnew array<String^> { IfSyntax(langId), "if score => 100", "if score = 100", "if score >< 100" },
                    0,
                    ru ? L"Оператор больше или равно записывается как >=." : L"The greater-or-equal operator is written as >=."));

                AddQuestion(list, Q(ModeName(gameId, L"Циклы", L"Loops"),
                    ru ? L"Какая запись повторит действие " + loops.ToString() + L" раз?" : L"Which statement repeats an action " + loops.ToString() + L" times?",
                    mission,
                    gcnew array<String^> { LoopSyntax(langId, loops), "repeat maybe " + loops.ToString(), "if i < " + loops.ToString(), "print loop " + loops.ToString() },
                    0,
                    ru ? L"Циклы нужны для повторения действий без копирования кода." : L"Loops repeat actions without copying code."));

                AddQuestion(list, BuildStrategyQuestion(gameId, langId, i));
            }

            Shuffle(list);
            return list;
        }

        void Shuffle(List<MiniGameQuestion^>^ list) {
            for (int i = list->Count - 1; i > 0; i--) {
                int j = _rng->Next(i + 1);
                MiniGameQuestion^ tmp = list[i];
                list[i] = list[j];
                list[j] = tmp;
            }
        }

        void ApplyTheme() {
            BackColor = Theme::Background;
            ForeColor = Theme::TextPrimary;
            _title->ForeColor = Theme::AccentPrimary;
            _subtitle->ForeColor = Theme::TextSecondary;
            _languagePanel->BackColor = Color::Transparent;
            _mode->ForeColor = Theme::AccentGold;
            _progress->ForeColor = Theme::AccentBlue;
            _prompt->ForeColor = Theme::TextPrimary;
            _world->BackColor = Color::FromArgb(28, Theme::Panel.R, Theme::Panel.G, Theme::Panel.B);
            _world->ForeColor = Theme::AccentGold;
            _code->BackColor = Theme::BackgroundAlt;
            _code->ForeColor = Theme::AccentPrimary;
            _feedback->ForeColor = Theme::TextSecondary;
            _option1->GlowColor = Theme::AccentPrimary;
            _option2->GlowColor = Theme::AccentBlue;
            _option3->GlowColor = Theme::AccentPurple;
            _option4->GlowColor = Theme::AccentGold;
            _btnNext->GlowColor = Theme::AccentPrimary;
            _btnBack->GlowColor = Theme::AccentDanger;
        }

        void UpdateTexts() {
            Text = Theme::AppName + L" — " + LocalizationManager::T("minigames_title");
            _title->Text = LocalizationManager::T("minigames_title");
            _subtitle->Text = LocalizationManager::T("minigames_subtitle");
            _btnNext->Text = LocalizationManager::T("button_next");
            _btnBack->Text = LocalizationManager::T("button_back");
        }

        void RefreshForLocale() {
            ApplyTheme();
            if (String::IsNullOrEmpty(_selectedGame)) {
                ShowGameSelect();
            } else if (String::IsNullOrEmpty(_selectedLanguage)) {
                ShowLanguageSelect();
            } else {
                StartGame(_selectedLanguage);
            }
        }

        void SetGameVisible(bool visible) {
            _mode->Visible = visible;
            _progress->Visible = visible;
            _prompt->Visible = visible;
            _world->Visible = visible && _selectedGame == "codecombat";
            _code->Visible = visible;
            _answerInput->Visible = false;
            _feedback->Visible = visible;
            _option1->Visible = visible;
            _option2->Visible = visible;
            _option3->Visible = visible;
            _option4->Visible = visible;
            _btnNext->Visible = visible;
            _languagePanel->Visible = !visible;
        }

        void AddCardHeader(Panel^ card, String^ iconText, String^ titleText, String^ subtitleText, Color accent, int titleTop, int titleHeight) {
            Label^ icon = gcnew Label();
            icon->Text = iconText;
            icon->Font = gcnew System::Drawing::Font(L"Segoe UI Emoji", 32, FontStyle::Bold);
            icon->ForeColor = accent;
            icon->TextAlign = ContentAlignment::MiddleCenter;
            icon->Location = System::Drawing::Point(0, 10);
            icon->Size = System::Drawing::Size(card->Width, 58);
            icon->Tag = card->Tag;
            card->Controls->Add(icon);

            Label^ name = gcnew Label();
            name->Text = titleText;
            name->Font = gcnew System::Drawing::Font(L"Segoe UI", 10, FontStyle::Bold);
            name->ForeColor = Theme::TextPrimary;
            name->TextAlign = ContentAlignment::MiddleCenter;
            name->Location = System::Drawing::Point(10, titleTop);
            name->Size = System::Drawing::Size(card->Width - 20, titleHeight);
            name->Tag = card->Tag;
            card->Controls->Add(name);

            Label^ desc = gcnew Label();
            desc->Text = subtitleText;
            desc->Font = gcnew System::Drawing::Font(L"Segoe UI", 8.5f);
            desc->ForeColor = Theme::TextSecondary;
            desc->TextAlign = ContentAlignment::TopCenter;
            desc->Location = System::Drawing::Point(12, titleTop + titleHeight + 4);
            desc->Size = System::Drawing::Size(card->Width - 24, 48);
            desc->Tag = card->Tag;
            card->Controls->Add(desc);
        }

        void BuildGameCards() {
            _languagePanel->Controls->Clear();
            _languagePanel->Padding = System::Windows::Forms::Padding(10);
            for each (String^ id in GameIds()) {
                Panel^ card = gcnew Panel();
                card->Width = 300;
                card->Height = 240;
                card->Margin = System::Windows::Forms::Padding(12);
                card->BackColor = Theme::Panel;
                card->Cursor = Cursors::Hand;
                card->Tag = id;
                card->Click += gcnew EventHandler(this, &MiniGamesForm::OnPickGame);

                AddCardHeader(card, GameIcon(id), GameTitle(id), GameDescription(id), GameColor(id), 70, 28);

                Label^ meta = gcnew Label();
                meta->Text = GameDifficulty(id);
                meta->Font = gcnew System::Drawing::Font(L"Segoe UI", 8.5f, FontStyle::Italic);
                meta->ForeColor = GameColor(id);
                meta->TextAlign = ContentAlignment::MiddleCenter;
                meta->Location = System::Drawing::Point(12, 152);
                meta->Size = System::Drawing::Size(card->Width - 24, 20);
                meta->Tag = id;
                card->Controls->Add(meta);

                HiScript::NeonButton^ btn = gcnew HiScript::NeonButton();
                btn->Text = LocalizationManager::T("button_select");
                btn->Glyph = L"▶";
                btn->GlowColor = GameColor(id);
                btn->Location = System::Drawing::Point(50, 180);
                btn->Size = System::Drawing::Size(200, 40);
                btn->Tag = id;
                card->Controls->Add(btn);

                for each (Control^ child in card->Controls) {
                    child->Click += gcnew EventHandler(this, &MiniGamesForm::OnPickGame);
                }

                _languagePanel->Controls->Add(card);
            }
        }

        void BuildLanguageCards(String^ gameId) {
            _languagePanel->Controls->Clear();
            _languagePanel->Padding = System::Windows::Forms::Padding(16);
            for each (String^ id in GameLanguageIds(gameId)) {
                Panel^ card = gcnew Panel();
                card->Width = 210;
                card->Height = 190;
                card->Margin = System::Windows::Forms::Padding(12);
                card->BackColor = Theme::Panel;
                card->Cursor = Cursors::Hand;
                card->Tag = id;
                card->Click += gcnew EventHandler(this, &MiniGamesForm::OnPickLanguage);

                AddCardHeader(card, LangIcon(id), LangName(id), IsRu() ? L"1050+ заданий" : L"1050+ tasks", LangColor(id), 74, 24);

                HiScript::NeonButton^ btn = gcnew HiScript::NeonButton();
                btn->Text = L"▶";
                btn->Glyph = LangIcon(id);
                btn->GlowColor = LangColor(id);
                btn->Location = System::Drawing::Point(35, 135);
                btn->Size = System::Drawing::Size(140, 40);
                btn->Tag = id;
                card->Controls->Add(btn);

                for each (Control^ child in card->Controls) {
                    child->Click += gcnew EventHandler(this, &MiniGamesForm::OnPickLanguage);
                }

                _languagePanel->Controls->Add(card);
            }
        }

        void ShowGameSelect() {
            _selectedGame = "";
            _selectedLanguage = "";
            _round = 0;
            _score = 0;
            _answered = false;
            _finished = false;
            UpdateTexts();
            _title->Text = LocalizationManager::T("minigames_title");
            _subtitle->Text = IsRu()
                ? L"Выбери игровой формат: RPG, офисная логика, аркада, MMO-ИИ, ASM, ML или хакерский симулятор."
                : L"Choose a game format: RPG, office logic, arcade, MMO AI, ASM, ML or hacker simulator.";
            BuildGameCards();
            SetGameVisible(false);
            _btnBack->Text = LocalizationManager::T("button_back");
            LayoutGame();
            Invalidate();
        }

        void ShowLanguageSelect() {
            if (String::IsNullOrEmpty(_selectedGame)) {
                ShowGameSelect();
                return;
            }
            _selectedLanguage = "";
            _round = 0;
            _score = 0;
            _answered = false;
            _finished = false;
            UpdateTexts();
            _title->Text = GameIcon(_selectedGame) + L"  " + GameTitle(_selectedGame);
            _subtitle->Text = IsRu()
                ? L"Теперь выбери язык для этого режима. После смены языка интерфейса карточки и задания перестраиваются автоматически."
                : L"Now choose a language for this mode. When the UI language changes, cards and tasks rebuild automatically.";
            BuildLanguageCards(_selectedGame);
            SetGameVisible(false);
            _btnBack->Text = LocalizationManager::T("button_back");
            LayoutGame();
            Invalidate();
        }

        void StartGame(String^ langId) {
            if (String::IsNullOrEmpty(_selectedGame)) return;
            _selectedLanguage = langId;
            _questions = BuildQuestions(langId, _selectedGame);
            _round = 0;
            _score = 0;
            _answered = false;
            _finished = false;
            _lastGainedXp = 0;
            _lastGainedCoins = 0;
            _btnNext->Text = LocalizationManager::T("button_next");
            _title->Text = GameIcon(_selectedGame) + L"  " + GameTitle(_selectedGame) + L"  •  " + LangIcon(langId) + L" " + LangName(langId);
            _subtitle->Text = String::Format(LocalizationManager::T("minigames_bank_info"), _questions->Count, _maxRounds);
            SetGameVisible(true);
            ShowQuestion();
        }

        void LayoutGame() {
            if (_title == nullptr || ClientSize.Width <= 0) return;
            int margin = 40;
            int w = Math::Max(320, ClientSize.Width - margin * 2);
            _title->Location = System::Drawing::Point(margin, 22);
            _title->Size = System::Drawing::Size(w, 55);
            _subtitle->Location = System::Drawing::Point(margin, 77);
            _subtitle->Size = System::Drawing::Size(w, 28);

            _languagePanel->Location = System::Drawing::Point(margin, 125);
            _languagePanel->Size = System::Drawing::Size(w, Math::Max(300, ClientSize.Height - 220));

            _mode->Location = System::Drawing::Point(margin, 125);
            _mode->Size = System::Drawing::Size(w / 2, 28);
            _progress->Location = System::Drawing::Point(ClientSize.Width - margin - 300, 125);
            _progress->Size = System::Drawing::Size(300, 28);

            _prompt->Location = System::Drawing::Point(margin, 165);
            _prompt->Size = System::Drawing::Size(w, 64);
            if (_selectedGame == "codecombat") {
                int leftW = Math::Max(260, w / 3);
                int rightW = w - leftW - 14;
                _world->Location = System::Drawing::Point(margin, 240);
                _world->Size = System::Drawing::Size(leftW, 280);
                _code->Location = System::Drawing::Point(margin + leftW + 14, 240);
                _code->Size = System::Drawing::Size(rightW, 280);
                _answerInput->Location = System::Drawing::Point(margin, 530);
                _answerInput->Size = System::Drawing::Size(w, 0);
            } else {
                _world->Visible = false;
                _code->Location = System::Drawing::Point(margin, 240);
                _code->Size = System::Drawing::Size(w, 140);
                _answerInput->Location = System::Drawing::Point(margin, 390);
                _answerInput->Size = System::Drawing::Size(w, 36);
            }

            int optionsTop = _selectedGame == "codecombat" ? 540 : 390;
            int gap = 12;
            int optionW = Math::Max(220, (w - gap) / 2);
            int optionH = 58;
            _option1->Location = System::Drawing::Point(margin, optionsTop);
            _option2->Location = System::Drawing::Point(margin + optionW + gap, optionsTop);
            _option3->Location = System::Drawing::Point(margin, optionsTop + optionH + gap);
            _option4->Location = System::Drawing::Point(margin + optionW + gap, optionsTop + optionH + gap);
            System::Drawing::Size optionSize = System::Drawing::Size(optionW, optionH);
            _option1->Size = optionSize;
            _option2->Size = optionSize;
            _option3->Size = optionSize;
            _option4->Size = optionSize;

            if (_selectedGame == "codecombat") {
                _feedback->Location = System::Drawing::Point(margin, 540);
                _feedback->Size = System::Drawing::Size(w, 120);
            } else {
                _feedback->Location = System::Drawing::Point(margin, optionsTop + optionH * 2 + gap * 2 + 8);
                _feedback->Size = System::Drawing::Size(w, 56);
            }

            _btnBack->Location = System::Drawing::Point(margin, ClientSize.Height - 74);
            _btnBack->Size = System::Drawing::Size(220, 52);
            _btnNext->Location = System::Drawing::Point(ClientSize.Width - margin - 220, ClientSize.Height - 74);
            _btnNext->Size = System::Drawing::Size(220, 52);
        }

        void ShowQuestion() {
            if (_round >= _maxRounds || _round >= _questions->Count) {
                FinishGame();
                return;
            }

            _answered = false;
            _finished = false;
            MiniGameQuestion^ q = _questions[_round];
            _mode->Text = q->Mode;
            _progress->Text = String::Format(LocalizationManager::T("minigames_progress"), _round + 1, _maxRounds, _score);
            _prompt->Text = q->Prompt;
            _world->Text = q->World == nullptr ? "" : q->World->Replace("\n", Environment::NewLine);
            _code->Text = q->Code == nullptr ? "" : q->Code->Replace("\n", Environment::NewLine);
            _feedback->Text = _selectedGame == "codecombat"
                ? (IsRu() ? L"Замени ____ прямо в коде и нажми «Запустить»." : L"Replace ____ directly in the code and press Run.")
                : LocalizationManager::T("minigames_choose_answer");
            _feedback->ForeColor = Theme::TextSecondary;

            array<HiScript::NeonButton^>^ opts = gcnew array<HiScript::NeonButton^> { _option1, _option2, _option3, _option4 };
            if (_selectedGame == "codecombat") {
                for each (HiScript::NeonButton^ b in opts) b->Visible = false;
                _code->ReadOnly = false;
                _answerInput->Text = "";
                _answerInput->Enabled = false;
                _answerInput->Visible = false;
                _btnNext->Text = IsRu() ? L"Запустить" : L"Run";
                _btnNext->Enabled = true;
            } else {
                _code->ReadOnly = true;
                _answerInput->Visible = false;
                for (int i = 0; i < opts->Length; i++) {
                    opts[i]->Enabled = true;
                    opts[i]->Visible = true;
                    opts[i]->Tag = i;
                    opts[i]->Text = q->Options[i];
                }
                _btnNext->Text = LocalizationManager::T("button_next");
                _btnNext->Enabled = false;
            }
            LayoutGame();
            Invalidate();
        }

        void FinishGame() {
            if (!_finished) {
                int gainedCoins = 5 + _score * 3;
                int gainedXp = 0;
                if (_pp != nullptr && _pp->Hero != nullptr) {
                    gainedXp = _pp->Hero->AddXp(20 + _score * 12);
                    _pp->Hero->Coins += gainedCoins;
                    _pp->Hero->PracticesCompleted++;
                    _pp->Save();
                }
                _lastGainedXp = gainedXp;
                _lastGainedCoins = gainedCoins;
                _finished = true;
                SoundService::Achievement();
            }

            _mode->Text = L"🏁 " + LocalizationManager::T("minigames_finished");
            _progress->Text = String::Format(LocalizationManager::T("minigames_score"), _score, _maxRounds);
            _prompt->Text = String::Format(LocalizationManager::T("minigames_reward"), _lastGainedXp, _lastGainedCoins);
            _code->ReadOnly = true;
            _code->Text = GameIcon(_selectedGame) + L" " + GameTitle(_selectedGame) + L" • " + LangIcon(_selectedLanguage) + L" " + LangName(_selectedLanguage) + L" — completed";
            _feedback->Text = LocalizationManager::T("minigames_restart_hint");
            _feedback->ForeColor = Theme::AccentGold;
            _btnNext->Text = LocalizationManager::T("minigames_restart");
            _btnNext->Enabled = true;

            _answerInput->Visible = false;
            array<HiScript::NeonButton^>^ opts = gcnew array<HiScript::NeonButton^> { _option1, _option2, _option3, _option4 };
            for each (HiScript::NeonButton^ b in opts) b->Visible = false;
        }

#pragma region Windows Form Designer generated code
        void InitializeComponent(void)
        {
            this->components = (gcnew System::ComponentModel::Container());
            this->_title = (gcnew System::Windows::Forms::Label());
            this->_subtitle = (gcnew System::Windows::Forms::Label());
            this->_languagePanel = (gcnew System::Windows::Forms::FlowLayoutPanel());
            this->_mode = (gcnew System::Windows::Forms::Label());
            this->_progress = (gcnew System::Windows::Forms::Label());
            this->_prompt = (gcnew System::Windows::Forms::Label());
            this->_world = (gcnew System::Windows::Forms::Label());
            this->_code = (gcnew System::Windows::Forms::TextBox());
            this->_answerInput = (gcnew System::Windows::Forms::TextBox());
            this->_feedback = (gcnew System::Windows::Forms::Label());
            this->_option1 = (gcnew HiScript::NeonButton());
            this->_option2 = (gcnew HiScript::NeonButton());
            this->_option3 = (gcnew HiScript::NeonButton());
            this->_option4 = (gcnew HiScript::NeonButton());
            this->_btnNext = (gcnew HiScript::NeonButton());
            this->_btnBack = (gcnew HiScript::NeonButton());
            this->SuspendLayout();

            this->_title->Font = (gcnew System::Drawing::Font(L"Segoe UI", 24, FontStyle::Bold));
            this->_subtitle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 11));
            this->_languagePanel->AutoScroll = true;
            this->_languagePanel->WrapContents = true;

            this->_mode->Font = (gcnew System::Drawing::Font(L"Segoe UI", 13, FontStyle::Bold));
            this->_progress->Font = (gcnew System::Drawing::Font(L"Cascadia Code", 10, FontStyle::Bold));
            this->_progress->TextAlign = ContentAlignment::MiddleRight;
            this->_prompt->Font = (gcnew System::Drawing::Font(L"Segoe UI", 14, FontStyle::Bold));
            this->_world->Font = (gcnew System::Drawing::Font(L"Cascadia Code", 11, FontStyle::Bold));
            this->_world->Padding = System::Windows::Forms::Padding(14);
            this->_world->BorderStyle = BorderStyle::FixedSingle;
            this->_world->Visible = false;
            this->_code->Font = (gcnew System::Drawing::Font(L"Cascadia Code", 11));
            this->_code->Multiline = true;
            this->_code->ReadOnly = true;
            this->_code->AcceptsTab = true;
            this->_code->ScrollBars = System::Windows::Forms::ScrollBars::Both;
            this->_code->WordWrap = false;
            this->_code->BorderStyle = BorderStyle::FixedSingle;
            this->_answerInput->BackColor = Theme::BackgroundAlt;
            this->_answerInput->ForeColor = Theme::TextPrimary;
            this->_answerInput->BorderStyle = BorderStyle::FixedSingle;
            this->_answerInput->Font = (gcnew System::Drawing::Font(L"Cascadia Code", 13, FontStyle::Bold));
            this->_answerInput->Visible = false;
            this->_feedback->Font = (gcnew System::Drawing::Font(L"Segoe UI", 11, FontStyle::Italic));

            this->_option1->Glyph = L"A";
            this->_option2->Glyph = L"B";
            this->_option3->Glyph = L"C";
            this->_option4->Glyph = L"D";
            this->_option1->Click += gcnew EventHandler(this, &MiniGamesForm::OnOption);
            this->_option2->Click += gcnew EventHandler(this, &MiniGamesForm::OnOption);
            this->_option3->Click += gcnew EventHandler(this, &MiniGamesForm::OnOption);
            this->_option4->Click += gcnew EventHandler(this, &MiniGamesForm::OnOption);

            this->_btnNext->Glyph = L"→";
            this->_btnNext->Click += gcnew EventHandler(this, &MiniGamesForm::OnNext);
            this->_btnBack->Glyph = L"←";
            this->_btnBack->Click += gcnew EventHandler(this, &MiniGamesForm::OnBack);

            this->AutoScaleDimensions = System::Drawing::SizeF(7, 15);
            this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
            this->BackColor = Theme::Background;
            this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::None;
            this->WindowState = System::Windows::Forms::FormWindowState::Maximized;
            this->DoubleBuffered = true;
            this->MinimumSize = System::Drawing::Size(860, 620);
            this->Name = L"MiniGamesForm";
            this->Text = L"Hi Script!";
            this->Controls->Add(this->_btnBack);
            this->Controls->Add(this->_btnNext);
            this->Controls->Add(this->_option4);
            this->Controls->Add(this->_option3);
            this->Controls->Add(this->_option2);
            this->Controls->Add(this->_option1);
            this->Controls->Add(this->_feedback);
            this->Controls->Add(this->_answerInput);
            this->Controls->Add(this->_code);
            this->Controls->Add(this->_world);
            this->Controls->Add(this->_prompt);
            this->Controls->Add(this->_progress);
            this->Controls->Add(this->_mode);
            this->Controls->Add(this->_languagePanel);
            this->Controls->Add(this->_subtitle);
            this->Controls->Add(this->_title);
            this->ResumeLayout(false);
            LayoutGame();
        }
#pragma endregion

        System::Void OnPickGame(System::Object^ sender, System::EventArgs^ /*e*/) {
            Control^ c = safe_cast<Control^>(sender);
            String^ id = c->Tag == nullptr ? "" : safe_cast<String^>(c->Tag);
            if (!String::IsNullOrEmpty(id)) {
                if (id == "hrm") {
                    LevelSelectForm^ f = gcnew LevelSelectForm();
                    f->ShowDialog(this);
                    return;
                }
                if (id == "binary") {
                    BinaryForm^ f = gcnew BinaryForm();
                    f->ShowDialog(this);
                    return;
                }
                if (id == "robot") {
                    RobotForm^ f = gcnew RobotForm();
                    f->ShowDialog(this);
                    return;
                }
                _selectedGame = id;
                ShowLanguageSelect();
            }
        }

        System::Void OnPickLanguage(System::Object^ sender, System::EventArgs^ /*e*/) {
            Control^ c = safe_cast<Control^>(sender);
            String^ id = c->Tag == nullptr ? "" : safe_cast<String^>(c->Tag);
            if (!String::IsNullOrEmpty(id)) StartGame(id);
        }

        System::Void OnOption(System::Object^ sender, System::EventArgs^ /*e*/) {
            if (_answered || _finished || _round >= _maxRounds || _round >= _questions->Count) return;
            Control^ c = safe_cast<Control^>(sender);
            int selected = safe_cast<int>(c->Tag);
            MiniGameQuestion^ q = _questions[_round];
            _answered = true;

            array<HiScript::NeonButton^>^ opts = gcnew array<HiScript::NeonButton^> { _option1, _option2, _option3, _option4 };
            for each (HiScript::NeonButton^ b in opts) b->Enabled = false;

            if (selected == q->Answer) {
                _score++;
                _feedback->Text = L"✅ " + LocalizationManager::T("minigames_correct") + L" " + q->Explanation;
                _feedback->ForeColor = Theme::AccentGold;
                SoundService::Success();
            } else {
                _feedback->Text = L"❌ " + LocalizationManager::T("minigames_wrong") + L" " + q->Explanation;
                _feedback->ForeColor = Theme::AccentDanger;
                SoundService::Error();
            }

            _progress->Text = String::Format(LocalizationManager::T("minigames_progress"), _round + 1, _maxRounds, _score);
            _btnNext->Enabled = true;
        }

        System::Void OnNext(System::Object^ /*sender*/, System::EventArgs^ /*e*/) {
            if (_finished || _round >= _maxRounds) {
                StartGame(_selectedLanguage);
                return;
            }
            if (_selectedGame == "codecombat" && !_answered) {
                SubmitTypedAnswer();
                return;
            }
            _round++;
            ShowQuestion();
        }

        System::Void OnBack(System::Object^ /*sender*/, System::EventArgs^ /*e*/) {
            if (!String::IsNullOrEmpty(_selectedLanguage)) {
                ShowLanguageSelect();
                return;
            }
            if (!String::IsNullOrEmpty(_selectedGame)) {
                ShowGameSelect();
                return;
            }
            Close();
        }
    };
}
