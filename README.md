# Turn-Based Battle Arena (Fighting Game)

![Game GUI screenshot](public/image.png)

A **C++17** turn-based fighting game built with **SFML 3** for the Data Structures course final project. Players battle on a graphical arena, use items from a custom **linked-list inventory**, and review combat events stored in a custom **LIFO stack** (action history).

---

## Project Overview

| Topic | Details |
|--------|---------|
| **Language** | C++17 |
| **Graphics** | SFML 3.0.2 (bundled in `SFML-3.0.2/`) |
| **Resolution** | 1024 × 768 window |
| **Modes** | 1 Player (vs AI) · 2 Players (local PvP) |

### Data structures used

1. **InventoryList** (`include/InventoryList.hpp`) — singly linked list of items (Health Potions, Strength Elixirs).
2. **ActionStack** (`include/ActionStack.hpp`) — linked-list stack for battle log entries (LIFO).

### Gameplay features

- Turn-based combat with attack, potions, strength elixir, flee, and history popup.
- AI opponent in 1-player mode (delayed moves for readability).
- HP bars, floating damage/heal text, shake animation, and strength buff (2× damage on next attack).
- Main menu, battle screen, history overlay, and game-over screen.

---

## Project Structure

```
Fighting_Game/
├── include/              # Header files (.hpp)
│   ├── Game.hpp          # Game loop, UI, buttons, screens
│   ├── Character.hpp     # Fighter stats, combat, drawing
│   ├── ActionStack.hpp   # Custom stack for battle logs
│   └── InventoryList.hpp # Custom linked list for items
├── src/                  # Source files (.cpp)
│   ├── main.cpp          # Entry point
│   ├── Game.cpp          # Game logic and rendering
│   └── Character.cpp     # Character combat and UI
├── assets/
│   └── arial.ttf         # Font (required at runtime)
├── SFML-3.0.2/           # SFML SDK (include, lib, bin DLLs)
├── Makefile              # Build script (MinGW g++)
├── game.exe              # Built executable (after `make`)
└── README.md             # This file
```

---

## Prerequisites

Before building, install:

1. **MinGW-w64** (or another g++ that supports C++17)  
   - Verify: `g++ --version`
2. **GNU Make** (optional on Windows if you use `mingw32-make` instead of `make`)  
   - Verify: `make --version` or `mingw32-make --version`

SFML is already included in this repository under `SFML-3.0.2/`. You do **not** need to install SFML system-wide.

---

## How to Build (Step by Step)

### Step 1 — Open the project folder

Open a terminal (PowerShell or Command Prompt) and go to the project root:

```powershell
cd "D:\BSCS\4th Smester\Data Structure\Final_Project\Fighting_Game"
```

Use your actual path if it differs.

### Step 2 — Confirm required files

Check that these exist:

- `include/` — all four `.hpp` files  
- `src/` — `main.cpp`, `Game.cpp`, `Character.cpp`  
- `assets/arial.ttf`  
- `SFML-3.0.2/include` and `SFML-3.0.2/lib`  
- `Makefile`

### Step 3 — Clean old build artifacts (recommended)

```powershell
make clean
```

On some Windows setups, use:

```powershell
mingw32-make clean
```

### Step 4 — Compile the project

```powershell
make
```

Or:

```powershell
mingw32-make
```

A successful build creates **`game.exe`** in the project root.

### Step 5 — Copy SFML runtime DLLs (Windows)

The executable needs SFML DLLs next to `game.exe` (or on your PATH). Copy them from the bundled SDK:

```powershell
Copy-Item -Force "SFML-3.0.2\bin\sfml-graphics-3.dll" .
Copy-Item -Force "SFML-3.0.2\bin\sfml-window-3.dll" .
Copy-Item -Force "SFML-3.0.2\bin\sfml-system-3.dll" .
```

If the game fails to start with a missing-DLL error, also copy any other `sfml-*.dll` files from `SFML-3.0.2\bin/` into the project root.

---

## How to Run (Step by Step)

### Step 1 — Stay in the project root

Always run the game from the **Fighting_Game** folder (where `game.exe` and `assets/` live). The program loads the font from `assets/arial.ttf` relative to the current directory.

### Step 2 — Launch the executable

```powershell
.\game.exe
```

### Step 3 — Main menu

- **1 Player (vs Computer)** — play against AI.  
- **2 Players (Local PvP)** — two humans on the same keyboard.  
- **Exit Game** — close the application.

### Step 4 — Battle controls

| Action | Mouse | Keyboard |
|--------|--------|----------|
| Attack | Attack button | **A** |
| Health Potion | HP Potion button | **H** |
| Strength Elixir | STR Elixir button | **S** |
| Battle log (stack) | History button | **L** |
| Flee / forfeit | Flee button | **F** |
| Close log popup | Close Log | **Esc** or click |

### Step 5 — After the match

On the game-over screen you can **Fight Again**, return to **Main Menu**, or **Exit**.

---

## Troubleshooting

| Problem | Solution |
|---------|----------|
| `g++` or `make` not found | Install MinGW-w64 and add its `bin` folder to PATH. |
| Link errors for SFML | Ensure `SFML-3.0.2/lib` contains `.a` libraries and you run `make` from the project root. |
| Missing DLL when starting `game.exe` | Copy DLLs from `SFML-3.0.2/bin/` to the folder containing `game.exe`. |
| No text / font error in console | Run from project root; confirm `assets/arial.ttf` exists. |
| Blank or tiny window | Update graphics drivers; try running outside remote desktop if applicable. |

---

## Rebuild from scratch (quick checklist)

1. `cd` into `Fighting_Game`  
2. `make clean`  
3. `make`  
4. Copy SFML DLLs to project root  
5. `.\game.exe`

---

## Course / academic note

This project demonstrates **custom data structures** (linked list inventory, stack-based action history) inside a complete interactive application, satisfying typical Data Structures final-project requirements for implementation and documentation.

---

## License

SFML is licensed separately (see `SFML-3.0.2/license.md`). Game source code is for educational use as part of the course project.
