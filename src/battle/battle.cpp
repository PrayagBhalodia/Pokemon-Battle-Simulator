#include "battle.h"
#include <iostream>
#include <vector>
#include <random>
using namespace std;

Battle ::Battle(BattlePokemon& self , BattlePokemon& target) : self(self), target(target), gen(random_device{}()){}

//Shows the player's moves and reads a validated, usable move index from stdin.
int Battle::promptPlayerMove(BattlePokemon& pokemon){
    bool anyUsable = false;
    cout << pokemon.getName() << "'s moves:" << endl;
    for(int i = 0 ; i < pokemon.getMoveCount() ; i++){
        BattleMove& move = pokemon.getMove(i);
        cout << i+1 << ". " << move.getName() << " " << move.getType()<< " " << move.getCurrentPP() << "/" << move.getMaxPP() << " PP" << endl;
        if(move.getCurrentPP() > 0) {
            anyUsable = true;
        }
    }
    if(!anyUsable){
        return -1;
    }

    int index;
    cout << "Select the index of the move: ";
    cin >> index;
    while(index < 1 || index > pokemon.getMoveCount() || pokemon.getMove(index-1).getCurrentPP() == 0){
        cout << "Please provide a valid index: ";
        cin >> index;
    }
    return index - 1;
}

//Picks a random move index among the moves that still have PP
int Battle::chooseRandomMove(BattlePokemon& pokemon){
    vector<int> usable;
    for(int i = 0 ; i < pokemon.getMoveCount() ; i++){
        if(pokemon.getMove(i).getCurrentPP() > 0){
            usable.push_back(i);
        }
    }
    if(usable.empty()){
        return -1;
    }
    uniform_int_distribution<int> distrib(0, usable.size()-1);
    return usable[distrib(gen)];
}

//Returns true with `percent`% probability. 100+ -> always, 0- -> never.
bool Battle::rollChance(int percent){
    if(percent >= 100) return true;
    if(percent <= 0)   return false;
    uniform_int_distribution<int> distrib(1, 100);
    return distrib(gen) <= percent;
}

//Damage calculation: stat split, burn halving, and type effectiveness.
int Battle::calculateDamage(BattlePokemon& attacker, BattlePokemon& defender, BattleMove& move){
    string dmgClass = move.getDamageClass();
    int attackStat, defenceStat;
    if(dmgClass == "physical"){
        attackStat  = attacker.getAttack();
        defenceStat = defender.getDefence();
    }
    else if(dmgClass == "special"){
        attackStat  = attacker.getSpAttack();
        defenceStat = defender.getSpDefence();
    }
    else{
        return 0;   
    }
    if(defenceStat <= 0) defenceStat = 1;   
    float ratio = (float)attackStat / defenceStat;
    int damage = (int)(move.getAttackPower() * ratio);

    if(dmgClass == "physical" && attacker.getStatus() == "burn"){
        damage /= 2;
    }

    //type effectiveness
    vector<string> defenceTypes;
    for(int i = 0 ; i < defender.getTypeCount() ; i++){
        defenceTypes.push_back(defender.getType(i));
    }
    float typeMult = typeChart.getNetMultiplier(move.getType(), defenceTypes);
    damage = (int)(damage * typeMult);

    if(typeMult == 0){
        cout << "It doesn't affect " << defender.getName() << "..." << endl;
    }
    else if(typeMult > 1){
        cout << "It's super effective!" << endl;
    }
    else if(typeMult < 1){
        cout << "It's not very effective..." << endl;
    }

    return damage;
}

//End-of-turn tick for damaging statuses (burn, poison).
void Battle::applyStatusEffect(BattlePokemon& p){
    string s = p.getStatus();
    if(s == "burn"){
        int dmg = p.getMaxHP() / 16;
        if(dmg < 1) dmg = 1;
        p.takeDamage(dmg);
        cout << p.getName() << " is hurt by its burn! (-" << dmg << " HP)" << endl;
    }
    else if(s == "poison"){
        int dmg = p.getMaxHP() / 8;
        if(dmg < 1) dmg = 1;
        p.takeDamage(dmg);
        cout << p.getName() << " is hurt by poison! (-" << dmg << " HP)" << endl;
    }
}


