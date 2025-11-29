#include <math.h>
#include <stdbool.h>

#include "../include/raylib.h"
#include "../include/raymath.h"
#include "dcell_defs.h"
#include "dcell_utils.h"
#include "dcell_graphics.h"

int main(void) {

    const int screen_width = 800;
    const int screen_height = 450;
    double radius = 150;
    double circle_radius = 50;

    const int texture_circle_width = screen_width * 2;
    const int texture_circle_height = screen_height * 2;

    const int max_k = 2;
    const int n = 2;
    struct DCellRegistry registry;

    dcell_init(&registry, n, max_k);

    SetConfigFlags(FLAG_MSAA_4X_HINT);
    InitWindow(screen_width, screen_height, "raylib[core] - build test");

    Vector2 center = {texture_circle_width / 2.0f, texture_circle_height / 2.0f};

    Camera2D camera = {0};
    camera.zoom = 1.0f;
    camera.offset = (Vector2){-screen_width / 2.0f, - screen_height / 2.0f};


    // Setup textures
    // Circle texture
    RenderTexture2D texture_circle = LoadRenderTexture(texture_circle_width, texture_circle_height);

    // Write circles
    BeginTextureMode(texture_circle);
        ClearBackground(BLACK);
        dcellg_build(&registry, center, radius, circle_radius);
    EndTextureMode();


    SetTargetFPS(30);
    // Main loop
    while (!WindowShouldClose()) {
        // Update (also update textures)

        if (IsMouseButtonDown(MOUSE_LEFT_BUTTON)) {
            Vector2 delta = GetMouseDelta();
            delta = Vector2Scale(delta, -1.0f/camera.zoom);
            delta = Vector2Add(camera.target, delta);
            camera.target = delta;
        }

        float wheel = GetMouseWheelMove();
        if (wheel != 0) {
            Vector2 mousePosition = GetMousePosition();
            Vector2 mouseWorldPos = GetScreenToWorld2D(mousePosition, camera);
            camera.offset = mousePosition;
            camera.target = mouseWorldPos;
            float scale = 0.2f * wheel;
            camera.zoom = Clamp(expf(logf(camera.zoom) + scale), 0.125f, 64.0f);
        }

        // Draw
        BeginDrawing();
            ClearBackground(BLACK);

            BeginMode2D(camera);
                DrawTextureRec(texture_circle.texture, (Rectangle){0, 0, texture_circle_width, -texture_circle_height}, (Vector2){0, 0}, WHITE); // In GPU, height is inverted
            EndMode2D();


            // Draw interaction box
            //DrawRectangleRec((Rectangle){10, 10, screen_width / 4.0f, screen_height / 3.0f}, Fade((Color){ 180, 247, 155, 255 }, 0.5f));
            //DrawRectangleLines(10, 10, screen_width / 4.0f, screen_height / 3.0f, GREEN);
            //DrawRectangleLines(screen_width + 10, -(screen_height + 10), screen_width / 5.0f, -(screen_height / 3.0f), BLUE);

            Vector2 mouse_position = GetMousePosition();
            DrawCircleV(mouse_position, 4, RAYWHITE);

        EndDrawing();
    }

    UnloadRenderTexture(texture_circle);

    CloseWindow();

    dcell_free(&registry);

    return 0;
}
