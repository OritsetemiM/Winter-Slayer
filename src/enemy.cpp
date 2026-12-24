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

Vector2 randomCoordGen(const Vector2 &playerPos)
{

    // 1. Define the inclusive range [min, max]
    float min = 0.0;
    float max = 360.0;
    std::uniform_real_distribution<> distr(min, max);

    // 2. Generate the random number in radians
    const float spawnDistance = 500;

    float randomAngle = distr(getRandomGenerator()) * DEG2RAD;

    float xCoord = cosf(randomAngle) * spawnDistance;
    float yCoord = sinf(randomAngle) * spawnDistance;

   
    Vector2 randomPosition = {playerPos.x + xCoord,playerPos.y + yCoord};
    

    return randomPosition;

}

void spawnEnemy(std::vector<Enemy> &enemies, const Vector2 &playerPos)
{
    Enemy newEnemy;
    newEnemy.position = randomCoordGen(playerPos);
    enemies.push_back(newEnemy);
}
