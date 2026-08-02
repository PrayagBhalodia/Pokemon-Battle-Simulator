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
    string damageClass;
    string target;
    int ailmentChance;
    int priority;
    int accuracy;
    int healingPercentage;
    int maxPP;
    int currentPP;
    int attackPower;

    public :
    BattleMove(string name , string type , string statusEffect , string damageClass, string target ,int priority ,int accuracy ,int ailmentChance , int healingPercentage, int maxPP , int attackPower);
    //get functions
    string getName();
    string getType();
    string getStatusEffect();
    string getDamageClass();
    string getTarget();
    int getAilmentChance();
    int getHealingPercentage();
    int getPriority();
    int getAccuracy();
    int getMaxPP();
    int getCurrentPP();
    int getAttackPower();
    //change function
    void changeCurrentPP(int amount);
    //special functions
    void changeOppStatus(BattlePokemon &target,string newStatus);
    void changeOwnStatus(BattlePokemon &self,string newStatus);
    void healSelf(BattlePokemon &self);
    void usePP();
    bool hasPP();
};