//Applies a full move: PP, accuracy, damage, healing, and status effect.
void Battle::executeMove(BattlePokemon& attacker, BattlePokemon& defender, BattleMove& move){
    string atkStatus = attacker.getStatus();

    if(attacker.getSleepForTurns() > 1){
        cout << attacker.getName() << " is " << (atkStatus=="freeze"?"frozen solid":"fast asleep") << "!" << endl;
        attacker.decreaseSleepForTurns();
        return;
    }
    else if(attacker.getSleepForTurns() == 1){
        cout << attacker.getName() << (atkStatus=="freeze"?" thawed out!":" woke up!") << endl;
        attacker.decreaseSleepForTurns();
        attacker.changeStatus("none");
    }
    else if(atkStatus == "paralysis"){
        if(rollChance(25)){
            cout << attacker.getName() << " is fully paralyzed! It can't move!" << endl;
            return;
        }
    }

    move.usePP();
    cout << attacker.getName() << " used " << move.getName() << "!" << endl;

    if(!rollChance(move.getAccuracy())){
        cout << attacker.getName() << "'s attack missed!" << endl;
        return;
    }

    int damage = calculateDamage(attacker, defender, move);
    if(damage > 0){
        defender.takeDamage(damage);
    }

    if(move.getHealingPercentage() > 0){
        move.healSelf(attacker);
        cout << attacker.getName() << "'s HP Restored !" << endl;
    }

    string effect = move.getStatusEffect();
    if(effect != "none"){
        //ailmentChance == 0 means "guaranteed when the move hits" (primary-effect moves).
        //ailmentChance > 0 means roll that percent (secondary effects like burn).
        bool applies = (move.getAilmentChance() == 0) || rollChance(move.getAilmentChance());

        BattlePokemon& recipient = (move.getTarget() == "user") ? attacker : defender;

        //only one major status at a time: it fizzles if the recipient already has one
        if(applies && recipient.getStatus() == "none"){
            if(move.getTarget() == "user") {
                move.changeOwnStatus(attacker, effect);
            }
            else{
                move.changeOppStatus(defender, effect);
            }                            

            if(effect == "sleep" || effect == "freeze"){
                uniform_int_distribution<int> distrib(1, 5);
                recipient.setSleepForTurns(distrib(gen));
            }
            cout << recipient.getName() << " is now " << effect << "!" << endl;
        }
    }
}

//Turn order: higher priority wins; else higher speed; else a coin flip.
bool Battle::selfMovesFirst(BattleMove& userMove, BattleMove& targetMove){
    if(userMove.getPriority() != targetMove.getPriority()){
        return userMove.getPriority() > targetMove.getPriority();
    }
    int selfSpeed   = (self.getStatus()   == "paralysis") ? self.getSpeed()   / 2 : self.getSpeed();
    int targetSpeed = (target.getStatus() == "paralysis") ? target.getSpeed() / 2 : target.getSpeed();
    if(selfSpeed != targetSpeed){
        return selfSpeed > targetSpeed;
    }
    uniform_int_distribution<int> coin(0, 1);
    return coin(gen) == 0;
}

void Battle::battleSimulation(){
    while(true){
        int selfIndex   = promptPlayerMove(self);
        int targetIndex = chooseRandomMove(target);

        //Fallback when a pokemon has no PP left on any move: Struggle, a weak physical move that always hits. 
        BattleMove struggle("struggle", "normal", "none", "physical", "opponent",0, 100, 0, 0, 1, 10);

        BattleMove& userMove   = (selfIndex   == -1) ? struggle : self.getMove(selfIndex);
        BattleMove& targetMove = (targetIndex == -1) ? struggle : target.getMove(targetIndex);

        //resolve both moves in the correct order, checking for a faint after each
        if(selfMovesFirst(userMove, targetMove)){
            executeMove(self, target, userMove);
            if(target.isFainted()){ 
                cout << self.getName()   << " wins!" << endl; break; 
            }
            executeMove(target, self, targetMove);
            if(self.isFainted())  { 
                cout << target.getName() << " wins!" << endl; break; 
            }
        }
        else{
            executeMove(target, self, targetMove);
            if(self.isFainted())  { 
                cout << target.getName() << " wins!" << endl; break; 
            }
            executeMove(self, target, userMove);
            if(target.isFainted()){ 
                cout << self.getName()   << " wins!" << endl; break; 
            }
        }

        //end-of-turn: burn/poison chip damage
        applyStatusEffect(self);
        if(self.isFainted())  { cout << target.getName() << " wins!" << endl; break; }
        applyStatusEffect(target);
        if(target.isFainted()){ cout << self.getName()   << " wins!" << endl; break; }

        cout << "-- " << self.getName()   << ": " << self.getCurrentHP()   << "/" << self.getMaxHP()   << " HP | "<< target.getName() << ": " << target.getCurrentHP() << "/" << target.getMaxHP() << " HP --"<< endl << endl;
    }
}
