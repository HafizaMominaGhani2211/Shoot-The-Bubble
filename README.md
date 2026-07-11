<div align="center">

# 🎯 Shoot The Bubble

**A classic Bubble Shooter game built from scratch in C, powered by the Simple2D graphics library.**

Developed as a Data Structures & Algorithms (DSA) semester project — featuring a hex-grid bubble field, DFS-based color matching, and BFS-based physics for disconnected bubbles.

![Language](https://img.shields.io/badge/Language-C11-00599C?style=flat-square&logo=c)
![Graphics](https://img.shields.io/badge/Graphics-Simple2D-orange?style=flat-square)
![Platform](https://img.shields.io/badge/Platform-Windows%20(MSYS2)-0078D6?style=flat-square&logo=windows)
![Build](https://img.shields.io/badge/Build-Make-brightgreen?style=flat-square)
![Status](https://img.shields.io/badge/Status-Complete-success?style=flat-square)

</div>

---

## 📸 Preview

> *Add a screenshot or short GIF of your gameplay here once you've recorded one — it makes a huge difference on GitHub.*
> ```md
> ![gameplay](assets/images/screenshot.png)
> ```

---

## 📑 Table of Contents

- [Overview](#-overview)
- [Features](#-features)
- [Data Structures & Algorithms](#-data-structures--algorithms)
- [Project Structure](#-project-structure)
- [Getting Started](#-getting-started)
- [Controls](#-controls)
- [How to Play](#-how-to-play)
- [Roadmap](#-roadmap)
- [Credits](#-credits)
- [License](#-license)

---

## 🕹 Overview

**Shoot The Bubble** is a fully playable bubble-shooter built entirely in C using [Simple2D](https://simple2d.io) (built on SDL2). The player aims and fires colored bubbles from a cannon into a hexagonally-packed grid; matching 3+ bubbles of the same color pops them, and any bubbles left disconnected from the ceiling fall automatically. The project was built in four incremental sprints, moving from core rendering and input, through collision and matching logic, to scoring/win-lose states, and finally sound and UI polish.

## ✨ Features

- 🍬 Randomly-colored bubbles arranged in a true hexagonal grid
- 🎯 Mouse-based cannon aiming with a live trajectory guide
- 💥 Same-color cluster detection and popping (3+ to pop)
- 🪂 Automatic detection and falling of bubbles disconnected from the ceiling
- 🏆 Score tracking, win condition (empty grid), and lose condition (stack reaches the danger line)
- 🎮 Start menu, pause menu, and win/lose screens, all with working buttons
- 🔊 Sound effects and looping background music
- 🧱 Clean, modular, fully-commented C codebase split across 10 source files

## 🧠 Data Structures & Algorithms

| Concept | Implementation | Purpose |
|---|---|---|
| **2D Array** | `Bubble grid[GRID_ROWS][GRID_COLS]` | O(1) direct lookup of any bubble by row/column |
| **Struct** | `Bubble`, `Player`, `Game`, `Queue`, `Button` | Groups related state into clear, named units |
| **Recursion (DFS)** | `dfs_collect_same_color()` | Flood-fills every same-colored bubble connected to the one just fired |
| **Queue (custom linked list)** | `queue.c` | Powers BFS — FIFO order is what makes BFS expand outward layer by layer |
| **BFS** | `bfs_mark_connected_to_ceiling()` | Multi-source search from every ceiling bubble to detect which bubbles are still supported |
| **Dynamic Memory** | `malloc`/`free` in `queue.c` | Queue nodes are allocated/freed on demand since cluster size is unpredictable |
| **Finite State Machine** | `GameState` enum | Keeps menu / playing / paused / win / lose logic simple and centralized |

<details>
<summary><b>Why DFS for color-matching but BFS for the floating-bubble check?</b></summary>

<br>

Color matching only needs to know *"is this whole blob one color?"* — depth doesn't matter, so recursion (DFS) is the most compact way to express it. The floating-bubble check needs to know the *shortest* connection back to the ceiling from many starting points at once — that's exactly what a queue-based, multi-source BFS is built for. Using both in one project was also intentional, to demonstrate each technique where it's the natural fit.

</details>

## 📁 Project Structure

```
Shoot-The-Bubble/
├── src/            # Implementation files (main, game, bubble, player, collision, queue, scoring, rendering, menu, sound)
├── include/         # Header files with declarations + design-rationale comments
├── assets/
│   ├── sounds/        # Sound effects & background music (included)
│   └── fonts/          # Game font (included, OFL-licensed)
├── build/           # Compiled executable lands here
├── Makefile          # make / make run / make clean
└── README.md
```

## 🚀 Getting Started

### Prerequisites
- Windows with [MSYS2](https://www.msys2.org/) installed
- The **MSYS2 MINGW64** terminal (not the plain MSYS2 shell)

### Install dependencies
```bash
pacman -Syu
pacman -S mingw-w64-x86_64-gcc make
pacman -S mingw-w64-x86_64-SDL2 mingw-w64-x86_64-SDL2_image mingw-w64-x86_64-SDL2_mixer mingw-w64-x86_64-SDL2_ttf
pacman -S mingw-w64-x86_64-simple2d
```

### Build & run
```bash
git clone https://github.com/<your-username>/Shoot-The-Bubble.git
cd Shoot-The-Bubble
make run
```

<details>
<summary><b>📖 Full beginner-friendly setup walkthrough (click to expand)</b></summary>

<br>

**1. Install MSYS2** — download from [msys2.org](https://www.msys2.org/), run the installer, keep defaults.

**2. Open the correct terminal** — from the Start Menu, launch **"MSYS2 MINGW64"** specifically. This matters: it targets the right compiler for a normal 64-bit Windows `.exe`.

**3. Update the system**
```bash
pacman -Syu
```
It may ask you to close and reopen the terminal partway through — do that, then run `pacman -Syu` again.

**4. Install GCC and Make**
```bash
pacman -S mingw-w64-x86_64-gcc make
```
> ⚠️ Note: `mingw-w64-x86_64-make` installs a binary called `mingw32-make`, not `make`. Installing the plain `make` package (as shown above) avoids this confusion entirely.

**5. Install SDL2**
```bash
pacman -S mingw-w64-x86_64-SDL2 mingw-w64-x86_64-SDL2_image mingw-w64-x86_64-SDL2_mixer mingw-w64-x86_64-SDL2_ttf
```

**6. Install Simple2D**
```bash
pacman -S mingw-w64-x86_64-simple2d
simple2d --version   # sanity check
```

**7. Get the project & build**
```bash
cd /c/Users/<you>/Documents/Shoot-The-Bubble
make run
```

**8. (Optional) VS Code setup** — install the C/C++ extension, open the project folder, and set your default integrated terminal profile to the MSYS2 MINGW64 shell so `make run` works from inside the editor.

</details>

<details>
<summary><b>🐞 Troubleshooting common errors (click to expand)</b></summary>

<br>

| Error | Cause & Fix |
|---|---|
| `bash: make: command not found` | You installed `mingw-w64-x86_64-make`, which provides `mingw32-make`, not `make`. Run `pacman -S make` instead, or just use `mingw32-make run`. |
| `conflicting types for 'S2D_Window'` | `simple2d.h` has no include guard. Always `#include "s2d.h"` (our wrapper) instead of `<simple2d.h>` directly. |
| `fatal error: simple2d.h: No such file or directory` | Simple2D isn't installed, or you're not in the MSYS2 **MINGW64** terminal. |
| `undefined reference to 'S2D_CreateWindow'` | Linker error — you're not linking against Simple2D's libraries. Use `make` (the Makefile already does this via `` $(simple2d --libs) ``). |
| `.exe` won't launch outside the terminal | Missing DLLs on Windows' PATH. Run via `make run`, or copy the needed `.dll` files from `C:\msys64\mingw64\bin\` next to the `.exe`. |
| Game window opens black / crashes instantly | Usually a graphics driver issue — update your GPU driver. |
| `pacman` hangs with no output | Likely a stale lock file. Close the terminal, reopen, run `rm -f /var/lib/pacman/db.lck`, then `pacman -Syy` before retrying. |

</details>

## 🎮 Controls

| Input | Action |
|---|---|
| Mouse move | Aim the cannon |
| Left click | Shoot / click menu buttons |
| `Escape` or `P` | Pause / resume |

## 📜 How to Play

1. The grid starts filled with random-colored bubbles in a honeycomb layout.
2. Aim with the mouse, click to fire.
3. Landing next to **3 or more** bubbles of the same color pops the whole cluster and scores points.
4. Popping a cluster can strand other bubbles mid-air — those fall automatically and also score points.
5. **Win** by clearing the entire grid. **Lose** if the stack reaches the dashed red line near the cannon.

## 🗺 Roadmap

- [ ] Combo multiplier for consecutive pops
- [ ] Progressive difficulty (grid shifts down over time)
- [ ] Special power-up bubbles (bomb, rainbow)
- [ ] Particle-based pop effects

## 🙏 Credits

- [Simple2D](https://simple2d.io) — graphics/audio library
- Font: [Press Start 2P](https://github.com/google/fonts/tree/main/ofl/pressstart2p) by Cody Boisclair (SIL Open Font License)
- Sound effects & music: synthesized programmatically for this project

## 📄 License

This project was created for academic purposes as part of a DSA semester project. Add a `LICENSE` file (e.g. MIT) if you'd like to open-source it formally.

---

<div align="center">

Built by **HMG** — Full Stack & C Development

</div>