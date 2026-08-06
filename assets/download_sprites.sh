set -u

ROOT="$(cd "$(dirname "$0")" && pwd)/sprites"
mkdir -p "$ROOT/front" "$ROOT/back"
BASE="https://raw.githubusercontent.com/PokeAPI/sprites/master/sprites/pokemon"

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

count=0
for name in "${!DEX[@]}"; do
  id="${DEX[$name]}"
  [ -f "$ROOT/front/$name.png" ] || curl -sf "$BASE/$id.png"      -o "$ROOT/front/$name.png" || echo "  front failed: $name"
  [ -f "$ROOT/back/$name.png" ]  || curl -sf "$BASE/back/$id.png" -o "$ROOT/back/$name.png"  || echo "  back failed:  $name"
  count=$((count+1))
done
echo "Processed $count Pokemon into $ROOT/{front,back}"
