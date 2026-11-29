#include "raylib.h" //library's header file
#include "raylib-tmx.h"

int main() {
    InitWindow(400, 400, "Veryn's Headspace: Sector Naught");
    SetTargetFPS(30);

    Vector2 verynPos = {200.00f, 200.00f};

    Camera2D cam = {0};
            cam.target = verynPos; //keeps Veryn at the center of the screen
            cam.offset = {200.00f, 200.00f};
            cam.rotation = 0.0f;
            cam.zoom = 1.00f;

    Texture2D tree = LoadTexture(ASSETS_PATH "tree.png");
    // Places a 16x16 box centered horizontally at the bottom of the tree sprite
    Rectangle treeBase = {
        440.0f + (tree.width / 2.0f) - 8.0f,
        300.0f + tree.height - 8.0f,
        16.0f,
        16.0f
    }; //just a note for me to remember: x, y, width, height

    tmx_map* water = LoadTMX(ASSETS_PATH "map-bg.tmx");

    while (!WindowShouldClose()) { //main game loop :D WSC is a really useful bool wow
        Vector2 prevPos = verynPos; //stores Veryn's previous position

        //basic character movement + collisions! had to take a gander at the website for the correct syntax 
        //horizontal
        if (IsKeyDown(KEY_A)) verynPos.x -= 2.5f; //left
        if (IsKeyDown(KEY_D)) verynPos.x += 2.5f; //right
        if (CheckCollisionCircleRec(verynPos, 8, treeBase)) {
            verynPos.x = prevPos.x;
        }
        //vertical
        if (IsKeyDown(KEY_W)) verynPos.y -= 2.5f; //up
        if (IsKeyDown(KEY_S)) verynPos.y += 2.5f; //down
        if (CheckCollisionCircleRec(verynPos, 8, treeBase)) {
            verynPos.y = prevPos.y;
        }

        cam.target = verynPos; //keeps Veryn at the center of the camera

        BeginDrawing();
            ClearBackground(BLACK);
            BeginMode2D(cam);
                DrawTMX(water, 0, 0, WHITE, 1.0f);
                DrawCircleV(verynPos, 8, WHITE); //keeps the drawing dynamic with Veryn's current position
                DrawTexture(tree, 440, 300, WHITE); //reference object
            EndMode2D();
        EndDrawing();
    }

    UnloadTMX(water);
    UnloadTexture(tree);

    CloseWindow();
    return 0;
}
