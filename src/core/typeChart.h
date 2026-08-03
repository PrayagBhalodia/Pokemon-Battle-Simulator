#pragma once

#include <iostream>
#include <string>
#include <vector>
#include <map>
using namespace std;

class TypeChart{
    private:
        float multiplier [18][18];
        map <string,int> typeToIndex;

    public:
        TypeChart();
        float getNetMultiplier(string attackType ,vector <string> pokemonType);
};
