# Hi Script!

Educational programming game by **Hamroqulov Samirbek**, **Avezjanov Bobur**, and **Sultonov Husan**.

> Code. Quest. Conquer.

`Hi Script!` is a Windows desktop application written in **C++/CLI WinForms** that
teaches 10 popular programming languages — **C++, Python, Java, JavaScript,
TypeScript, Swift, Kotlin, Flutter, Go, PHP** — through a gamified RPG-style
learning experience.

## Features

- 🎮 **Neon Terminal RPG UI** — dark `#0A0E1A` background, neon `#00FFB2`
  accents, GDI+ double-buffered animations at 60 FPS.
- 📚 **10 programming languages** with **21 chapters × 100 lessons** per language
  (theory + 10-question quiz + practice/mini-game + YouTube video in every lesson).
- 🏆 **Gamification** — 10 XP levels (0 → 13 000 XP), coins, lives (5 max,
  regen 1/30 min), 30-day streak system with up to ×2.0 XP multiplier.
- 🎯 **52 achievements** across 8 categories (first steps, levels, speed,
  accuracy, streaks, language mastery, social, secret).
- 📊 **15 leaderboards** (global XP, speed quizzes, perfect scores, streaks,
  per-language masters).
- 🌍 **15 fully supported learning locales** with BCP-47 codes and font/RTL handling:
  English, Mandarin Chinese, Hindi, Spanish, French, Arabic, Bengali,
  Portuguese, Russian, Urdu, Uzbek, Kyrgyz, Kazakh, Tajik, Persian.
- 🔊 Sound effects, achievement toasts, matrix-rain splash.
- 💾 Persistence to `%AppData%/HiScript/` as JSON (UTF-8 with BOM).

### Modernization Phase 1 (new)

- ✨ **Animation engine** (`Core/Animation`) — 20 easing functions, tweens,
  timelines, animation presets (Fade, Slide, Shake, Counter, TypeText).
- 🌫️ **Effect system** (`Core/Effects`) — glass-morphism, blur, glow, ripple,
  multi-mode particle system (Stars/Dots/Sparks/Confetti) with mouse repulsion.
- 🧱 **Modern controls** (`Controls/Modern`) — `ModernButton`, `GlassPanel`,
  `FluidCard`, `ModernTextBox`, `AnimatedProgressBar`, `ToastNotification`,
  `LoadingSkeleton`, `ModernTooltip`, `ModernModal`, `ModernDropdown`,
  `AnimatedCounter`, `ParticleBackground`.
- 🔥 **Streak system** (`Data/StreakManager`) — daily login tracking with
  freeze tokens (1/week × 100 coins), milestone rewards (7/30/100 days),
  XP multiplier (×1.0 → ×3.0 at 100-day streak).
- ⚡ **Daily Challenge** (`Data/DailyChallengeService` + `Forms/DailyChallengeForm`)
  — pool of 30 challenges (Code/Quiz/Practice) deterministically rotated by
  date hash, XP/coin rewards.
- 🧩 **Game-inspired learning tracks** — original micro-missions inspired by the
  public mechanics of coding-learning apps and games: command mazes, loop
  dungeons, robot-office/inbox-outbox tasks, debugging arenas, algorithm leagues,
  project quests, streak-friendly bite-sized workouts and spaced repetition.
- 👤 **Avatars and nicknames** — main menu/profile selector/leaderboards show
  player avatar + real unique nickname; leaderboard GUID fallback is resolved
  through player id/name lookup.
- 🖥️ **Fullscreen-first UI** — all WinForms screens open maximized.
- 🌐 **Learning-language switch** — `Content/<locale>/lessons_*.xml` is loaded
  for the selected supported locales; root content is Russian and videos fall back
  to the curated English video set where no verified local video exists.
- 🤖 **AI Tutor** (`Services/AiTutorService` + `Forms/AiTutorForm`) — chat with
  OpenAI Chat Completions API (`gpt-4o-mini` by default); offline fallback
  with template answers when no API key is configured.
- ☁️ **Cloud foundation** (`Services/AuthService` + `Services/CloudSyncService`
  + `Forms/LoginForm`) — Firebase Auth REST client (Email / Anonymous),
  Realtime DB push for profile / progress / achievements; OAuth providers
  (Google, GitHub) deferred to Phase 2 with WebView2.

#### Configuration keys (stored in `%AppData%/HiScript/settings.json`)

| Key | Purpose |
| --- | --- |
| `openai_key` | OpenAI API key (AI Tutor). |
| `openai_model` | Model id (default `gpt-4o-mini`). |
| `ai_offline` | `1` = always use offline fallback. |
| `firebase_api_key` | Firebase Web API key (Auth REST). |
| `firebase_db_url` | Firebase Realtime DB URL (`https://*.firebaseio.com`). |
| `cloud_autosync` / `cloud_sync_interval` | Auto-sync toggle / interval (min). |
| `streak_*`, `daily_done_*` | Streak / Daily Challenge state. |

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
├── Localization/   # LocalizationManager + 15 selected *.json locale files (UTF-8 BOM)
├── Content/        # RU root + 14 localized folders (21 chapters / 2100 lessons / 21000 questions each)
└── Util/           # JsonReader (managed C++/CLI)
```

## License

© 2026 Hamroqulov Samirbek, Avezjanov Bobur, Sultonov Husan. All rights reserved.
