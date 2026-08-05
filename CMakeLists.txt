cmake_minimum_required(VERSION 3.16)

project(PokemonBattleSimulator LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(battle_sim
    src/main.cpp
    src/core/pokemon.cpp
    src/core/battleMove.cpp
    src/core/battlePokemon.cpp
    src/battle/battle.cpp
    src/core/typeChart.cpp
    src/trainer/trainer.cpp
    src/data/moveDex.cpp
    src/data/pokeDex.cpp
)
