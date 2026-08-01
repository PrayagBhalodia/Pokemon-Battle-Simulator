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
        string status;
    
    public:
        Pokemon(string name, vector<string> type, int maxHP, int attack, int speed, int defence, int sp_attack, int sp_defence);
        string getName();
        int getLevel();
        string getType(int index);
        int getMaxHP();
        int getCurrentHP();
        int getAttack();
        int getSpeed();
        int getDefence();
        int getSpAttack();
        int getSpDefence();
        string getStatus();
        void takeDamage(int amount);
        void changeStatus(string newStatus);
        bool isFainted();
};
