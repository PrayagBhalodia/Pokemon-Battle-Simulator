#pragma once

#include <string>
#include <vector>
#include "../core/battlePokemon.h"

//Builds a fresh BattlePokemon by its lowercase name (e.g. "charizard").
//Stats are the level-100 "Max" values (31 IVs, 252 EVs, beneficial nature).
BattlePokemon getPokemon(const std::string& name);

//Returns the lowercase ids of all selectable Pokemon (roster order).
std::vector<std::string> getAllPokemonNames();
