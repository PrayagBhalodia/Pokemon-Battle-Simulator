#include "trainer.h"

Trainer::Trainer(vector<BattlePokemon> team , string name) {
    this->team = team;
    this->activeIndex = 0;
    this->name = name;
}

int Trainer::getTeamSize() {
    return team.size();
}

int Trainer::getActiveIndex() {
    return activeIndex;
}

BattlePokemon& Trainer::getPokemon(int index) {
    return team[index];
}

string Trainer::getName() {
    return name;
}

BattlePokemon& Trainer::getActivePokemon() {
    return team[activeIndex];
}

bool Trainer::hasAlivePokemon() {
    for (int i = 0; i < team.size(); i++) {
        if (!team[i].isFainted()) {
            return true;
        }
    }
    return false;
}

void Trainer::switchTo(int index) {
    if (index >= 0 && index < team.size() && !team[index].isFainted()) {
        activeIndex = index;
    } 
    else {
        cout << "Invalid switch. Either the index is out of bounds or the Pokemon has fainted." << endl;
    }
}