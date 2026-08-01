#include "pokemon.h"
using namespace std;

Pokemon :: Pokemon(string name ,vector<string> type ,int maxHP,int attack,int speed,int defence,int sp_attack,int sp_defence){
    this->name=name;
    this->type=type;
    this->level=50;
    this->maxHP=maxHP;
    this->currentHP=maxHP;
    this->attack=attack;
    this->speed=speed;
    this->defence=defence;
    this->sp_attack=sp_attack;
    this->sp_defence=sp_defence;
    this->status="None";
    this->faint = false;
}
string Pokemon:: getName(){
    return this->name;
}
int Pokemon:: getLevel(){
    return this->level;
}
string Pokemon::  getType(int index){
    return this->type[index];
}
int Pokemon:: getMaxHP(){
    return this->maxHP;
}
int Pokemon:: getCurrentHP(){
    return this->currentHP;
}
int Pokemon:: getAttack(){
    return this->attack;
}
int Pokemon:: getSpeed(){
    return this->speed;
}
int Pokemon:: getDefence(){
    return this->defence;
}
int Pokemon:: getSpAttack(){
    return this->sp_attack;
}
int Pokemon:: getSpDefence(){
    return this->sp_defence;
}
string Pokemon::getStatus(){
    return this->status;
}
void Pokemon::takeDamage(int amount){
    if(this->currentHP-amount<=0){
        this->faint = true;
        this->currentHP=0;
    }
    else{
        this->currentHP-=amount;
    }
}
void Pokemon::changeStatus(string newStatus){
    this->status = newStatus ; 
}
bool Pokemon::isFainted(){
    return this->faint;
}