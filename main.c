#include "raylib.h"
#include <stdio.h>

int main(void){
    // Ventana
    const int win_x = 1000;
    const int win_y = 1000;
    InitWindow(win_x, win_y, "Teto?");
    InitAudioDevice();
    SetTargetFPS(30);

    // Variables clave
    float velocidad = 500.0;
    int cantidad_proyectil = 25;
    bool Hitbox_active = false;

    // Texturas
    Texture2D teto = LoadTexture("teto.png");
    Texture2D rei = LoadTexture("rei.png");

    // Audio
    Music Musica = LoadMusicStream("Music_teto.wav");
    SetMusicVolume(Musica,0.3f);
    PlayMusicStream(Musica);

    Sound rei_au = LoadSound("Rei_au.wav");

    // Vectores
    Vector2 posP = {win_x/2.0f,win_y-50.0f};
    Vector2 posE = {0,win_y};
    Vector2 proyectiles[cantidad_proyectil];

    // Posicion x y creacion de proyectil
    for (int i = 0; i < cantidad_proyectil; i++){
        proyectiles[i] = posE;
        int spawn_r = GetRandomValue(0,win_x);
        proyectiles[i].x = spawn_r;
    }
    

    // Bucle
    while(!WindowShouldClose()){
        float dt = GetFrameTime();
        UpdateMusicStream(Musica);

        // Movimiento
        if (IsKeyDown(KEY_RIGHT)) posP.x += velocidad * dt;
        if (IsKeyDown(KEY_LEFT))  posP.x -= velocidad * dt;
        if (IsKeyDown(KEY_DOWN))  posP.y += velocidad * dt;
        if (IsKeyDown(KEY_UP))    posP.y -= velocidad * dt;
        
        // Paredes
        if (posP.x > win_x) posP.x = win_x;
        if (posP.x < 0) posP.x = 0;
        if (posP.y > win_y ) posP.y = win_y;
        if (posP.y < 50) posP.y = 50;

        // Textura rei
        float escala = 0.0925f;
        Rectangle origen_rei  = { 0, 0, rei.width, rei.height };
        Rectangle destino_rei = { posP.x, posP.y, rei.width*escala, rei.height*escala };
        Vector2 centro_rei = { rei.width*escala / 2.0f, rei.height*escala / 2.0f };

        // Proyectil
        for (int i = 0; i < cantidad_proyectil; i++){
            // Movimiento
            proyectiles[i].y += velocidad * 0.035;
            if (i%2 == 0){
                proyectiles[i].x += velocidad * 0.0035;
            }
            else{
                proyectiles[i].x -= velocidad * 0.0035;
            }

            // Generacion de proyectiles
            if (proyectiles[i].y > win_y+100 || proyectiles[i].y < 0){
                cantidad_proyectil = GetRandomValue(10,50);
                for (int i = 0; i < cantidad_proyectil; i++){
                    proyectiles[i] = posE;
                    int spawn_r = GetRandomValue(0,win_y);
                    proyectiles[i].x = spawn_r;
                    proyectiles[i].y = GetRandomValue(10,100);
                }
            }

            // Colision
            if (CheckCollisionCircles(posP, 14, proyectiles[i], 10)){
                PlaySound(rei_au);
                posP.y = win_y - 50;
                posP.x = win_x/2.0f;
            }
        }
        
        // Activacion de hitbox
        if (IsKeyPressed(KEY_H)) Hitbox_active = true;
        if (IsKeyPressed(KEY_J)) Hitbox_active = false;

        // Renderizado
        BeginDrawing();
            ClearBackground(BLACK);
            DrawText("-------------------------- Hola? --------------------------",0,5, 35, GRAY);

            // Textura jugador
            DrawTexturePro(rei,origen_rei,destino_rei,centro_rei,0.0f, WHITE);
            if (Hitbox_active) DrawCircleLinesV(posP,14, GREEN); // Hitbox

            // Textura Proyectil
            for (int i = 0; i < cantidad_proyectil; i++){
                Rectangle origen_teto  = { 0, 0, teto.width, teto.height };
                Rectangle destino_teto = {proyectiles[i].x, proyectiles[i].y, teto.width*escala*1.5, teto.height*escala*1.5};
                Vector2 centro_teto = { teto.width*escala*1.5 / 2.0f, teto.height*escala*1.5 / 2.0f };

                DrawTexturePro(teto,origen_teto,destino_teto,centro_teto,0.0f, WHITE);
                if (Hitbox_active) DrawCircleLinesV(proyectiles[i],10, GREEN); // Hitbox
            }
        EndDrawing();
    }

    // Descarga :)
    UnloadMusicStream(Musica);
    UnloadSound(rei_au);
    UnloadTexture(teto);
    UnloadTexture(rei);
    CloseWindow();
}