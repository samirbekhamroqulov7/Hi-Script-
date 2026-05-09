# Human Resource Machine — Clone

Educational programming puzzle game by **Hamroqulov Samirbek**.

> Программируй. Оптимизируй. Побеждай.

A Windows desktop clone of **Human Resource Machine** written in **C++/CLI
WinForms**. The player writes small programs using a limited instruction set to
move data from an Inbox conveyor to an Outbox — just like a tiny office worker.

## Features

- **9 opcodes**: `INBOX`, `OUTBOX`, `COPYFROM`, `COPYTO`, `ADD`, `SUB`,
  `JUMP`, `JUMP_IF_ZERO`, `JUMP_IF_NEGATIVE`.
- **10 progressive levels** — from "Mail Room" (pass-through) to "Countdown"
  (nested loops with subtraction).
- **Visual execution** — the worker sprite moves between Inbox, Floor and
  Outbox; the active code line is highlighted in gold.
- **Drag-and-Drop** command palette — drag instructions from the sidebar into
  the program list, or click to append.
- **Speed control** — TrackBar slider (1×–10×) adjusts animation and execution
  delay.
- **Validation** — runtime errors (empty hands, out-of-range index, empty
  floor cell) are caught with clear Russian-language alerts.
- **Dark neon theme** — `#0A0E1A` background, `#00FFB2` accents, GDI+
  double-buffered rendering.

## Architecture

```
HiScript/
├── Engine/
│   ├── Instruction.h    — OpCode enum + Instruction ref class
│   ├── Level.h          — Level data + 10 predefined levels
│   └── HRMEngine.h      — Virtual machine (queue, stack, floor, PC)
├── Forms/
│   ├── SplashForm.h     — Title screen with pulsating glow
│   ├── LevelSelectForm.h— Level grid (FlowLayoutPanel)
│   └── GameForm.h       — Main game (3 zones + animation timers)
├── Theme.h / .cpp       — Global colour palette
└── main.cpp             — Entry point + inter-form navigation
```

### Game engine (`HRMEngine`)

| Component | Type | Description |
|-----------|------|-------------|
| Inbox | `Queue<int>` | Input conveyor — values to process |
| Outbox | `List<int>` | Output conveyor — player's answer |
| Floor | `int[24]` + `bool[24]` | 24 memory tiles (RAM) |
| HoldingValue | `Nullable<int>` | Worker's hands (register) |
| Program | `List<Instruction>` | User's code |
| ProgramCounter | `int` | Current instruction pointer |

### UI layout

| Zone | Position | Description |
|------|----------|-------------|
| Palette | Left 170 px | Buttons for available opcodes (per-level) |
| Code | Center 280 px | Owner-drawn ListBox with drag-drop + reorder |
| Visualization | Right 810 px | PictureBox: Inbox, Floor 6×4 grid, Outbox, Worker |
| Controls | Bottom 100 px | Play / Step / Stop / Reset, speed slider, status |

## Build

Open `HiScript.sln` in **Visual Studio 2022** (Windows 10 SDK, MSVC v143,
.NET Framework 4.8 target, C++17) and press **F5**.

```
msbuild HiScript.sln /p:Configuration=Debug /p:Platform=x64
```

## License

© 2026 Hamroqulov Samirbek. All rights reserved.
