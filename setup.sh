#!/usr/bin/env bash
# One-time setup: installs the required libraries, downloads the sprites and builds the game.
# Safe to re-run: installed libraries and downloaded sprites are skipped.
# Usage: bash setup.sh
set -euo pipefail

ROOT="$(cd "$(dirname "$0")" && pwd)"

# ---------- 1. Libraries ----------

# Arch and Arch-based distros
PACMAN_PACKAGES=(gcc make cmake sdl2-compat sdl2_ttf sdl2_image ttf-dejavu curl)

# Debian, Ubuntu and derivatives
APT_PACKAGES=(build-essential cmake libsdl2-dev libsdl2-ttf-dev libsdl2-image-dev fonts-dejavu-core curl)

echo "[1/3] Installing libraries..."
if command -v pacman >/dev/null; then
    if pacman -T "${PACMAN_PACKAGES[@]}" >/dev/null; then
        echo "Already installed."
    else
        sudo pacman -S --needed "${PACMAN_PACKAGES[@]}"
    fi
elif command -v apt-get >/dev/null; then
    sudo apt-get update
    sudo apt-get install -y "${APT_PACKAGES[@]}"
else
    echo "Unsupported distro: no pacman or apt-get found." >&2
    echo "Install these yourself: a C++17 compiler, make, cmake, SDL2, SDL2_ttf, SDL2_image, the DejaVu Sans font, curl." >&2
    echo "Continuing with the sprites and build." >&2
fi

# ---------- 2. Sprites ----------

SPRITES="$ROOT/assets/sprites"
BASE="https://raw.githubusercontent.com/PokeAPI/sprites/master/sprites/pokemon"
mkdir -p "$SPRITES/front" "$SPRITES/back"

declare -A DEX=(
  [snorlax]=143 [slaking]=289 [porygon-z]=474 [blissey]=242
  [charizard]=6 [arcanine]=59 [blaziken]=257 [volcarona]=637
  [blastoise]=9 [gyarados]=130 [greninja]=658 [milotic]=350
  [jolteon]=135 [electivire]=466 [magnezone]=462 [luxray]=405
  [venusaur]=3 [sceptile]=254 [roserade]=407 [ferrothorn]=598
  [lapras]=131 [weavile]=461 [mamoswine]=473 [glaceon]=471
  [machamp]=68 [lucario]=448 [conkeldurr]=534 [hawlucha]=701
  [nidoking]=34 [crobat]=169 [toxapex]=748 [muk]=89
  [excadrill]=530 [rhyperior]=464 [hippowdon]=450 [krookodile]=553
  [staraptor]=398 [talonflame]=663 [togekiss]=468 [gliscor]=472
  [alakazam]=65 [metagross]=376 [espeon]=196 [gardevoir]=282
  [scizor]=212 [heracross]=214 [galvantula]=596 [durant]=632
  [tyranitar]=248 [aerodactyl]=142 [lycanroc]=745 [gigalith]=526
  [gengar]=94 [chandelure]=609 [mimikyu]=778 [dusknoir]=477
  [dragonite]=149 [garchomp]=445 [haxorus]=612 [salamence]=373
  [hydreigon]=635 [umbreon]=197 [bisharp]=625 [absol]=359
  [aegislash]=681 [aggron]=306 [skarmory]=227 [empoleon]=395
  [sylveon]=700 [clefable]=36 [florges]=671 [azumarill]=184
)

echo "[2/3] Downloading sprites..."
failed=0
for name in "${!DEX[@]}"; do
  id="${DEX[$name]}"
  [ -f "$SPRITES/front/$name.png" ] || curl -sf "$BASE/$id.png"      -o "$SPRITES/front/$name.png" || { echo "  front failed: $name" >&2; failed=$((failed+1)); }
  [ -f "$SPRITES/back/$name.png" ]  || curl -sf "$BASE/back/$id.png" -o "$SPRITES/back/$name.png"  || { echo "  back failed:  $name" >&2; failed=$((failed+1)); }
done

echo "${#DEX[@]} Pokemon checked, $failed image(s) failed."

# ---------- 3. Build ----------

echo "[3/3] Building the game..."
# Drop cached settings so a build folder from an older setup can't break this one.
rm -rf "$ROOT/build/CMakeCache.txt" "$ROOT/build/CMakeFiles"
cmake -S "$ROOT" -B "$ROOT/build"
cmake --build "$ROOT/build" --parallel 4

if [ "$failed" -gt 0 ]; then
    echo "Game built, but $failed sprite image(s) are missing. Run this script again to retry them." >&2
    exit 1
fi
echo "Setup complete. From the project root, run: ./build/battle_sim"
