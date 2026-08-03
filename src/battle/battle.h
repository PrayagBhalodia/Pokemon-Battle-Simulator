#pragma once

#include <random>
#include "../core/battlePokemon.h"
#include "../core/battleMove.h"
#include "../core/typeChart.h"

class Battle{
    private:
        BattlePokemon& self;
        BattlePokemon& target;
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

    public:
        Battle(BattlePokemon& self , BattlePokemon& target);
        void battleSimulation();
};
