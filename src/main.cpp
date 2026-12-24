#include "raylib.h"
#include <math.h>
#include "types.hpp"
#include "player.hpp"
#include "enemy.hpp"
#include <iostream>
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
    //player and enemy
    Player player;
    Enemy enemy;
    Enemy enemy2;
    enemy.position.x += 500;
    enemy.position.y += 500;

    enemy2.position.x = 1000;
    enemy2.position.y += 1000;
    // Store the position for the both of the squares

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

        movePlayer(player,deltaTime);
        followPlayer(enemy,player.position,deltaTime);
        followPlayer(enemy2,player.position,deltaTime);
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
        if(IsKeyPressed(KEY_X))
        {
            randomPos = randomCoordGen(player.position);
            enemy2.position.x = randomPos.x;
            enemy2.position.y = randomPos.y;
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
                DrawRectangleV(enemy.position,enemy.size,BLUE);
                DrawRectangleV(enemy2.position,enemy.size,WHITE);
                DrawText(TextFormat("%lf, %lf", randomPos.x,randomPos.y),10,10,50,WHITE);


                    EndMode2D();
                }break;
            }
 
        EndDrawing();
    }

    CloseWindow(); 
}