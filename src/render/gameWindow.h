#pragma once

#include "../trainer/trainer.h"

//Opens the SDL2 battle window for the two trainers' active Pokemon
//and runs the render loop until the user closes it.
void runGameWindow(Trainer& player, Trainer& opponent);
