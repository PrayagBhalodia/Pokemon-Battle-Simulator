#include "pokemon.h"
using namespace std;

Pokemon :: Pokemon(string name ,vector<string> type ,int maxHP,int attack,int speed,int defence,int sp_attack,int sp_defence){
    this->name=name;
    this->type=type;
    this->level=100;
    this->maxHP=maxHP;
    this->currentHP=maxHP;
    this->attack=attack;
    this->speed=speed;
    this->defence=defence;
    this->sp_attack=sp_attack;
    this->sp_defence=sp_defence;
    this->status="none";
    this->faint = false;
    this->limit = 0.95;
    this->sleepForTurns=0;
}
//get functions
string Pokemon:: getName(){
    return this->name;
}
int Pokemon :: getSleepForTurns(){
    return this->sleepForTurns;
}
int Pokemon:: getLevel(){
    return this->level;
}
string Pokemon::  getType(int index){
    return this->type[index];
}
int Pokemon:: getTypeCount(){
    return this->type.size();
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
//change functions
void Pokemon :: setCurrentHP(int HP){
    this->currentHP=HP;
}
void Pokemon:: setSleepForTurns (int n){
    this->sleepForTurns = n ;
}
void Pokemon:: decreaseSleepForTurns (){
    this->sleepForTurns -= 1 ;
}
void Pokemon:: changeCurrentHP(int amount){
    if (this->currentHP > amount){
        this->currentHP -= amount;
    }
    else{
        this->currentHP = 0;
    }
}
void Pokemon:: changeAttack(int amount){
    if (this->attack - amount >=this->limit*this->attack){
        this->attack -= amount;
    }
    else{
        this->attack = this->limit*this->attack;
    }
}
void Pokemon:: changeSpeed(int amount){
    if (this->speed - amount >=this->limit*this->speed){
        this->speed -= amount;
    }
    else{
        this->speed = this->limit*this->speed;
    }
}
void Pokemon:: changeDefence(int amount){
    if (this->defence - amount >=this->limit*this->defence){
        this->defence -= amount;
    }
    else{
        this->defence = this->limit*this->defence;
    }
}
void Pokemon:: changeSpAttack(int amount){
    if (this->sp_attack - amount >=this->limit*this->sp_attack){
        this->sp_attack -= amount;
    }
    else{
        this->sp_attack = this->limit*this->sp_attack;
    }
}
void Pokemon:: changeSpDefence(int amount){
    if (this->sp_defence - amount >=this->limit*this->sp_defence){
        this->sp_defence -= amount;
    }
    else{
        this->sp_defence = this->limit*this->sp_defence;
    }
}
//special functions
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