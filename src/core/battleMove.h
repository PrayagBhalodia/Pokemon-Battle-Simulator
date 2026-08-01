#pragma once

#include <iostream>
#include <string>
#include <vector>
#include "pokemon.h"
using namespace std;

class BattleMove{
    private : 
    string name;
    string type;
    string statusEffect;
    int priority;
    int maxPP;
    int currentPP;
    int attackPower;

    public :
    BattleMove(string name , string type , string statusEffect , int priority ,int maxPP , int attackPower);
    //get functions
    string getName();
    string getType();
    string getStatusEffect();
    int getPriority();
    int getMaxPP();
    int getCurrentPP();
    int getAttackPower();
    //change function
    void changeCurrentPP(int amount);
    //special functions
    void changeOppStatus(Pokemon &target,string newStatus);
    void changeOwnStatus(Pokemon &self,string newStatus);
    void healSelf(Pokemon &self , int amount);
    void usePP();
    bool hasPP();
};
