#pragma once
#include <math.h>
#include <vector>
#include <iostream>
#include "types.hpp"
#include "raylib.h"
#include "raymath.h"

//spawns a projectile, we can use player position and target position 
// (where mouse is clicked) to get velocity and show the bullet traveling
void spawnProjectile(std::vector<Projectile>& projectiles, const Vector2& playerPos, const Vector2& targetPos);

//moves every bullet and counts down its lifetime
void updateProjectile(std::vector<Projectile>& projectiles, float deltaTime);

//draws the projectile to the screen
//void drawProjectile(const std::vector<Projectile>& projectiles);

//checks if a projectile hit a emeny
bool checkProjectileHit(std::vector<Projectile>& projectiles, Enemy& enemy);

//removes projectiles that have hit something or been in the air for too long
void removeDeadProjectiles(std::vector<Projectile>& projectiles);

//cooldown between shots
bool canShoot(float deltaTime, float shotTimer, float cooldown);

//draws the aimming line from player to the mouse
void drawAimLine(const Vector2& playerCenter, const Camera2D& camera);

