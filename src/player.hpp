#pragma once
#include "raylib.h"
#include "types.hpp"


//Function to move a player with WASD keys
//deltaTime is fetched via get GetFrameTime() from raylib
//returns true if the player is moving (Pressing W,A,S or D)
bool movePlayer(Player& player,float deltaTime);
