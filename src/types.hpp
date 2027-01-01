#pragma once
#include "raylib.h"
#include <math.h>

struct HealthBar
{
    Vector2 position = {0,0};
    Vector2 size = {40,10};
};

struct Player
{
    Vector2 position = {0,0};
    Vector2 size = {40.0,40.0};
    float speed = 120.0f;

    HealthBar playerHB;
    float maxHealth = 100.0f;
    float health = 100.0f;
};

struct Enemy
{
    Vector2 position = {0,0};
    Vector2 size = {30,30};
    float speed = 80.0f;
};

struct Projectile
{
    Vector2 projectilePosition = {0,0};
    Vector2 velocity;
    Vector2 size = {10,10};
    float lifetime = 3.0f;
    bool active = true;
};
