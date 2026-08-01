#include <iostream>
#include "core/pokemon.h"
#include "core/battleMove.h"
#include "core/battlePokemon.h"

int main() {
    std::cout << "Battle sim starting" << std::endl;

    //BattleMove mechanics: name, PP tracking
    BattleMove thunderWave("Thunder Wave", "Electric", "Paralyzed", 0, 20, 0);
    BattleMove recover("Recover", "Normal", "None", 0, 10, 0);
    std::cout << thunderWave.getName() << " PP: " << thunderWave.getCurrentPP() << "/" << thunderWave.getMaxPP() << std::endl;
    thunderWave.usePP();
    std::cout << thunderWave.getName() << " PP after use: " << thunderWave.getCurrentPP() << "/" << thunderWave.getMaxPP() << std::endl;

    //BattlePokemon composes a Pokemon and its moveSet
    vector<BattleMove> pikachuMoves = {thunderWave, recover};
    BattlePokemon pikachu("Pikachu", {"Electric"}, 35, 55, 40, 50, 50, 50, pikachuMoves);
    std::cout << pikachu.getName() << " has " << pikachu.getCurrentHP() << " HP" << std::endl;
    std::cout << pikachu.getName() << " move count: " << pikachu.getMoveCount() << std::endl;
    std::cout << "First move: " << pikachu.getMove(0).getName() << std::endl;

    //changeStatus
    std::cout << pikachu.getName() << " status before: " << pikachu.getStatus() << std::endl;
    pikachu.changeStatus(pikachu.getMove(0).getStatusEffect());
    std::cout << pikachu.getName() << " status after: " << pikachu.getStatus() << std::endl;

    //setCurrentHP raises HP without exceeding maxHP
    pikachu.takeDamage(20);
    std::cout << pikachu.getName() << " HP after damage: " << pikachu.getCurrentHP() << std::endl;
    pikachu.setCurrentHP(pikachu.getMaxHP());
    std::cout << pikachu.getName() << " HP after heal: " << pikachu.getCurrentHP() << std::endl;

    //takeDamage clamps currentHP to 0 and isFainted reports true
    pikachu.takeDamage(40);
    std::cout << pikachu.getName() << " fainted? " << pikachu.isFainted() << std::endl;

    //changeOppStatus/changeOwnStatus/healSelf now operate on BattlePokemon directly
    BattleMove tackle("Tackle", "Normal", "None", 0, 35, 40);
    BattlePokemon opponent("Bulbasaur", {"Grass", "Poison"}, 45, 49, 45, 49, 65, 65, {tackle});

    std::cout << opponent.getName() << " status before: " << opponent.getStatus() << std::endl;
    thunderWave.changeOppStatus(opponent, thunderWave.getStatusEffect());
    std::cout << opponent.getName() << " status after: " << opponent.getStatus() << std::endl;

    std::cout << opponent.getName() << " own status before: " << opponent.getStatus() << std::endl;
    tackle.changeOwnStatus(opponent, "Confused");
    std::cout << opponent.getName() << " own status after: " << opponent.getStatus() << std::endl;

    opponent.takeDamage(20);
    std::cout << opponent.getName() << " HP after damage: " << opponent.getCurrentHP() << std::endl;
    recover.healSelf(opponent, 15);
    std::cout << opponent.getName() << " HP after healSelf: " << opponent.getCurrentHP() << std::endl;

    return 0;
}
