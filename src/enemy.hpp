#pragma once
#include "raylib.h"
#include "types.hpp"
#include <random>
#include <math.h>
#include <vector>
#include "random.hpp"


//pathfinding function for enemies to move directly toward the player.
bool followPlayer(Enemy& enemy, const Vector2& playerPos, float deltaTime);

//Generates a random coordinate a in a radius around the player at a set distance
Vector2 randomCoordGen(const Vector2& playerPos);

//creates and enemy, calls randomCoordGen to pick its position, and pushes it into a vector of enemies.
void spawnEnemy(std::vector<Enemy>& enemies, const Vector2& playerPos);

