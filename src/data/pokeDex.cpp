#include "pokeDex.h"
#include "moveDex.h"
#include <stdexcept>
#include <vector>
using namespace std;

//BattlePokemon args: name, type, maxHP, attack, speed, defence, sp_attack, sp_defence, moves
//  (stat order: HP, Attack, SPEED, Defence, Sp.Atk, Sp.Def)
//Stats are level-100 Max values (31 IV / 252 EV / beneficial nature).

BattlePokemon getPokemon(const string& name){
    if(name == "snorlax")
        return BattlePokemon("Snorlax", {"normal"}, 524, 350, 174, 251, 251, 350, {getMove("body-slam"), getMove("crunch"), getMove("earthquake"), getMove("fire-punch")});
    if(name == "slaking")
        return BattlePokemon("Slaking", {"normal"}, 504, 460, 328, 328, 317, 251, {getMove("body-slam"), getMove("earthquake"), getMove("shadow-claw"), getMove("fire-punch")});
    if(name == "porygon-z")
        return BattlePokemon("Porygon-Z", {"normal"}, 374, 284, 306, 262, 405, 273, {getMove("tri-attack"), getMove("thunderbolt"), getMove("ice-beam"), getMove("shadow-ball")});
    if(name == "blissey")
        return BattlePokemon("Blissey", {"normal"}, 714, 130, 229, 130, 273, 405, {getMove("shadow-ball"), getMove("ice-beam"), getMove("thunderbolt"), getMove("soft-boiled")});
    if(name == "charizard")
        return BattlePokemon("Charizard", {"fire", "flying"}, 360, 293, 328, 280, 348, 295, {getMove("flamethrower"), getMove("air-slash"), getMove("dragon-pulse"), getMove("focus-blast")});
    if(name == "arcanine")
        return BattlePokemon("Arcanine", {"fire"}, 384, 350, 317, 284, 328, 284, {getMove("flare-blitz"), getMove("wild-charge"), getMove("crunch"), getMove("extreme-speed")});
    if(name == "blaziken")
        return BattlePokemon("Blaziken", {"fire", "fighting"}, 364, 372, 284, 262, 350, 262, {getMove("flare-blitz"), getMove("close-combat"), getMove("thunder-punch"), getMove("stone-edge")});
    if(name == "volcarona")
        return BattlePokemon("Volcarona", {"bug", "fire"}, 374, 240, 328, 251, 405, 339, {getMove("flamethrower"), getMove("bug-buzz"), getMove("psychic"), getMove("giga-drain")});
    if(name == "blastoise")
        return BattlePokemon("Blastoise", {"water"}, 362, 291, 280, 328, 295, 339, {getMove("hydro-pump"), getMove("ice-beam"), getMove("flash-cannon"), getMove("dark-pulse")});
    if(name == "gyarados")
        return BattlePokemon("Gyarados", {"water", "flying"}, 394, 383, 287, 282, 240, 328, {getMove("waterfall"), getMove("crunch"), getMove("earthquake"), getMove("ice-fang")});
    if(name == "greninja")
        return BattlePokemon("Greninja", {"water", "dark"}, 348, 317, 377, 256, 335, 265, {getMove("hydro-pump"), getMove("dark-pulse"), getMove("ice-beam"), getMove("extrasensory")});
    if(name == "milotic")
        return BattlePokemon("Milotic", {"water"}, 394, 240, 287, 282, 328, 383, {getMove("scald"), getMove("ice-beam"), getMove("recover"), getMove("dragon-pulse")});
    if(name == "jolteon")
        return BattlePokemon("Jolteon", {"electric"}, 334, 251, 394, 240, 350, 317, {getMove("thunderbolt"), getMove("shadow-ball"), getMove("hyper-voice"), getMove("dazzling-gleam")});
    if(name == "electivire")
        return BattlePokemon("Electivire", {"electric"}, 354, 379, 317, 256, 317, 295, {getMove("wild-charge"), getMove("ice-punch"), getMove("earthquake"), getMove("fire-punch")});
    if(name == "magnezone")
        return BattlePokemon("Magnezone", {"electric", "steel"}, 344, 262, 240, 361, 394, 306, {getMove("thunderbolt"), getMove("flash-cannon"), getMove("thunder-wave"), getMove("dazzling-gleam")});
    if(name == "luxray")
        return BattlePokemon("Luxray", {"electric"}, 364, 372, 262, 282, 317, 282, {getMove("wild-charge"), getMove("crunch"), getMove("ice-fang"), getMove("fire-fang")});
    if(name == "venusaur")
        return BattlePokemon("Venusaur", {"grass", "poison"}, 364, 289, 284, 291, 328, 328, {getMove("giga-drain"), getMove("sludge-bomb"), getMove("sleep-powder"), getMove("synthesis")});
    if(name == "sceptile")
        return BattlePokemon("Sceptile", {"grass"}, 344, 295, 372, 251, 339, 295, {getMove("leaf-blade"), getMove("dragon-pulse"), getMove("focus-blast"), getMove("giga-drain")});
    if(name == "roserade")
        return BattlePokemon("Roserade", {"grass", "poison"}, 324, 262, 306, 251, 383, 339, {getMove("giga-drain"), getMove("sludge-bomb"), getMove("sleep-powder"), getMove("extrasensory")});
    if(name == "ferrothorn")
        return BattlePokemon("Ferrothorn", {"grass", "steel"}, 352, 315, 152, 397, 227, 364, {getMove("power-whip"), getMove("iron-head"), getMove("thunder-wave"), getMove("giga-drain")});
    if(name == "lapras")
        return BattlePokemon("Lapras", {"water", "ice"}, 464, 295, 240, 284, 295, 317, {getMove("ice-beam"), getMove("hydro-pump"), getMove("thunderbolt"), getMove("ice-shard")});
    if(name == "weavile")
        return BattlePokemon("Weavile", {"dark", "ice"}, 344, 372, 383, 251, 207, 295, {getMove("ice-punch"), getMove("crunch"), getMove("ice-shard"), getMove("poison-jab")});
    if(name == "mamoswine")
        return BattlePokemon("Mamoswine", {"ice", "ground"}, 424, 394, 284, 284, 262, 240, {getMove("earthquake"), getMove("icicle-crash"), getMove("stone-edge"), getMove("ice-shard")});
    if(name == "glaceon")
        return BattlePokemon("Glaceon", {"ice"}, 334, 240, 251, 350, 394, 317, {getMove("ice-beam"), getMove("shadow-ball"), getMove("hyper-voice"), getMove("dark-pulse")});
    if(name == "machamp")
        return BattlePokemon("Machamp", {"fighting"}, 384, 394, 229, 284, 251, 295, {getMove("close-combat"), getMove("stone-edge"), getMove("earthquake"), getMove("ice-punch")});
    if(name == "lucario")
        return BattlePokemon("Lucario", {"fighting", "steel"}, 344, 350, 306, 262, 361, 262, {getMove("aura-sphere"), getMove("flash-cannon"), getMove("dark-pulse"), getMove("dragon-pulse")});
    if(name == "conkeldurr")
        return BattlePokemon("Conkeldurr", {"fighting"}, 414, 416, 207, 317, 229, 251, {getMove("close-combat"), getMove("mach-punch"), getMove("stone-edge"), getMove("earthquake")});
    if(name == "hawlucha")
        return BattlePokemon("Hawlucha", {"fighting", "flying"}, 360, 311, 368, 273, 271, 247, {getMove("close-combat"), getMove("acrobatics"), getMove("stone-edge"), getMove("thunder-punch")});
    if(name == "nidoking")
        return BattlePokemon("Nidoking", {"poison", "ground"}, 366, 333, 295, 278, 295, 273, {getMove("earthquake"), getMove("sludge-bomb"), getMove("ice-beam"), getMove("thunderbolt")});
    if(name == "crobat")
        return BattlePokemon("Crobat", {"poison", "flying"}, 374, 306, 394, 284, 262, 284, {getMove("air-slash"), getMove("sludge-bomb"), getMove("crunch"), getMove("u-turn")});
    if(name == "toxapex")
        return BattlePokemon("Toxapex", {"poison", "water"}, 304, 247, 185, 443, 225, 421, {getMove("scald"), getMove("sludge-bomb"), getMove("recover"), getMove("toxic")});
    if(name == "muk")
        return BattlePokemon("Muk", {"poison"}, 414, 339, 218, 273, 251, 328, {getMove("poison-jab"), getMove("sludge-bomb"), getMove("shadow-sneak"), getMove("fire-punch")});
    if(name == "excadrill")
        return BattlePokemon("Excadrill", {"ground", "steel"}, 424, 405, 302, 240, 218, 251, {getMove("earthquake"), getMove("iron-head"), getMove("rock-slide"), getMove("poison-jab")});
    if(name == "rhyperior")
        return BattlePokemon("Rhyperior", {"ground", "rock"}, 434, 416, 196, 394, 229, 229, {getMove("earthquake"), getMove("stone-edge"), getMove("megahorn"), getMove("ice-punch")});
    if(name == "hippowdon")
        return BattlePokemon("Hippowdon", {"ground"}, 420, 355, 212, 368, 258, 267, {getMove("earthquake"), getMove("stone-edge"), getMove("crunch"), getMove("ice-fang")});
    if(name == "krookodile")
        return BattlePokemon("Krookodile", {"ground", "dark"}, 394, 366, 311, 284, 251, 262, {getMove("earthquake"), getMove("crunch"), getMove("stone-edge"), getMove("thunder-fang")});
    if(name == "staraptor")
        return BattlePokemon("Staraptor", {"normal", "flying"}, 374, 372, 328, 262, 218, 240, {getMove("brave-bird"), getMove("close-combat"), getMove("u-turn"), getMove("quick-attack")});
    if(name == "talonflame")
        return BattlePokemon("Talonflame", {"fire", "flying"}, 360, 287, 386, 265, 271, 260, {getMove("brave-bird"), getMove("flare-blitz"), getMove("u-turn"), getMove("roost")});
    if(name == "togekiss")
        return BattlePokemon("Togekiss", {"fairy", "flying"}, 374, 218, 284, 317, 372, 361, {getMove("air-slash"), getMove("dazzling-gleam"), getMove("flamethrower"), getMove("roost")});
    if(name == "gliscor")
        return BattlePokemon("Gliscor", {"ground", "flying"}, 354, 317, 317, 383, 207, 273, {getMove("earthquake"), getMove("u-turn"), getMove("ice-fang"), getMove("roost")});
    if(name == "alakazam")
        return BattlePokemon("Alakazam", {"psychic"}, 314, 218, 372, 207, 405, 317, {getMove("psychic"), getMove("shadow-ball"), getMove("focus-blast"), getMove("dazzling-gleam")});
    if(name == "metagross")
        return BattlePokemon("Metagross", {"steel", "psychic"}, 364, 405, 262, 394, 317, 306, {getMove("meteor-mash"), getMove("zen-headbutt"), getMove("earthquake"), getMove("ice-punch")});
    if(name == "espeon")
        return BattlePokemon("Espeon", {"psychic"}, 334, 251, 350, 240, 394, 317, {getMove("psychic"), getMove("shadow-ball"), getMove("dazzling-gleam"), getMove("morning-sun")});
    if(name == "gardevoir")
        return BattlePokemon("Gardevoir", {"psychic", "fairy"}, 340, 251, 284, 251, 383, 361, {getMove("psychic"), getMove("moonblast"), getMove("focus-blast"), getMove("shadow-ball")});
    if(name == "scizor")
        return BattlePokemon("Scizor", {"bug", "steel"}, 344, 394, 251, 328, 229, 284, {getMove("bullet-punch"), getMove("x-scissor"), getMove("iron-head"), getMove("brick-break")});
    if(name == "heracross")
        return BattlePokemon("Heracross", {"bug", "fighting"}, 364, 383, 295, 273, 196, 317, {getMove("close-combat"), getMove("megahorn"), getMove("stone-edge"), getMove("earthquake")});
    if(name == "galvantula")
        return BattlePokemon("Galvantula", {"bug", "electric"}, 344, 278, 346, 240, 322, 240, {getMove("thunderbolt"), getMove("bug-buzz"), getMove("energy-ball"), getMove("thunder-wave")});
    if(name == "durant")
        return BattlePokemon("Durant", {"bug", "steel"}, 320, 348, 348, 355, 214, 214, {getMove("iron-head"), getMove("x-scissor"), getMove("stone-edge"), getMove("crunch")});
    if(name == "tyranitar")
        return BattlePokemon("Tyranitar", {"rock", "dark"}, 404, 403, 243, 350, 317, 328, {getMove("stone-edge"), getMove("crunch"), getMove("earthquake"), getMove("ice-beam")});
    if(name == "aerodactyl")
        return BattlePokemon("Aerodactyl", {"rock", "flying"}, 364, 339, 394, 251, 240, 273, {getMove("stone-edge"), getMove("crunch"), getMove("earthquake"), getMove("ice-fang")});
    if(name == "lycanroc")
        return BattlePokemon("Lycanroc", {"rock"}, 354, 361, 355, 251, 229, 251, {getMove("stone-edge"), getMove("crunch"), getMove("close-combat"), getMove("fire-fang")});
    if(name == "gigalith")
        return BattlePokemon("Gigalith", {"rock"}, 374, 405, 163, 394, 240, 284, {getMove("stone-edge"), getMove("earthquake"), getMove("iron-head"), getMove("crunch")});
    if(name == "gengar")
        return BattlePokemon("Gengar", {"ghost", "poison"}, 324, 251, 350, 240, 394, 273, {getMove("shadow-ball"), getMove("sludge-bomb"), getMove("focus-blast"), getMove("thunderbolt")});
    if(name == "chandelure")
        return BattlePokemon("Chandelure", {"ghost", "fire"}, 324, 229, 284, 306, 427, 306, {getMove("shadow-ball"), getMove("flamethrower"), getMove("energy-ball"), getMove("psychic")});
    if(name == "mimikyu")
        return BattlePokemon("Mimikyu", {"ghost", "fairy"}, 314, 306, 320, 284, 218, 339, {getMove("shadow-claw"), getMove("play-rough"), getMove("shadow-sneak"), getMove("thunder-punch")});
    if(name == "dusknoir")
        return BattlePokemon("Dusknoir", {"ghost"}, 294, 328, 207, 405, 251, 405, {getMove("shadow-claw"), getMove("earthquake"), getMove("ice-punch"), getMove("fire-punch")});
    if(name == "dragonite")
        return BattlePokemon("Dragonite", {"dragon", "flying"}, 386, 403, 284, 317, 328, 328, {getMove("outrage"), getMove("earthquake"), getMove("fire-punch"), getMove("extreme-speed")});
    if(name == "garchomp")
        return BattlePokemon("Garchomp", {"dragon", "ground"}, 420, 394, 333, 317, 284, 295, {getMove("earthquake"), getMove("dragon-claw"), getMove("stone-edge"), getMove("fire-fang")});
    if(name == "haxorus")
        return BattlePokemon("Haxorus", {"dragon"}, 356, 432, 322, 306, 240, 262, {getMove("outrage"), getMove("earthquake"), getMove("poison-jab"), getMove("close-combat")});
    if(name == "salamence")
        return BattlePokemon("Salamence", {"dragon", "flying"}, 394, 405, 328, 284, 350, 284, {getMove("draco-meteor"), getMove("fire-blast"), getMove("earthquake"), getMove("dragon-claw")});
    if(name == "hydreigon")
        return BattlePokemon("Hydreigon", {"dark", "dragon"}, 388, 339, 324, 306, 383, 306, {getMove("dark-pulse"), getMove("draco-meteor"), getMove("flamethrower"), getMove("focus-blast")});
    if(name == "umbreon")
        return BattlePokemon("Umbreon", {"dark"}, 394, 251, 251, 350, 240, 394, {getMove("dark-pulse"), getMove("moonlight"), getMove("toxic"), getMove("shadow-ball")});
    if(name == "bisharp")
        return BattlePokemon("Bisharp", {"dark", "steel"}, 334, 383, 262, 328, 240, 262, {getMove("iron-head"), getMove("sucker-punch"), getMove("stone-edge"), getMove("x-scissor")});
    if(name == "absol")
        return BattlePokemon("Absol", {"dark"}, 334, 394, 273, 240, 273, 240, {getMove("sucker-punch"), getMove("play-rough"), getMove("stone-edge"), getMove("fire-punch")});
    if(name == "aegislash")
        return BattlePokemon("Aegislash", {"steel", "ghost"}, 324, 218, 240, 438, 218, 438, {getMove("shadow-ball"), getMove("flash-cannon"), getMove("shadow-sneak"), getMove("sacred-sword")});
    if(name == "aggron")
        return BattlePokemon("Aggron", {"steel", "rock"}, 344, 350, 218, 504, 240, 240, {getMove("iron-head"), getMove("stone-edge"), getMove("earthquake"), getMove("fire-punch")});
    if(name == "skarmory")
        return BattlePokemon("Skarmory", {"steel", "flying"}, 334, 284, 262, 416, 196, 262, {getMove("brave-bird"), getMove("iron-head"), getMove("roost"), getMove("air-slash")});
    if(name == "empoleon")
        return BattlePokemon("Empoleon", {"water", "steel"}, 372, 298, 240, 302, 353, 331, {getMove("hydro-pump"), getMove("flash-cannon"), getMove("ice-beam"), getMove("dark-pulse")});
    if(name == "sylveon")
        return BattlePokemon("Sylveon", {"fairy"}, 394, 251, 240, 251, 350, 394, {getMove("moonblast"), getMove("hyper-voice"), getMove("shadow-ball"), getMove("quick-attack")});
    if(name == "clefable")
        return BattlePokemon("Clefable", {"fairy"}, 394, 262, 240, 269, 317, 306, {getMove("moonblast"), getMove("flamethrower"), getMove("thunderbolt"), getMove("moonlight")});
    if(name == "florges")
        return BattlePokemon("Florges", {"fairy"}, 360, 251, 273, 258, 355, 447, {getMove("moonblast"), getMove("psychic"), getMove("energy-ball"), getMove("synthesis")});
    if(name == "azumarill")
        return BattlePokemon("Azumarill", {"water", "fairy"}, 404, 218, 218, 284, 240, 284, {getMove("play-rough"), getMove("waterfall"), getMove("aqua-jet"), getMove("ice-punch")});
    throw invalid_argument("Unknown pokemon: " + name);
}

vector<string> getAllPokemonNames(){
    return {"snorlax", "slaking", "porygon-z", "blissey", "charizard", "arcanine", "blaziken", "volcarona", "blastoise", "gyarados", "greninja", "milotic", "jolteon", "electivire", "magnezone", "luxray", "venusaur", "sceptile", "roserade", "ferrothorn", "lapras", "weavile", "mamoswine", "glaceon", "machamp", "lucario", "conkeldurr", "hawlucha", "nidoking", "crobat", "toxapex", "muk", "excadrill", "rhyperior", "hippowdon", "krookodile", "staraptor", "talonflame", "togekiss", "gliscor", "alakazam", "metagross", "espeon", "gardevoir", "scizor", "heracross", "galvantula", "durant", "tyranitar", "aerodactyl", "lycanroc", "gigalith", "gengar", "chandelure", "mimikyu", "dusknoir", "dragonite", "garchomp", "haxorus", "salamence", "hydreigon", "umbreon", "bisharp", "absol", "aegislash", "aggron", "skarmory", "empoleon", "sylveon", "clefable", "florges", "azumarill"};
}
