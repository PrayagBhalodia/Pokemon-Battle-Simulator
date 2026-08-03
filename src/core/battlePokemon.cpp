#include "battlePokemon.h"

BattlePokemon::BattlePokemon(string name, vector<string> type, int maxHP, int attack, int speed, int defence, int sp_attack, int sp_defence, vector<BattleMove> moves) : pokemon(name, type, maxHP, attack, speed, defence, sp_attack, sp_defence), moveSet(moves) {}

// get functions
string BattlePokemon::getName() { return pokemon.getName(); }
int BattlePokemon::getLevel() { return pokemon.getLevel(); }
string BattlePokemon::getType(int index) { return pokemon.getType(index); }
int BattlePokemon::getTypeCount() { return pokemon.getTypeCount(); }
int BattlePokemon::getMaxHP() { return pokemon.getMaxHP(); }
int BattlePokemon::getCurrentHP() { return pokemon.getCurrentHP(); }
int BattlePokemon::getAttack() { return pokemon.getAttack(); }
int BattlePokemon::getSpeed() { return pokemon.getSpeed(); }
int BattlePokemon::getDefence() { return pokemon.getDefence(); }
int BattlePokemon::getSpAttack() { return pokemon.getSpAttack(); }
int BattlePokemon::getSpDefence() { return pokemon.getSpDefence(); }
int BattlePokemon::getSleepForTurns() { return pokemon.getSleepForTurns(); }
string BattlePokemon::getStatus() { return pokemon.getStatus(); }

// change functions
void BattlePokemon::setSleepForTurns(int n) { pokemon.setSleepForTurns(n); }
void BattlePokemon::decreaseSleepForTurns() { pokemon.decreaseSleepForTurns(); }
void BattlePokemon::setCurrentHP(int HP) { pokemon.setCurrentHP(HP); }
void BattlePokemon::changeCurrentHP(int amount) { pokemon.changeCurrentHP(amount); }
void BattlePokemon::changeAttack(int amount) { pokemon.changeAttack(amount); }
void BattlePokemon::changeSpeed(int amount) { pokemon.changeSpeed(amount); }
void BattlePokemon::changeDefence(int amount) { pokemon.changeDefence(amount); }
void BattlePokemon::changeSpAttack(int amount) { pokemon.changeSpAttack(amount); }
void BattlePokemon::changeSpDefence(int amount) { pokemon.changeSpDefence(amount); }

// special functions
void BattlePokemon::takeDamage(int amount) { pokemon.takeDamage(amount); }
void BattlePokemon::changeStatus(string newStatus) { pokemon.changeStatus(newStatus); }
bool BattlePokemon::isFainted() { return pokemon.isFainted(); }

// moveset access
BattleMove &BattlePokemon::getMove(int index) { return moveSet[index]; }
int BattlePokemon::getMoveCount() { return moveSet.size(); }
