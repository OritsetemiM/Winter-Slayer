#include "projectile.hpp"
void spawnProjectile(std::vector<Projectile>& projectiles, const Vector2& playerPos, const Vector2& targetPos)
{
    Projectile newProjectile;
    newProjectile.projectilePosition = playerPos;

    //direction gives the line from player to mouse (where you want to shoot)
    //Vector2Normalize gets the direction (vector math)
    Vector2 direction = Vector2Normalize(Vector2Subtract(targetPos, playerPos));
    newProjectile.velocity = Vector2Scale(direction, 800);
    projectiles.push_back(newProjectile);
}

void updateProjectile(std::vector<Projectile>& projectiles, float deltaTime)
{
    for(Projectile& p : projectiles)
    {
        p.lifetime -= deltaTime;
        p.projectilePosition.x += p.velocity.x * deltaTime;
        p.projectilePosition.y += p.velocity.y * deltaTime;
    }
}

bool checkProjectileHit(std::vector<Projectile>& projectiles, Enemy& enemy)
{
    for(Projectile& projectile : projectiles)
    {
        if(projectile.active && CheckCollisionCircleRec(projectile.projectilePosition, 10, 
            {enemy.position.x, enemy.position.y, enemy.size.x, enemy.size.y}))
        {
            projectile.active = false;
            return true;
        }
    }
    return false;
}