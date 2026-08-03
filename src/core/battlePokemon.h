#pragma once

#include <string>
#include <vector>
#include "pokemon.h"
#include "battleMove.h"
using namespace std;

class BattlePokemon{
    private:
        Pokemon pokemon;
        vector<BattleMove> moveSet;

    public:
        BattlePokemon(string name, vector<string> type, int maxHP, int attack, int speed,int defence, int sp_attack, int sp_defence, vector<BattleMove> moves);

        //get functions
        string getName();
        int getLevel();
        string getType(int index);
        int getTypeCount();
        int getMaxHP();
        int getCurrentHP();
        int getAttack();
        int getSpeed();
        int getDefence();
        int getSpAttack(); 
        int getSpDefence();
        int getSleepForTurns();
        string getStatus();

        //change functions
        void setCurrentHP(int HP);
        void changeCurrentHP(int amount);
        void changeAttack(int amount);
        void changeSpeed(int amount);
        void changeDefence(int amount);
        void changeSpAttack(int amount);
        void changeSpDefence(int amount);
        void setSleepForTurns(int n);
        void decreaseSleepForTurns();

        //special functions
        void takeDamage(int amount);
        void changeStatus(string newStatus);
        bool isFainted();

        //moveset access
        BattleMove& getMove(int index);
        int getMoveCount();
};
