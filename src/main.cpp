#include <iostream>
#include <iomanip>
#include <vector>
#include <string>
#include <random>
#include <algorithm>
#include "data/pokeDex.h"
#include "trainer/trainer.h"
#include "render/gameWindow.h"
using namespace std;

int main() {
    vector<string> roster = getAllPokemonNames();

    cout << "=== Pokemon Battle Simulator ===" << endl << endl;
    cout << "Choose your team of 3 Pokemon from the roster:" << endl << endl;
    for(size_t i = 0; i < roster.size(); i++){
        cout << setw(3) << (i + 1) << ". " << left << setw(15) << roster[i] << right;
        if((i + 1) % 3 == 0) cout << endl;
    }
    cout << endl;

    //Read 3 distinct, in-range picks.
    vector<int> picks;
    while(picks.size() < 3){
        cout << "Enter choice #" << (picks.size() + 1) << " (1-" << roster.size() << "): ";
        int choice;
        cin >> choice;
        if(choice < 1 || choice > (int)roster.size()){
            cout << "That number is out of range. Try again." << endl;
            continue;
        }
        if(find(picks.begin(), picks.end(), choice - 1) != picks.end()){
            cout << "You already picked that one. Choose a different Pokemon." << endl;
            continue;
        }
        picks.push_back(choice - 1);
    }

    vector<BattlePokemon> yourTeam;
    for(int idx : picks) yourTeam.push_back(getPokemon(roster[idx]));

    //Rival gets 3 random distinct Pokemon.
    mt19937 gen(random_device{}());
    vector<int> pool(roster.size());
    for(size_t i = 0; i < pool.size(); i++) pool[i] = (int)i;
    shuffle(pool.begin(), pool.end(), gen);
    vector<BattlePokemon> rivalTeam;
    for(int i = 0; i < 3; i++) rivalTeam.push_back(getPokemon(roster[pool[i]]));

    Trainer you(yourTeam, "You");
    Trainer rival(rivalTeam, "Rival");

    //Launch the graphical battle screen with the chosen teams.
    runGameWindow(you, rival);

    return 0;
}
