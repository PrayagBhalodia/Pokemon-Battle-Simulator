#pragma once

#include <iostream>
#include <vector>
#include <string>
using namespace std ;

class Pokemon{
    private:
        string name;
        vector<string> type;
        int level;
        int maxHP;
        int currentHP;
        int attack;
        int speed;
        int defence;
        int sp_attack;
        int sp_defence;
        bool faint;
        int sleepForTurns;
        float limit;
        string status;
    
    public:
        Pokemon(string name, vector<string> type, int maxHP, int attack, int speed, int defence, int sp_attack, int sp_defence);
        //get functions
        string getName();
        int getLevel();
        string getType(int index);
        int getTypeCount();
        int getMaxHP();
        int getCurrentHP();
        int getAttack();
        int getSpeed();
        int getDefence();
        int getSpAttack();
        int getSpDefence();
        int getSleepForTurns();
        string getStatus();

        //change functions
        void changeCurrentHP(int amount);
        void setCurrentHP(int HP);
        void setSleepForTurns(int n);
        void decreaseSleepForTurns();
        void changeAttack(int amount);
        void changeSpeed(int amount);
        void changeDefence(int amount);
        void changeSpAttack(int amount);
        void changeSpDefence(int amount);
        
        //special functions
        void takeDamage(int amount);
        void changeStatus(string newStatus);
        bool isFainted();
};
