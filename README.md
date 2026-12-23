# Pokémon Battle Simulator

A turn-based Pokémon battle game written in C++ with an SDL2 graphical
front-end. Build a team of 3 from a curated 72-Pokémon roster and fight a
random-team rival in a Gen-3-style battle screen — with real stats, type
effectiveness, status conditions, switching, and animated HP bars.

![Gen-3 style battle screen]  <!-- add a screenshot here if you like -->

---

## Features

- **72 real Pokémon** — 4 per type, at level-100 stats, with competitive movesets.
- **77 real moves** — accurate power / accuracy / PP / type / damage class,
  plus supported secondary effects.
- **Full battle engine** — physical/special split, an 18×18 type-effectiveness
  chart (STAB-less), priority + speed turn order, PP, and struggle.
- **Status conditions** — paralysis, burn, poison, sleep, freeze (with real
  effects: chip damage, speed drop, skipped turns, etc.).
- **Teams & switching** — 3v3 battles, switch as your turn, forced switch on
  faint, win when the opponent has no Pokémon left.
- **SDL2 GUI** — graphical team select, front/back sprites, party indicators,
  colored move menu, status badges, gliding HP bars, and hit/faint animations.

---

## Requirements

- Linux (Arch or Debian/Ubuntu; the font paths are Linux-specific — see *Notes*)
- A C++17 compiler (`g++`) and `cmake` (≥ 3.16)
- SDL2 + the `ttf` and `image` add-ons
- `curl` (to download the sprite assets)

Install everything, download the sprites and build the game with one command
(Arch and Debian/Ubuntu; may ask for your sudo password):

```bash
bash setup.sh
```

---

## Setup & Run

From the project root:

```bash
# 1. Install the libraries, download the sprites and build (one-time; needs internet)
bash setup.sh

# 2. Run — IMPORTANT: run from the project root so it can find assets/
./build/battle_sim
```

After changing the code, rebuild with `cmake --build build`.

> The sprites are fetched from PokéAPI's sprite CDN into `assets/sprites/`
> (git-ignored). The game must be launched from the project root because it
> loads assets with relative paths (`assets/sprites/...`).

---

## How to Play

Everything is keyboard-controlled:

| Key | Action |
|-----|--------|
| **Arrow keys** | Move the cursor |
| **Enter / Z** | Confirm / advance text |
| **Esc / X** | Back out / remove a pick |

1. **Team select** — highlight a Pokémon (its sprite previews on the right),
   press **Z** to add it. Pick 3, then press **Z** again to start.
2. **Battle** — choose **BATTLE** to pick a move, or **SWITCH** to change
   Pokémon (switching costs your turn). Press **Z** to step through the
   battle messages.
3. Win by making the rival's whole team faint.

---

## Project Structure

```
src/
  core/     Pokemon, BattleMove, BattlePokemon, TypeChart
  battle/   Battle — turn resolution, damage, status, faint handling
  trainer/  Trainer — a team + active Pokémon + switching
  data/     moveDex (all moves) + pokeDex (all 72 Pokémon)
  render/   gameWindow — the SDL2 window, team select, and battle screen
  main.cpp  entry point (just calls runGame())
assets/
  sprites/  downloaded PNGs (git-ignored)
setup.sh    installs the libraries, downloads the sprites and builds
```

---

## Notes & Limitations

- **Font paths are Linux-specific:** the game looks for `DejaVuSans.ttf` in the
  usual Debian/Ubuntu and Arch locations. If yours is somewhere else, add its
  path to `FONT_PATHS` in `src/render/gameWindow.cpp` (any `.ttf` works).
- The engine intentionally does **not** model some mechanics: stat-boost moves,
  recoil, flinch, multi-hit, weather, drain-healing, or STAB. Movesets are
  built from what the engine supports.
- Stats are the level-100 "Max" values (31 IVs / 252 EVs / beneficial nature).

---

## Credits

- Sprite art from [PokéAPI/sprites](https://github.com/PokeAPI/sprites).
- Pokémon is © Nintendo / Game Freak / The Pokémon Company. This is a
  non-commercial fan project for learning purposes.
