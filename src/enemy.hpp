#pragma once
#include "raylib.h"
#include "types.hpp"

//pathfinding function for enemies to move directly toward the player.
bool followPlayer(Enemy& enemy, const Vector2& playerPos, float deltaTime);
