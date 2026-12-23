#include "enemy.hpp"

bool followPlayer(Enemy& enemy, const Vector2& playerPos, float deltaTime)
{
    //determine which direction to move in
    Vector2 direction = {0,0};
    direction.x = playerPos.x - enemy.position.x;
    direction.y = playerPos.y - enemy.position.y;

    //normalize direction vector.
    float length = sqrtf(direction.x * direction.x + direction.y * direction.y);

    if(length < 30) return false;

    if(direction.x == 0 && direction.y == 0) return false;
    else
    {
        direction = {direction.x/length, direction.y/length};
    }

    enemy.position.x += direction.x * enemy.speed * deltaTime;
    enemy.position.y += direction.y * enemy.speed * deltaTime;

    return true;
}