#include "raylib.h"
#include <math.h>
#include "types.hpp"
#include "player.hpp"
#include "enemy.hpp"
#include <iostream>
#include "projectile.hpp"
typedef enum Gamescreen {LOGO = 0, MENU, GAMEPLAY} Gamescreen;

int main() {
    const int screenWidth = 1280;
    const int screenHeight = 720;

    const char* title = "WINTER SLAYER";
    const char* subtext = "Press SPACE or Redirected in 10 Seconds";
    const char* menu = "MENU: PRESS SPACE TO START THE GAME";

    InitWindow(screenWidth, screenHeight, "Winter Slayer");

    Gamescreen currentScreen = LOGO;

    float deltaTime = 0.0;
    //player 
    Player player;

    //Enemies and Spawns****************************************
    std::vector<Enemy> enemies;
    float minSpawnTime = 0.0f;
    float maxSpawnTime = 0.01f;
    float spawnTimer = 0.1f;
    int maxEnemies = 20000;
    //Enemies and Spawns****************************************

    //projectiles
    std::vector<Projectile> projectiles;
    Vector2 playerCenter = {0};
    //projectiles


    Vector2 randomPos = {0,0};

    Camera2D camera = { 0 };
    camera.target = {player.position.x + player.size.x/2, player.position.y + player.size.x/2};
    camera.zoom = 1.0f;
    camera.offset = {GetRenderWidth()/2.0f, GetRenderHeight()/2.0f};

    SetTargetFPS(60);
    int framesCounter = 0;

    while (!WindowShouldClose()) {
        switch(currentScreen)
        {
            case LOGO:
            {
                framesCounter++;
                if(framesCounter > 600 || IsKeyPressed(KEY_SPACE))
                {
                    currentScreen = MENU;
                }
            }break;

            case MENU:
            {
                if(IsKeyPressed(KEY_SPACE))
                {
                    currentScreen = GAMEPLAY;
                }
            }break;

            case GAMEPLAY:
            {

                
                deltaTime = GetFrameTime();
                //spawning
                spawnTimer -= deltaTime;//subtract in seconds

                if(spawnTimer <= 0.0f)
                {
                    if(enemies.size()<maxEnemies)
                    {
                        spawnEnemy(enemies,player.position);
                        spawnTimer = randomTime(minSpawnTime,maxSpawnTime);
                        player.playerHB.size.x -= 1;
                    }

                }
                //spawning

                //enemies
                for (Enemy& enemy : enemies)
                {
                    followPlayer(enemy, player.position, GetFrameTime());
                    checkProjectileHit(projectiles, enemy);
                }
                //enemies


                //projectiles
                if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
                {
                    playerCenter = {player.position.x + player.size.x/2, player.position.y + player.size.y/2};
                    spawnProjectile(projectiles,playerCenter,GetScreenToWorld2D(GetMousePosition(), camera));
                }
                updateProjectile(projectiles, deltaTime);
               
                std::erase_if(enemies, [&](Enemy& enemy) {
                    return checkProjectileHit(projectiles, enemy);
                });

                std::erase_if(projectiles, [](const Projectile& p) {
                    return !p.active || p.lifetime <= 0;
                });
                //projectiles

                //player****
                movePlayer(player,deltaTime);
                healthBar(player.position, player.playerHB, player.health, player.maxHealth);
                //player**
                camera.target = {player.position.x + 30.0f, player.position.y + 30.0f};
                camera.zoom = expf(logf(camera.zoom) + ((float)GetMouseWheelMove()*0.1f));

                if (camera.zoom > 3.0f) camera.zoom = 3.0f;
                else if (camera.zoom < 0.1f) camera.zoom = 0.1f;

                if(IsKeyDown(KEY_R))
                {
                    camera.zoom = 1.0f;
                }

                if(IsKeyDown(KEY_ENTER))
                {
                    framesCounter = 0;
                    currentScreen = LOGO;
                }
            }
        }

        BeginDrawing();

            ClearBackground(DARKGRAY);
            switch(currentScreen)
            {
                case LOGO:
                {
                    DrawText(title, (screenWidth - MeasureText(title, 60))/2, screenHeight/2 - 60, 60, RED);
                    DrawText(subtext, (screenWidth - MeasureText(subtext, 30))/2, screenHeight/2 + 20, 30, WHITE);
                }break;

                case MENU:
                {
                    DrawRectangle(0,0,screenWidth, screenHeight, DARKGRAY);
                    DrawText(menu, (screenWidth - MeasureText(menu, 40))/2, 10, 40, RED);
                }break;

                case GAMEPLAY:
                {
                    BeginMode2D(camera);

                    DrawRectangleV(player.position,player.size, RED);
                    DrawRectangleV(player.playerHB.position,player.playerHB.size, BLUE);
                    for (const Enemy& enemy : enemies)
                    {
                        DrawRectangleV(enemy.position, enemy.size, GREEN);
                    }

                    for(const Projectile& projectile : projectiles)
                    {
                        DrawCircleV(projectile.projectilePosition, 10, YELLOW);
                    }

                    EndMode2D();
                }break;
            }
 
        EndDrawing();
    }

    CloseWindow(); 
}