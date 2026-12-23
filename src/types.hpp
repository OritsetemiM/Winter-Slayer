#pragma once
#include "raylib.h"
#include <math.h>
struct Player
{
    Vector2 position = {0,0};
    Vector2 size = {40.0,40.0};
    float speed = 120.0f;

};

struct Enemy
{
    Vector2 position = {0,0};
    Vector2 size = {30,30};
    float speed = 100.0f;
};
