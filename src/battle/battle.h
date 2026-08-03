#pragma once

#include <random>
#include "../trainer/trainer.h"
#include "../core/battlePokemon.h"
#include "../core/battleMove.h"
#include "../core/typeChart.h"

class Battle{
    private:
        Trainer& self;
        Trainer& target;
        std::mt19937 gen;
        TypeChart typeChart;

        //move selection helpers (return a 0-based move index, or -1 if no usable move)
        int promptPlayerMove(BattlePokemon& pokemon);
        int chooseRandomMove(BattlePokemon& pokemon);

        //turn resolution helpers
        bool rollChance(int percent);                                            //true with `percent`% probability
        int  calculateDamage(BattlePokemon& attacker, BattlePokemon& defender, BattleMove& move);
        void applyStatusEffect (BattlePokemon& self);
        void executeMove(BattlePokemon& attacker, BattlePokemon& defender, BattleMove& move);
        bool selfMovesFirst(BattleMove& userMove, BattleMove& targetMove);       //priority, then speed, then coin flip

        //team/switch helpers
        int  promptSwitchIndex(Trainer& side);   //player picks a valid replacement 
        int  randomAliveIndex(Trainer& side);    //opponent's random replacement 
        bool resolveFaint(Trainer& side);        //replace a fainted active, or return true if the side is wiped out

    public:
        Battle(Trainer& self , Trainer& target);
        void battleSimulation();
};
