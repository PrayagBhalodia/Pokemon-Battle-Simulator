#include "typeChart.h"

TypeChart ::TypeChart(){
    this->typeToIndex["normal"] = 0;
    this->typeToIndex["fire"] = 1;
    this->typeToIndex["water"] = 2;
    this->typeToIndex["electric"] = 3;
    this->typeToIndex["grass"] = 4;
    this->typeToIndex["ice"] = 5;
    this->typeToIndex["fighting"] = 6;
    this->typeToIndex["poison"] = 7;
    this->typeToIndex["ground"] = 8;
    this->typeToIndex["flying"] = 9;
    this->typeToIndex["psychic"] = 10;
    this->typeToIndex["bug"] = 11;
    this->typeToIndex["rock"] = 12;
    this->typeToIndex["ghost"] = 13;
    this->typeToIndex["dragon"] = 14;
    this->typeToIndex["dark"] = 15;
    this->typeToIndex["steel"] = 16;
    this->typeToIndex["fairy"] = 17;

    float chart[18][18] = {
        {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0.5, 0, 1, 1, 0.5, 1},
        {1, 0.5, 0.5, 1, 2, 2, 1, 1, 1, 1, 1, 2, 0.5, 1, 0.5, 1, 2, 1},
        {1, 2, 0.5, 1, 0.5, 1, 1, 1, 2, 1, 1, 1, 2, 1, 0.5, 1, 1, 1},
        {1, 1, 2, 0.5, 0.5, 1, 1, 1, 0, 2, 1, 1, 1, 1, 0.5, 1, 1, 1},
        {1, 0.5, 2, 1, 0.5, 1, 1, 0.5, 2, 0.5, 1, 0.5, 2, 1, 0.5, 1, 0.5, 1},
        {1, 0.5, 0.5, 1, 2, 0.5, 1, 1, 2, 2, 1, 1, 1, 1, 2, 1, 0.5, 1},
        {2, 1, 1, 1, 1, 2, 1, 0.5, 1, 0.5, 0.5, 0.5, 2, 0, 1, 2, 2, 0.5},
        {1, 1, 1, 1, 2, 1, 1, 0.5, 0.5, 1, 1, 1, 0.5, 0.5, 1, 1, 0, 2},
        {1, 2, 1, 2, 0.5, 1, 1, 2, 1, 0, 1, 0.5, 2, 1, 1, 1, 2, 1},
        {1, 1, 1, 0.5, 2, 1, 2, 1, 1, 1, 1, 2, 0.5, 1, 1, 1, 0.5, 1},
        {1, 1, 1, 1, 1, 1, 2, 2, 1, 1, 0.5, 1, 1, 1, 1, 0, 0.5, 1},
        {1, 0.5, 1, 1, 2, 1, 0.5, 0.5, 1, 0.5, 2, 1, 1, 0.5, 1, 2, 0.5, 0.5},
        {1, 2, 1, 1, 1, 2, 0.5, 1, 0.5, 2, 1, 2, 1, 1, 1, 1, 0.5, 1},
        {0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 2, 1, 1, 2, 1, 0.5, 1, 1},
        {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 2, 1, 0.5, 0},
        {1, 1, 1, 1, 1, 1, 0.5, 1, 1, 1, 2, 1, 1, 2, 1, 0.5, 1, 0.5},
        {1, 0.5, 0.5, 0.5, 1, 2, 1, 1, 1, 1, 1, 1, 2, 1, 1, 1, 0.5, 2},
        {1, 0.5, 1, 1, 1, 1, 2, 0.5, 1, 1, 1, 1, 1, 1, 2, 2, 0.5, 1}};

    for(int i = 0 ; i < 18 ; i++){
        for(int j = 0 ; j < 18 ; j++){
            this->multiplier[i][j]=chart[i][j];
        }
    }
}

float TypeChart :: getNetMultiplier(string attackType ,vector <string> pokemonType){
    //.at() throws on an unknown type, so a bad string fails loudly instead of
    //silently reading index 0. Add a .count()/graceful guard here once types
    //come from external API data.
    int attackIndex = typeToIndex.at(attackType);

    float x = 1.0 ;
    for(int i = 0 ; i < pokemonType.size() ; i++){
        x *= multiplier[attackIndex][typeToIndex.at(pokemonType[i])];
    }
    return x;
}