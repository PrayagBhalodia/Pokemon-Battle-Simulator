#include "battle.h"
#include <iostream>
#include <vector>
#include <random>
using namespace std;

Battle ::Battle(Trainer& user , Trainer& opponent) : self(user), target(opponent), gen(random_device{}()){}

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
    BattlePokemon& s = self.getActivePokemon();
    BattlePokemon& t = target.getActivePokemon();
    int selfSpeed   = (s.getStatus() == "paralysis") ? s.getSpeed() / 2 : s.getSpeed();
    int targetSpeed = (t.getStatus() == "paralysis") ? t.getSpeed() / 2 : t.getSpeed();
    if(selfSpeed != targetSpeed){
        return selfSpeed > targetSpeed;
    }
    uniform_int_distribution<int> coin(0, 1);
    return coin(gen) == 0;
}

int Battle::promptSwitchIndex(Trainer& side){
    cout << "Choose a Pokemon to switch to:" << endl;
    for(int i = 0; i < side.getTeamSize(); i++){
        BattlePokemon& p = side.getPokemon(i);
        string tag = p.isFainted() ? " (fainted)" : (i == side.getActiveIndex() ? " (active)" : "");
        cout << i+1 << ". " << p.getName() << " " << p.getCurrentHP() << "/" << p.getMaxHP() << " HP" << tag << endl;
    }
    int idx;
    cin >> idx;
    while(idx < 1 || idx > side.getTeamSize() || side.getPokemon(idx-1).isFainted() || (idx-1) == side.getActiveIndex()){
        cout << "Please provide a valid index: ";
        cin >> idx;
    }
    return idx - 1;
}

int Battle::randomAliveIndex(Trainer& side){
    vector<int> alive;
    for(int i = 0; i < side.getTeamSize(); i++){
        if(!side.getPokemon(i).isFainted()) alive.push_back(i);
    }
    uniform_int_distribution<int> distrib(0, alive.size()-1);
    return alive[distrib(gen)];
}

bool Battle::resolveFaint(Trainer& side){
    if(!side.getActivePokemon().isFainted()) return false;
    cout << side.getActivePokemon().getName() << " fainted!" << endl;

    if(!side.hasAlivePokemon()){
        if(&side == &self){
            cout << "All your Pokemon have fainted. You lose!" << endl;
        }
        else{
            cout << "All opposing Pokemon have fainted. You win!" << endl;
        }
        return true;
    }

    if(&side == &self){
        side.switchTo(promptSwitchIndex(side));
        cout << "Go, " << side.getActivePokemon().getName() << "!" << endl;
    }
    else{
        side.switchTo(randomAliveIndex(side));
        cout << "The opponent sent out " << side.getActivePokemon().getName() << "!" << endl;
    }
    return false;
}

void Battle::battleSimulation(){
    cout << self.getActivePokemon().getName() << " vs " << target.getActivePokemon().getName() << "!" << endl << endl;

    while(true){
        cout << "What will " << self.getName() << " do?" << endl;
        cout << "1. Fight" << endl;
        cout << "2. Switch Pokemon" << endl;
        int choice;
        cin >> choice;
        while(choice != 1 && choice != 2){
            cout << "Invalid choice. Enter 1 (Fight) or 2 (Switch): ";
            cin >> choice;
        }

        BattleMove struggle("struggle", "normal", "none", "physical", "opponent", 0, 100, 0, 0, 1, 10);

        if(choice == 2){
            bool canSwitch = false;
            for(int i = 0; i < self.getTeamSize(); i++){
                if(i != self.getActiveIndex() && !self.getPokemon(i).isFainted()){ canSwitch = true; break; }
            }
            if(!canSwitch){
                cout << "No other Pokemon available to switch to!" << endl;
                continue;   
            }

            self.switchTo(promptSwitchIndex(self));
            cout << "Go, " << self.getActivePokemon().getName() << "!" << endl;

            int tIndex = chooseRandomMove(target.getActivePokemon());
            BattleMove& targetMove = (tIndex == -1) ? struggle : target.getActivePokemon().getMove(tIndex);
            executeMove(target.getActivePokemon(), self.getActivePokemon(), targetMove);
            if(resolveFaint(self)) break;
        }
        else{
            int selfIndex   = promptPlayerMove(self.getActivePokemon());
            int targetIndex = chooseRandomMove(target.getActivePokemon());
            BattleMove& userMove   = (selfIndex   == -1) ? struggle : self.getActivePokemon().getMove(selfIndex);
            BattleMove& targetMove = (targetIndex == -1) ? struggle : target.getActivePokemon().getMove(targetIndex);

            Trainer* first;  BattleMove* firstMove;
            Trainer* second; BattleMove* secondMove;
            if(selfMovesFirst(userMove, targetMove)){
                first = &self;   firstMove = &userMove;
                second = &target; secondMove = &targetMove;
            }
            else{
                first = &target; firstMove = &targetMove;
                second = &self;  secondMove = &userMove;
            }

            executeMove(first->getActivePokemon(), second->getActivePokemon(), *firstMove);
            if(second->getActivePokemon().isFainted()){
                if(resolveFaint(*second)) break;
            }
            else{
                executeMove(second->getActivePokemon(), first->getActivePokemon(), *secondMove);
                if(first->getActivePokemon().isFainted()){
                    if(resolveFaint(*first)) break;
                }
            }
        }

        //End-of-turn burn/poison chip damage for whoever is now active.
        applyStatusEffect(self.getActivePokemon());
        if(resolveFaint(self)) break;
        applyStatusEffect(target.getActivePokemon());
        if(resolveFaint(target)) break;

        BattlePokemon& s = self.getActivePokemon();
        BattlePokemon& t = target.getActivePokemon();
        cout << "-- " << s.getName() << ": " << s.getCurrentHP() << "/" << s.getMaxHP() << " HP | "<< t.getName() << ": " << t.getCurrentHP() << "/" << t.getMaxHP() << " HP --" << endl << endl;
    }
}
