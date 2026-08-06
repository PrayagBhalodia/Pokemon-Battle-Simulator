cmake_minimum_required(VERSION 3.16)

project(PokemonBattleSimulator LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

#Locate the installed SDL2 and its add-ons. REQUIRED = fail configure if missing.
find_package(SDL2 REQUIRED)
find_package(SDL2_ttf REQUIRED)
find_package(SDL2_image REQUIRED)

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
    src/render/gameWindow.cpp
)

target_link_libraries(battle_sim PRIVATE SDL2::SDL2 SDL2_ttf::SDL2_ttf SDL2_image::SDL2_image)
