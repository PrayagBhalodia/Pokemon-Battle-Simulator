#pragma once

#include <iostream>
#include <string>
#include <vector>
#include "../core/battlePokemon.h"

class Trainer{
    private:
        vector <BattlePokemon> team;
        int activeIndex;
        string name;
    
    public:
        Trainer(vector<BattlePokemon> team , string name);
        string getName();
        int getTeamSize();
        int getActiveIndex();
        BattlePokemon& getPokemon(int index);
        BattlePokemon& getActivePokemon();
        bool hasAlivePokemon();
        void switchTo(int index);
};