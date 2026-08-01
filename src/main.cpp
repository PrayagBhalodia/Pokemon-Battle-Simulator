#include <iostream>
#include "core/pokemon.h"
#include "core/battleMove.h"

int main() {
    std::cout << "Battle sim starting" << std::endl;

    //Basic Pokemon construction and stat access
    Pokemon pikachu("Pikachu", {"Electric"}, 35, 55, 40, 50, 50, 50);
    std::cout << pikachu.getName() << " has " << pikachu.getCurrentHP() << " HP" << std::endl;

    //changeOppStatus applies the move's status effect to the target
    BattleMove thunderWave("Thunder Wave", "Electric", "Paralyzed", 0, 20, 0);
    std::cout << pikachu.getName() << " status before: " << pikachu.getStatus() << std::endl;
    thunderWave.changeOppStatus(pikachu, thunderWave.getStatusEffect());
    std::cout << pikachu.getName() << " status after: " << pikachu.getStatus() << std::endl;

    //usePP decrements currentPP
    thunderWave.usePP();
    std::cout << thunderWave.getName() << " PP: " << thunderWave.getCurrentPP()<< "/" << thunderWave.getMaxPP() << std::endl;

    //healSelf raises currentHP without exceeding maxHP
    BattleMove recover("Recover", "Normal", "None", 0, 10, 0);
    pikachu.takeDamage(20);
    std::cout << pikachu.getName() << " HP after damage: " << pikachu.getCurrentHP() << std::endl;
    recover.healSelf(pikachu, 15);
    std::cout << pikachu.getName() << " HP after heal: " << pikachu.getCurrentHP() << std::endl;

    //takeDamage clamps currentHP to 0 and isFainted reports true
    pikachu.takeDamage(40);
    std::cout << pikachu.getName() << " fainted? " << pikachu.isFainted() << std::endl;

    return 0;
}