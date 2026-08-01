#pragma once

#include <iostream>
#include <string>
#include <vector>
using namespace std;

class BattlePokemon; // Forward Declaration Case (To Prevent circular Depencency)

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
    void changeOppStatus(BattlePokemon &target,string newStatus);
    void changeOwnStatus(BattlePokemon &self,string newStatus);
    void healSelf(BattlePokemon &self , int amount);
    void usePP();
    bool hasPP();
};
