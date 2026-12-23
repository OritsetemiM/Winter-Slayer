#include "raylib.h"
#include <math.h>
#include "types.hpp"
#include "player.hpp"
#include <iostream>

int main() {
    const int screenWidth = 1280;
    const int screenHeight = 720;

    InitWindow(screenWidth, screenHeight, "Winter Slayer");

    float deltaTime = 0.0;
    Player player;
    // Store the position for the both of the squares
    Vector2 frameSquare = { (float)screenWidth/2, (float)screenHeight/2 };

    Vector2 radius = { 40.0f, 40.0f };

    Camera2D camera = { 0 };
    camera.target = {player.position.x + 40.0f, player.position.y + 40.0f};
    camera.zoom = 1.0f;
    camera.offset = {GetRenderWidth()/2.0f, GetRenderHeight()/2.0f};

    SetTargetFPS(60);

    while (!WindowShouldClose()) {

        deltaTime = GetFrameTime();

        movePlayer(player,deltaTime);
        if(movePlayer) std::cout<<"Moving"<<std::endl;
        camera.target = {player.position.x + 30.0f, player.position.y + 30.0f};


        camera.zoom = expf(logf(camera.zoom) + ((float)GetMouseWheelMove()*0.1f));

        if (camera.zoom > 3.0f) camera.zoom = 3.0f;
        else if (camera.zoom < 0.1f) camera.zoom = 0.1f;

        if(IsKeyDown(KEY_R))
        {
            camera.zoom = 1.0f;
        }

        BeginDrawing();

            ClearBackground(DARKGRAY);
            BeginMode2D(camera);

                DrawRectangleV(player.position,player.size, RED);
                DrawRectangleV(frameSquare,radius,BLUE);

            EndMode2D();
 
        EndDrawing();
    }

    CloseWindow(); 
}