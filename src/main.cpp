#include <iostream>
#include <vector>
#include "core/pokemon.h"
#include "core/battleMove.h"
#include "core/battlePokemon.h"
#include "battle/battle.h"
using namespace std;

int main() {
    cout << "=== Pokemon Battle Simulator (status-effect test) ===" << endl;

    BattleMove spore("spore", "grass", "sleep", "status", "opponent", 0, 100, 0, 0, 15, 0);
    BattleMove thunderWave("thunder-wave", "electric", "paralysis", "status", "opponent", 0, 90, 0, 0, 20, 0);
    BattleMove willOWisp("will-o-wisp", "fire", "burn", "status", "opponent", 0, 85, 0, 0, 15, 0);
    BattleMove toxic("toxic", "poison", "poison", "status", "opponent", 0, 90, 0, 0, 10, 0);

    BattleMove iceBeam("ice-beam", "ice", "freeze", "special", "opponent", 0, 100, 40, 0, 10, 70);
    BattleMove ember("ember", "fire", "burn", "special", "opponent", 0, 100, 30, 0, 25, 40);
    BattleMove scratch("scratch", "normal", "none", "physical", "opponent", 0, 100, 0, 0, 35, 50);
    BattleMove quickAttack("quick-attack", "normal", "none", "physical", "opponent", 1, 100, 0, 0, 30, 40);

    vector<BattleMove> venusaurMoves  = {spore, thunderWave, willOWisp, toxic};
    vector<BattleMove> charizardMoves = {iceBeam, ember, scratch, quickAttack};

    BattlePokemon venusaur("Venusaur", {"grass", "poison"}, 140, 60, 80, 60, 70, 70, venusaurMoves);
    BattlePokemon charizard("Charizard", {"fire", "flying"}, 130, 64, 100, 58, 80, 60, charizardMoves);

    cout << venusaur.getName() << " vs "<< charizard.getName() << endl << endl;

    Battle battle(venusaur, charizard);
    battle.battleSimulation();

    return 0;
}
