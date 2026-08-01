#include <iostream>
#include "core/pokemon.h"

int main() {
    std::cout << "Battle sim starting" << std::endl;

    Pokemon pikachu("Pikachu", {"Electric"}, 35, 55, 40, 50, 50, 50);
    std::cout << pikachu.getName() << " has " << pikachu.getCurrentHP() << " HP" << std::endl;

    pikachu.takeDamage(40);
    std::cout << pikachu.getName() << " fainted? " << pikachu.isFainted() << std::endl;

    return 0;
}