#include <iostream>
#include <vector>
#include "core/pokemon.h"
#include "core/battleMove.h"
#include "core/battlePokemon.h"
#include "trainer/trainer.h"
#include "battle/battle.h"
using namespace std;

int main() {
    cout << "=== Pokemon Battle Simulator ===" << endl << endl;

    //BattleMove args: name, type, statusEffect, damageClass, target, priority, accuracy, ailmentChance, healingPercentage, maxPP, attackPower

    //--- player-side moves ---
    BattleMove tackle("tackle", "normal", "none", "physical", "opponent", 0, 100, 0, 0, 35, 40);
    BattleMove sludgeBomb("sludge-bomb", "poison", "poison", "special", "opponent", 0, 100, 30, 0, 10, 90);
    BattleMove gigaDrain("giga-drain", "grass", "none", "special", "opponent", 0, 100, 0, 0, 10, 75);
    BattleMove synthesis("synthesis", "grass", "none", "status", "user", 0, 100, 0, 50, 5, 0);
    BattleMove thunderbolt("thunderbolt", "electric", "paralysis", "special", "opponent", 0, 100, 10, 0, 15, 90);
    BattleMove quickAttack("quick-attack", "normal", "none", "physical", "opponent", 1, 100, 0, 0, 30, 40);
    BattleMove thunderWave("thunder-wave", "electric", "paralysis", "status", "opponent", 0, 90, 0, 0, 20, 0);
    BattleMove flamethrower("flamethrower", "fire", "burn", "special", "opponent", 0, 100, 10, 0, 15, 90);
    BattleMove ember("ember", "fire", "burn", "special", "opponent", 0, 100, 30, 0, 25, 40);
    BattleMove scratch("scratch", "normal", "none", "physical", "opponent", 0, 100, 0, 0, 35, 50);
    BattleMove willOWisp("will-o-wisp", "fire", "burn", "status", "opponent", 0, 85, 0, 0, 15, 0);

    //--- opponent-side moves ---
    BattleMove hydroPump("hydro-pump", "water", "none", "special", "opponent", 0, 80, 0, 0, 5, 110);
    BattleMove iceBeam("ice-beam", "ice", "freeze", "special", "opponent", 0, 100, 10, 0, 10, 90);
    BattleMove bite("bite", "dark", "none", "physical", "opponent", 0, 100, 0, 0, 25, 60);
    BattleMove rockThrow("rock-throw", "rock", "none", "physical", "opponent", 0, 90, 0, 0, 15, 50);
    BattleMove earthquake("earthquake", "ground", "none", "physical", "opponent", 0, 100, 0, 0, 10, 100);
    BattleMove shadowBall("shadow-ball", "ghost", "none", "special", "opponent", 0, 100, 20, 0, 15, 80);
    BattleMove hypnosis("hypnosis", "psychic", "sleep", "status", "opponent", 0, 60, 0, 0, 20, 0);
    BattleMove lick("lick", "ghost", "paralysis", "physical", "opponent", 0, 100, 30, 0, 30, 30);

    //BattlePokemon args: name, type, maxHP, attack, speed, defence, sp_attack, sp_defence, moves

    //--- MY team ---
    BattlePokemon venusaur("Venusaur", {"grass", "poison"}, 160, 62, 80, 63, 82, 80,{sludgeBomb, gigaDrain, synthesis, tackle});
    BattlePokemon pikachu("Pikachu", {"electric"}, 120, 55, 120, 40, 50, 50,{thunderbolt, quickAttack, thunderWave, tackle});
    BattlePokemon charizard("Charizard", {"fire", "flying"}, 150, 84, 100, 78, 85, 85,{flamethrower, ember, scratch, willOWisp});

    //--- OPPONENT team ---
    BattlePokemon blastoise("Blastoise", {"water"}, 160, 83, 78, 100, 85, 105,{hydroPump, iceBeam, bite, tackle});
    BattlePokemon golem("Golem", {"rock", "ground"}, 160, 120, 45, 130, 55, 65,{rockThrow, earthquake, tackle, bite});
    BattlePokemon gengar("Gengar", {"ghost", "poison"}, 140, 65, 110, 60, 130, 75,{shadowBall, sludgeBomb, hypnosis, lick});

    Trainer you({venusaur, pikachu, charizard}, "You");
    Trainer rival({blastoise, golem, gengar}, "Rival");

    Battle battle(you, rival);
    battle.battleSimulation();

    return 0;
}
