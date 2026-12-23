#include "raylib.h"
#include <math.h>

int main() {
    const int screenWidth = 1280;
    const int screenHeight = 720;

    InitWindow(screenWidth, screenHeight, "Winter Slayer");

    // Store the position for the both of the squares
    Vector2 deltaRectangle = { (float)screenWidth, (float)screenHeight/2 };
    Vector2 frameSquare = { (float)screenWidth/2, (float)screenHeight/2 };

    Vector2 radius = { 40.0f, 40.0f };
    const float speed = 30.0f;

    Camera2D camera = { 0 };
    camera.target = {deltaRectangle.x + 40.0f, deltaRectangle.y + 40.0f};
    camera.zoom = 1.0f;
    camera.offset = {GetRenderWidth()/2.0f, GetRenderHeight()/2.0f};

    SetTargetFPS(60);

    while (!WindowShouldClose()) {

        if (IsKeyDown(KEY_W))
        {
            deltaRectangle.y -= GetFrameTime()*6.0f*speed; //go up
        }
        if (IsKeyDown(KEY_S))
        {
            deltaRectangle.y += GetFrameTime()*6.0f*speed; //go up
        }
        if (IsKeyDown(KEY_A))
        {
            deltaRectangle.x -= GetFrameTime()*6.0f*speed; //go up
        }
         if (IsKeyDown(KEY_D))
        {
            deltaRectangle.x += GetFrameTime()*6.0f*speed; //go up
        }

        camera.target = {deltaRectangle.x + 30.0f, deltaRectangle.y + 30.0f};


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

                DrawRectangleV(deltaRectangle,radius, RED);
                DrawRectangleV(frameSquare,radius,BLUE);

            EndMode2D();
 
        EndDrawing();
    }

    CloseWindow(); 
}