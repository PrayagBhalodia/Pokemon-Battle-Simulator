#include "battle.h"
#include <vector>
using namespace std;

Battle ::Battle(Trainer& user , Trainer& opponent) : self(user), target(opponent), gen(random_device{}()){}

//Record the message together with a snapshot of both actives' state right now,
//so the UI can step through HP changes one line at a time.
void Battle::log(const string& msg){
    BattlePokemon& o = target.getActivePokemon();
    BattlePokemon& y = self.getActivePokemon();
    BattleEvent e;
    e.message = msg;
    e.oppName = o.getName(); e.oppLevel = o.getLevel(); e.oppHp = o.getCurrentHP(); e.oppMax = o.getMaxHP(); e.oppStatus = o.getStatus();
    e.youName = y.getName(); e.youLevel = y.getLevel(); e.youHp = y.getCurrentHP(); e.youMax = y.getMaxHP(); e.youStatus = y.getStatus();
    battleLog.push_back(e);
}

//Picks a random move index among the moves that still have PP (-1 if none).
int Battle::chooseRandomMove(BattlePokemon& pokemon){
    vector<int> usable;
    for(int i = 0 ; i < pokemon.getMoveCount() ; i++){
        if(pokemon.getMove(i).getCurrentPP() > 0) usable.push_back(i);
    }
    if(usable.empty()) return -1;
    uniform_int_distribution<int> distrib(0, usable.size()-1);
    return usable[distrib(gen)];
}

bool Battle::rollChance(int percent){
    if(percent >= 100) return true;
    if(percent <= 0)   return false;
    uniform_int_distribution<int> distrib(1, 100);
    return distrib(gen) <= percent;
}

int Battle::calculateDamage(BattlePokemon& attacker, BattlePokemon& defender, BattleMove& move){
    string dmgClass = move.getDamageClass();
    int attackStat, defenceStat;
    if(dmgClass == "physical"){ attackStat = attacker.getAttack();   defenceStat = defender.getDefence(); }
    else if(dmgClass == "special"){ attackStat = attacker.getSpAttack(); defenceStat = defender.getSpDefence(); }
    else return 0;

    if(defenceStat <= 0) defenceStat = 1;
    float ratio = (float)attackStat / defenceStat;
    int damage = (int)(move.getAttackPower() * ratio);

    if(dmgClass == "physical" && attacker.getStatus() == "burn") damage /= 2;

    vector<string> defenceTypes;
    for(int i = 0 ; i < defender.getTypeCount() ; i++) defenceTypes.push_back(defender.getType(i));
    float typeMult = typeChart.getNetMultiplier(move.getType(), defenceTypes);
    damage = (int)(damage * typeMult);

    lastTypeMult = typeMult;   //caller logs the effectiveness line AFTER applying damage
    return damage;
}

void Battle::applyStatusEffect(BattlePokemon& p){
    string s = p.getStatus();
    if(s == "burn"){
        int dmg = p.getMaxHP() / 16; if(dmg < 1) dmg = 1;
        p.takeDamage(dmg);
        log(p.getName() + " is hurt by its burn!");
    }
    else if(s == "poison"){
        int dmg = p.getMaxHP() / 8; if(dmg < 1) dmg = 1;
        p.takeDamage(dmg);
        log(p.getName() + " is hurt by poison!");
    }
}

void Battle::executeMove(BattlePokemon& attacker, BattlePokemon& defender, BattleMove& move){
    string atkStatus = attacker.getStatus();

    //--- can it act? (sleep / freeze / paralysis) ---
    if(attacker.getSleepForTurns() > 1){
        log(attacker.getName() + (atkStatus == "freeze" ? " is frozen solid!" : " is fast asleep!"));
        attacker.decreaseSleepForTurns();
        return;
    }
    else if(attacker.getSleepForTurns() == 1){
        log(attacker.getName() + (atkStatus == "freeze" ? " thawed out!" : " woke up!"));
        attacker.decreaseSleepForTurns();
        attacker.changeStatus("none");
    }
    else if(atkStatus == "paralysis"){
        if(rollChance(25)){ log(attacker.getName() + " is fully paralyzed!"); return; }
    }

    move.usePP();
    log(attacker.getName() + " used " + move.getName() + "!");

    if(!rollChance(move.getAccuracy())){ log(attacker.getName() + "'s attack missed!"); return; }

    int damage = calculateDamage(attacker, defender, move);
    if(damage > 0) defender.takeDamage(damage);

    //effectiveness line logged AFTER the hit lands, so its snapshot shows the new HP
    if(lastTypeMult == 0)      log("It doesn't affect " + defender.getName() + "...");
    else if(lastTypeMult > 1)  log("It's super effective!");
    else if(lastTypeMult < 1)  log("It's not very effective...");
    else if(damage > 0)        log("It hit " + defender.getName() + "!");

    if(move.getHealingPercentage() > 0){
        move.healSelf(attacker);
        log(attacker.getName() + " restored its HP!");
    }

    string effect = move.getStatusEffect();
    if(effect != "none"){
        bool applies = (move.getAilmentChance() == 0) || rollChance(move.getAilmentChance());
        BattlePokemon& recipient = (move.getTarget() == "user") ? attacker : defender;
        if(applies && recipient.getStatus() == "none"){
            if(move.getTarget() == "user") move.changeOwnStatus(attacker, effect);
            else                            move.changeOppStatus(defender, effect);
            if(effect == "sleep" || effect == "freeze"){
                uniform_int_distribution<int> distrib(1, 5);
                recipient.setSleepForTurns(distrib(gen));
            }
            log(recipient.getName() + " is now " + effect + "!");
        }
    }
}

