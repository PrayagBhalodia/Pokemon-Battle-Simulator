#include "battleMove.h"
#include "battlePokemon.h"
using namespace std;

BattleMove ::BattleMove(string name, string type, string statusEffect,string damageClass,string target, int priority, int accuracy ,int ailmentChance ,int healingPercentage, int maxPP, int attackPower)
{
    this->ailmentChance=ailmentChance;
    this->name = name;
    this->target = target;
    this->damageClass=damageClass;
    this->type = type;
    this->healingPercentage = healingPercentage;
    this->accuracy = accuracy;
    this->statusEffect = statusEffect;
    this->priority = priority;
    this->maxPP = maxPP;
    this->currentPP = maxPP;
    this->attackPower = attackPower;
}
// get functions
string BattleMove ::getName() { return this->name; }
string BattleMove ::getType() { return this->type; }
string BattleMove ::getStatusEffect() { return this->statusEffect; }
string BattleMove ::getDamageClass() { return this->damageClass; }
string BattleMove ::getTarget() { return this->target; }
int BattleMove ::getAilmentChance() { return this->ailmentChance;}
int BattleMove ::getHealingPercentage() { return this->healingPercentage; }
int BattleMove ::getAccuracy() {return this->accuracy;}
int BattleMove ::getPriority() { return this->priority; }
int BattleMove ::getMaxPP() { return this->maxPP; }
int BattleMove ::getCurrentPP() { return this->currentPP; }
int BattleMove ::getAttackPower() { return this->attackPower; }
// change funcions
void BattleMove :: changeCurrentPP(int amount){
    if (this->currentPP > amount){
        this->currentPP -= amount;
    }
    else{
        this->currentPP = 0;
    }
}
//special functions
void BattleMove :: changeOppStatus(BattlePokemon &target,string newStatus){
    target.changeStatus(newStatus);
};
void BattleMove :: changeOwnStatus(BattlePokemon &self,string newStatus){
    self.changeStatus(newStatus);
};
void BattleMove :: healSelf(BattlePokemon &self){
    int amount = (int)(self.getMaxHP()*this->healingPercentage/100);
    if(amount+self.getCurrentHP()>self.getMaxHP()){
        self.setCurrentHP(self.getMaxHP());
    }
    else{
        self.setCurrentHP(amount+self.getCurrentHP());
    }
    
};
void BattleMove :: usePP(){
    if (this->currentPP >= 1){
        this->currentPP -= 1;
    }
    else{
        this->currentPP = 0;
    }
};
bool BattleMove :: hasPP(){
    return (this->currentPP)>0;
};