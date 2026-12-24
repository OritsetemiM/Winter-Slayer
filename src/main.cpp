#include "raylib.h"
#include <math.h>
#include "types.hpp"
#include "player.hpp"
#include "enemy.hpp"

int main() {
    const int screenWidth = 1280;
    const int screenHeight = 720;

    InitWindow(screenWidth, screenHeight, "Winter Slayer");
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

    while (!WindowShouldClose()) {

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
        if(IsKeyPressed(KEY_X))
        {
            randomPos = randomCoordGen(player.position);
            enemy2.position.x = randomPos.x;
            enemy2.position.y = randomPos.y;
        }

        BeginDrawing();

            ClearBackground(DARKGRAY);
            BeginMode2D(camera);

                DrawRectangleV(player.position,player.size, RED);
                DrawRectangleV(enemy.position,enemy.size,BLUE);
                DrawRectangleV(enemy2.position,enemy.size,WHITE);

                DrawText(TextFormat("%lf, %lf", randomPos.x,randomPos.y),10,10,50,WHITE);

            EndMode2D();
 
        EndDrawing();
    }

    CloseWindow(); 
}