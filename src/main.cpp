#include <iostream>
#include <vector>
#include "core/pokemon.h"
#include "core/battleMove.h"
#include "core/battlePokemon.h"
#include "battle/battle.h"
using namespace std;

int main() {
    cout << "=== Pokemon Battle Simulator ===" << endl;

    //BattleMove args: name, type, statusEffect, damageClass, target,
    //                 priority, accuracy, ailmentChance, healingPercentage, maxPP, attackPower
    //All string data is lowercase to match the comparisons in Battle.

    //--- Pikachu's moves ---
    BattleMove thunderbolt("thunderbolt", "electric", "paralysis", "special", "opponent", 0, 100, 10, 0, 15, 90);
    BattleMove quickAttack("quick-attack", "normal", "none", "physical", "opponent", 1, 100, 0, 0, 30, 40);
    BattleMove thunderWave("thunder-wave", "electric", "paralysis", "status", "opponent", 0, 90, 0, 0, 20, 0);
    BattleMove tackle("tackle", "normal", "none", "physical", "opponent", 0, 100, 0, 0, 35, 40);

    //--- Charmander's moves ---
    BattleMove flamethrower("flamethrower", "fire", "burn", "special", "opponent", 0, 100, 10, 0, 15, 90);
    BattleMove scratch("scratch", "normal", "none", "physical", "opponent", 0, 100, 0, 0, 35, 40);
    BattleMove recover("recover", "normal", "none", "status", "user", 0, 100, 0, 50, 5, 0);
    BattleMove ember("ember", "fire", "burn", "special", "opponent", 0, 100, 10, 0, 25, 40);

    //BattlePokemon args: name, type, maxHP, attack, speed, defence, sp_attack, sp_defence, moves
    vector<BattleMove> pikachuMoves    = {thunderbolt, quickAttack, thunderWave, tackle};
    vector<BattleMove> charmanderMoves = {flamethrower, scratch, recover, ember};

    BattlePokemon pikachu("Pikachu", {"electric"}, 110, 55, 90, 40, 50, 50, pikachuMoves);
    BattlePokemon charmander("Charmander", {"fire"}, 120, 52, 65, 43, 60, 50, charmanderMoves);

    cout << pikachu.getName() << " (" << pikachu.getCurrentHP() << " HP) vs "
         << charmander.getName() << " (" << charmander.getCurrentHP() << " HP)" << endl << endl;

    //You control the first pokemon; the second picks moves at random.
    Battle battle(pikachu, charmander);
    battle.battleSimulation();

    return 0;
}