bool Battle::selfMovesFirst(BattleMove& userMove, BattleMove& targetMove){
    if(userMove.getPriority() != targetMove.getPriority())
        return userMove.getPriority() > targetMove.getPriority();
    BattlePokemon& s = self.getActivePokemon();
    BattlePokemon& t = target.getActivePokemon();
    int selfSpeed   = (s.getStatus() == "paralysis") ? s.getSpeed() / 2 : s.getSpeed();
    int targetSpeed = (t.getStatus() == "paralysis") ? t.getSpeed() / 2 : t.getSpeed();
    if(selfSpeed != targetSpeed) return selfSpeed > targetSpeed;
    uniform_int_distribution<int> coin(0, 1);
    return coin(gen) == 0;
}

int Battle::randomAliveIndex(Trainer& side){
    vector<int> alive;
    for(int i = 0; i < side.getTeamSize(); i++)
        if(!side.getPokemon(i).isFainted()) alive.push_back(i);
    uniform_int_distribution<int> distrib(0, alive.size()-1);
    return alive[distrib(gen)];
}

//Handle a fainted active. Opponent auto-replaces (random); the player is asked to
//switch by the UI (needsSwitch flag). Returns true if that side is wiped out.
bool Battle::resolveFaint(Trainer& side){
    if(!side.getActivePokemon().isFainted()) return false;
    log(side.getActivePokemon().getName() + " fainted!");

    if(!side.hasAlivePokemon()){
        over = true;
        playerIsWinner = (&side != &self);
        log(playerIsWinner ? "You won the battle!" : "You lost the battle...");
        return true;
    }
    if(&side == &self){
        needsSwitch = true;   //UI will bring in the replacement
    } else {
        side.switchTo(randomAliveIndex(side));
        log("The rival sent out " + side.getActivePokemon().getName() + "!");
    }
    return false;
}

void Battle::takeTurnWithMove(int moveIndex){
    battleLog.clear();
    if(over) return;

    BattleMove struggle("struggle", "normal", "none", "physical", "opponent", 0, 100, 0, 0, 1, 10);
    BattlePokemon& sp = self.getActivePokemon();
    BattlePokemon& tp = target.getActivePokemon();

    bool valid = (moveIndex >= 0 && moveIndex < sp.getMoveCount() && sp.getMove(moveIndex).getCurrentPP() > 0);
    BattleMove& userMove   = valid ? sp.getMove(moveIndex) : struggle;
    int tIndex             = chooseRandomMove(tp);
    BattleMove& targetMove = (tIndex == -1) ? struggle : tp.getMove(tIndex);

    Trainer* first;  BattleMove* firstMove;
    Trainer* second; BattleMove* secondMove;
    if(selfMovesFirst(userMove, targetMove)){
        first = &self;   firstMove = &userMove;   second = &target; secondMove = &targetMove;
    } else {
        first = &target; firstMove = &targetMove; second = &self;  secondMove = &userMove;
    }

    executeMove(first->getActivePokemon(), second->getActivePokemon(), *firstMove);
    if(second->getActivePokemon().isFainted()){
        if(resolveFaint(*second)) return;      //battle over
        if(needsSwitch) return;                //player must switch
        //opponent that was knocked out and replaced does not act this turn
    } else {
        executeMove(second->getActivePokemon(), first->getActivePokemon(), *secondMove);
        if(first->getActivePokemon().isFainted()){
            if(resolveFaint(*first)) return;
            if(needsSwitch) return;
        }
    }

    //end-of-turn burn/poison
    applyStatusEffect(self.getActivePokemon());
    if(resolveFaint(self)) return;
    if(needsSwitch) return;
    applyStatusEffect(target.getActivePokemon());
    if(resolveFaint(target)) return;
}

void Battle::takeTurnWithSwitch(int teamIndex){
    battleLog.clear();
    if(over) return;

    self.switchTo(teamIndex);
    log("Go, " + self.getActivePokemon().getName() + "!");

    BattleMove struggle("struggle", "normal", "none", "physical", "opponent", 0, 100, 0, 0, 1, 10);
    int tIndex = chooseRandomMove(target.getActivePokemon());
    BattleMove& targetMove = (tIndex == -1) ? struggle : target.getActivePokemon().getMove(tIndex);
    executeMove(target.getActivePokemon(), self.getActivePokemon(), targetMove);
    if(resolveFaint(self)) return;
    if(needsSwitch) return;

    applyStatusEffect(self.getActivePokemon());
    if(resolveFaint(self)) return;
    if(needsSwitch) return;
    applyStatusEffect(target.getActivePokemon());
    if(resolveFaint(target)) return;
}

void Battle::forcePlayerSwitch(int teamIndex){
    battleLog.clear();
    self.switchTo(teamIndex);
    needsSwitch = false;
    log("Go, " + self.getActivePokemon().getName() + "!");
}
