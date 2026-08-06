#pragma once

#include <random>
#include <string>
#include <vector>
#include "../trainer/trainer.h"
#include "../core/battlePokemon.h"
#include "../core/battleMove.h"
#include "../core/typeChart.h"

//One line of battle narration plus a snapshot of both active Pokemon at that
//moment, so the UI can reveal HP changes one message at a time.
struct BattleEvent{
    std::string message;
    std::string oppName;  int oppLevel;  int oppHp;  int oppMax;  std::string oppStatus;
    std::string youName;  int youLevel;  int youHp;  int youMax;  std::string youStatus;
};

class Battle{
    private:
        Trainer& self;
        Trainer& target;
        std::mt19937 gen;
        TypeChart typeChart;

        //Instead of printing, turn events are appended here for the UI to read.
        std::vector<BattleEvent> battleLog;
        float lastTypeMult = 1.0f;     //set by calculateDamage, read for the effectiveness line
        bool over = false;             //battle finished?
        bool playerIsWinner = false;   //if over, did the player win?
        bool needsSwitch = false;      //player's active fainted -> UI must send in a replacement

        void log(const std::string& msg);   //appends the message + a current HP snapshot

        int  chooseRandomMove(BattlePokemon& pokemon);
        bool rollChance(int percent);
        int  calculateDamage(BattlePokemon& attacker, BattlePokemon& defender, BattleMove& move);
        void applyStatusEffect(BattlePokemon& p);
        void executeMove(BattlePokemon& attacker, BattlePokemon& defender, BattleMove& move);
        bool selfMovesFirst(BattleMove& userMove, BattleMove& targetMove);
        int  randomAliveIndex(Trainer& side);
        bool resolveFaint(Trainer& side);   //returns true if the battle is now over

    public:
        Battle(Trainer& self, Trainer& target);

        //--- turn API driven by the UI (each call rebuilds the log with what happened) ---
        void takeTurnWithMove(int moveIndex);    //player attacks; opponent responds
        void takeTurnWithSwitch(int teamIndex);  //player switches (costs the turn); opponent attacks
        void forcePlayerSwitch(int teamIndex);   //send in a replacement after a faint (no opponent turn)

        const std::vector<BattleEvent>& getLog() const { return battleLog; }
        bool isOver() const            { return over; }
        bool playerWon() const         { return playerIsWinner; }
        bool needsPlayerSwitch() const { return needsSwitch; }
};
