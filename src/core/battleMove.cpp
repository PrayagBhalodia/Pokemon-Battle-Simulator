#include "battleMove.h"
#include "battlePokemon.h"
using namespace std;
BattleMove ::BattleMove(string name, string type, string statusEffect, int priority, int maxPP, int attackPower)
{
    this->name = name;
    this->type = type;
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
void BattleMove :: healSelf(BattlePokemon &self , int amount){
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