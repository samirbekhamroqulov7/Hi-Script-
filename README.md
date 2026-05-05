# Hi Script!

Educational programming game by **Hamroqulov Samirbek**.

> Code. Quest. Conquer.

`Hi Script!` is a Windows desktop application written in **C++/CLI WinForms** that
teaches 10 popular programming languages — **C++, Python, Java, JavaScript,
TypeScript, Swift, Kotlin, Flutter, Go, PHP** — through a gamified RPG-style
learning experience.

## Features

- 🎮 **Neon Terminal RPG UI** — dark `#0A0E1A` background, neon `#00FFB2`
  accents, GDI+ double-buffered animations at 60 FPS.
- 📚 **10 programming languages** with 5 chapters × 3 lessons × (theory + quiz +
  practice + YouTube video) per language.
- 🏆 **Gamification** — 10 XP levels (0 → 13 000 XP), coins, lives (5 max,
  regen 1/30 min), 30-day streak system with up to ×2.0 XP multiplier.
- 🎯 **52 achievements** across 8 categories (first steps, levels, speed,
  accuracy, streaks, language mastery, social, secret).
- 📊 **15 leaderboards** (global XP, speed quizzes, perfect scores, streaks,
  per-language masters).
- 🌍 **194 languages** with BCP-47 codes, font fallback by script
  (Cyrillic / CJK / Arabic / Devanagari / Tamil / …) — no mojibake.
- 🔊 Sound effects, achievement toasts, matrix-rain splash.
- 💾 Persistence to `%AppData%/HiScript/` as JSON (UTF-8 with BOM).

## Build

Open `HiScript.sln` in **Visual Studio 2022** (Windows 10 SDK, MSVC v143,
.NET Framework 4.8 target) and press **F5**. Source files use `/utf-8`
compiler flag and BOM, so Russian / CJK / Arabic strings render correctly.

```
HiScript/
├── Forms/          # 13 WinForms screens
├── Models/         # 8 domain models
├── Data/           # 4 managers (Database, ContentLoader, Progress, Leaderboard)
├── Controls/       # 7 custom GDI+ controls
├── Services/       # 4 services (Timer, Sound, YouTube, CodeValidator)
├── Localization/   # LocalizationManager + 194 *.json files (UTF-8 BOM)
├── Content/        # 10 lessons_*.xml + achievements.xml
└── Util/           # JsonReader (managed C++/CLI)
```

## License

© 2026 Hamroqulov Samirbek. All rights reserved.
