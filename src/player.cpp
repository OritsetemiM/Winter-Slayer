#include "player.hpp"



bool movePlayer(Player& player, float deltaTime)
{
    Vector2 direction = {0,0};

    //determine direction
    if(IsKeyDown(KEY_W)) direction.y-=1;//up
    
    if(IsKeyDown(KEY_S)) direction.y+=1;//down

    
    if(IsKeyDown(KEY_A)) direction.x-=1;//left

    
    if(IsKeyDown(KEY_D)) direction.x+=1;//right
 
    //divide by 0 check
    if(direction.x == 0 && direction.y == 0)
    {
        return false;
    }

    //normalize
    float length = sqrtf(direction.x * direction.x + direction.y * direction.y);
    direction = {direction.x/length, direction.y/length};
    //moveplayer
    player.position.x += direction.x * player.speed * deltaTime;
    player.position.y += direction.y * player.speed * deltaTime;

    return true;

}
