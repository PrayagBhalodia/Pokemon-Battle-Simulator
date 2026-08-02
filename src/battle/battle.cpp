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

//Pure damage calculation. Returns 0 for non-damaging (status) moves.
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
        return 0;   //status moves deal no direct damage
    }
    if(defenceStat <= 0) defenceStat = 1;   //guard against divide-by-zero
    float ratio = (float)attackStat / defenceStat;
    return (int)(move.getAttackPower() * ratio);
}

//Applies a full move: PP, accuracy, damage, healing, and status effect.
void Battle::executeMove(BattlePokemon& attacker, BattlePokemon& defender, BattleMove& move){
    move.usePP();

    //accuracy roll: did the move connect at all?
    if(!rollChance(move.getAccuracy())){
        cout << attacker.getName() << "'s attack missed!" << endl;
        return;
    }

    //damage (physical/special only)
    int damage = calculateDamage(attacker, defender, move);
    if(damage > 0){
        defender.takeDamage(damage);
        cout << attacker.getName() <<" used " << move.getName() <<" !"<<endl;
    }

    //healing
    if(move.getHealingPercentage() > 0){
        move.healSelf(attacker);
        cout << attacker.getName() << "'s HP Restored !" << endl;
    }

    //status effect, with its own independent chance
    string effect = move.getStatusEffect();
    if(effect != "none"){
        //ailmentChance == 0 means "guaranteed when the move hits" (primary-effect moves).
        //ailmentChance > 0 means roll that percent (secondary effects like burn).
        bool applies = (move.getAilmentChance() == 0) || rollChance(move.getAilmentChance());
        if(applies){
            if(move.getTarget() == "user"){
                move.changeOwnStatus(attacker, effect);
                cout << attacker.getName() << " is now " << effect << "!" << endl;
            }
            else{
                move.changeOppStatus(defender, effect);
                cout << defender.getName() << " is now " << effect << "!" << endl;
            }
        }
    }
}

//Turn order: higher priority wins; else higher speed; else a coin flip.
bool Battle::selfMovesFirst(BattleMove& userMove, BattleMove& targetMove){
    if(userMove.getPriority() != targetMove.getPriority()){
        return userMove.getPriority() > targetMove.getPriority();
    }
    if(self.getSpeed() != target.getSpeed()){
        return self.getSpeed() > target.getSpeed();
    }
    uniform_int_distribution<int> coin(0, 1);
    return coin(gen) == 0;
}

void Battle::battleSimulation(){
    while(true){
        int selfIndex   = promptPlayerMove(self);
        int targetIndex = chooseRandomMove(target);

        //Fallback when a pokemon has no PP left on any move: Struggle, a weak physical move that always hits. Created fresh each turn so it always has PP, and declared before the references so it outlives their use.
        BattleMove struggle("struggle", "normal", "none", "physical", "opponent",0, 100, 0, 0, 1, 10);

        BattleMove& userMove   = (selfIndex   == -1) ? struggle : self.getMove(selfIndex);
        BattleMove& targetMove = (targetIndex == -1) ? struggle : target.getMove(targetIndex);

        //resolve both moves in the correct order, checking for a faint after each
        if(selfMovesFirst(userMove, targetMove)){
            executeMove(self, target, userMove);
            if(target.isFainted()){ cout << self.getName()   << " wins!" << endl; break; }
            executeMove(target, self, targetMove);
            if(self.isFainted())  { cout << target.getName() << " wins!" << endl; break; }
        }
        else{
            executeMove(target, self, targetMove);
            if(self.isFainted())  { cout << target.getName() << " wins!" << endl; break; }
            executeMove(self, target, userMove);
            if(target.isFainted()){ cout << self.getName()   << " wins!" << endl; break; }
        }

        //both survived the turn: show the HP standing before the next round
        cout << "-- " << self.getName()   << ": " << self.getCurrentHP()   << "/" << self.getMaxHP()   << " HP | "<< target.getName() << ": " << target.getCurrentHP() << "/" << target.getMaxHP() << " HP --"<< endl << endl;
    }
}
