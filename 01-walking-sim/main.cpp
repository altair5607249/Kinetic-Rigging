#include "raylib.h" //library's header file
#include "raylib-tmx.h" //for the tilemap stuff

int main() {
    InitWindow(400, 400, "Veryn's Headspace: Sector Naught");
    SetAudioStreamBufferSizeDefault(8192); //prevents the music from buzzing
    InitAudioDevice();
    SetTargetFPS(60); //higher fps helps prevent the music from buzzing since the audio backend works at a high frequency

    Vector2 verynPos = {200.00f, 200.00f};
    Camera2D cam = {0};
            cam.target = verynPos; //keeps Veryn at the center of the screen
            cam.offset = {200.00f, 200.00f};
            cam.rotation = 0.0f;
            cam.zoom = 1.00f;

    Texture2D tree = LoadTexture(ASSETS_PATH "tree.png");
    Rectangle treeBase = {
        440.0f + (tree.width / 2.0f) - 8.0f,
        300.0f + tree.height - 24.0f,
        16.0f,
        16.0f
    }; //just a note for me to remember: x, y, width, height
    tmx_map* water = LoadTMX(ASSETS_PATH "map-bg.tmx");

    //music!! thank goodness raylib has a bunch of examples in its documentation (T^T)
    Music waves = LoadMusicStream(ASSETS_PATH "Waves.wav");
    PlayMusicStream(waves);
    float timePlayed = 0.0f;
    float volume = 0.8f;
    SetMusicVolume(waves, volume);

    while (!WindowShouldClose()) { //main game loop :D WSC is a really useful bool wow
        Vector2 prevPos = verynPos; //stores Veryn's previous position
        UpdateMusicStream(waves);

        //basic character movement + collisions! had to take a gander at the website for the correct syntax 
        //horizontal
        if (IsKeyDown(KEY_A)) verynPos.x -= 1.5f; //left
        if (IsKeyDown(KEY_D)) verynPos.x += 1.5f; //right
        if (CheckCollisionCircleRec(verynPos, 8.0f, treeBase)) verynPos.x = prevPos.x;
        //vertical
        if (IsKeyDown(KEY_W)) verynPos.y -= 1.5f; //up
        if (IsKeyDown(KEY_S)) verynPos.y += 1.5f; //down
        if (CheckCollisionCircleRec(verynPos, 8.0f, treeBase)) verynPos.y = prevPos.y;

        cam.target = verynPos; //keeps Veryn at the center of the camera

        timePlayed = GetMusicTimePlayed(waves)/GetMusicTimeLength(waves);
        if (timePlayed > 1.0f) timePlayed = 0.0f; //clean loop

        BeginDrawing();
            ClearBackground(BLACK);
            BeginMode2D(cam);
                DrawTMX(water, 0, 0, WHITE, 1.0f);
                DrawCircleV(verynPos, 8.0f, WHITE); //keeps the drawing dynamic with Veryn's current position
                DrawTexture(tree, 440, 300, WHITE); //reference object
            EndMode2D();
        EndDrawing();
    }
    
    UnloadMusicStream(waves);
    UnloadTMX(water);
    UnloadTexture(tree);

    CloseAudioDevice();
    CloseWindow();
    return 0;
}
