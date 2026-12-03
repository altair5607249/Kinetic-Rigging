#include "raylib.h" //library's header file
#include "raylib-tmx.h" //for the tilemap stuff

int main() {
    InitWindow(400, 400, "Veryn's Headspace: Sector Naught");
    SetAudioStreamBufferSizeDefault(8192); //prevents the music from buzzing
    InitAudioDevice();
    SetTargetFPS(60); //higher fps helps prevent the music from buzzing since the audio backend works at a high frequency

    Texture2D veryn = LoadTexture(ASSETS_PATH "veryn-spirit-v2.png");
    Vector2 verynPos = {200.00f, 200.00f};
    Rectangle frameRec = {0.0f, 0.0f, (float)veryn.width/8, (float)veryn.height}; //eight frames
    int currentFrame = 0;
    int framesCounter = 0;
    int framesSpeed = 4;

    Camera2D cam = {0};
            cam.target = verynPos; //keeps Veryn at the center of the screen
            cam.offset = {200.00f, 200.00f};
            cam.rotation = 0.0f;
            cam.zoom = 1.00f;

    Texture2D tree = LoadTexture(ASSETS_PATH "tree.png");
    Rectangle treeBase = {
        440.0f + (tree.width / 2.0f) - 8.0f,
        300.0f + tree.height - 22.0f,
        16.0f,
        24.0f
    }; //just a note for me to remember: x, y, width, height
    tmx_map* water = LoadTMX(ASSETS_PATH "map-bg.tmx");

    //music!! thank goodness raylib has a bunch of examples in its documentation (T^T)
    Music waves = LoadMusicStream(ASSETS_PATH "Waves.wav");
    PlayMusicStream(waves);
    float timePlayed = 0.0f;
    float volume = 0.8f;
    SetMusicVolume(waves, volume);

    Vector2 legs = {0.0f, 0.0f}; //as in right triangle legs

    while (!WindowShouldClose()) { //main game loop :D WSC is a really useful bool wow
        Vector2 prevPos = verynPos; //stores Veryn's previous position
        UpdateMusicStream(waves);

        framesCounter++;
        if (framesCounter >= (GetFPS()/framesSpeed)) {
            framesCounter = 0;
            currentFrame++;

            if (currentFrame > 7) currentFrame = 0; //cycles back to frame 0 of Veryn's animation

            frameRec.x = (float)currentFrame*(float)veryn.width/8;
        }

        //basic character movement + collisions! had to take a gander at the website for the correct syntax 
        //horizontal movement
        if (IsKeyDown(KEY_A)) { 
            legs.x -= 1.5f; //left
        }
        if (IsKeyDown(KEY_D)) {
            legs.x += 1.5f; //right
        }
        //vertical
        if (IsKeyDown(KEY_W)) {
            legs.y -= 1.5f; //up
        }
        if (IsKeyDown(KEY_S)) {
            legs.y += 1.5f; //down
        }
        //diagonal movement
        if (abs(legs.x) > 0.0f) {
            verynPos.x += 2.5*(legs.x / abs(legs.x)) / hypot(legs.x, legs.y); //general-purpose equation
        }
        if (CheckCollisionCircleRec(verynPos, 8.0f, treeBase)) verynPos.x = prevPos.x;
        if (abs(legs.y) > 0.0f) {
            verynPos.y += 2.5*(legs.y / abs(legs.y)) / hypot(legs.x, legs.y); //general-purpose equation
        }
        if (CheckCollisionCircleRec(verynPos, 8.0f, treeBase)) verynPos.y = prevPos.y;

        legs = {0.0f, 0.0f}; //resets the legs for the next frame of calculations

        cam.target = verynPos; //keeps Veryn at the center of the camera

        timePlayed = GetMusicTimePlayed(waves)/GetMusicTimeLength(waves);
        if (timePlayed > 1.0f) timePlayed = 0.0f; //clean loop

        BeginDrawing();
            ClearBackground(BLACK);
            BeginMode2D(cam);
                DrawTMX(water, 0, 0, WHITE, 1.0f);
                Vector2 drawPos = {
                    verynPos.x - (frameRec.width/2.0f), 
                    verynPos.y - (frameRec.height/2.0f)
                };
                DrawTextureRec(veryn, frameRec, drawPos, WHITE); //keeps the drawing dynamic with Veryn's position
                DrawTexture(tree, 440, 300, WHITE); //reference object
            EndMode2D();
        EndDrawing();
    }
    
    UnloadMusicStream(waves);
    UnloadTMX(water);
    UnloadTexture(veryn);
    UnloadTexture(tree);

    CloseAudioDevice();
    CloseWindow();
    return 0;
}
