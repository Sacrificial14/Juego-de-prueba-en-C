#include "raylib.h"
#include <stdio.h>

void Proyectil_X(bool colision,Vector2 List_Proyectil[100]){
    int velocidad = 1;
    if(!(colision)){
        for (int i = 0;i<100;i++){
            List_Proyectil[i].y += i;
            List_Proyectil[i].x += i;
            if (i%2 == 0){
                List_Proyectil[i].y += velocidad;
                List_Proyectil[i].x += velocidad;
            }
            else{
                List_Proyectil[i].y += velocidad;
                List_Proyectil[i].x -= velocidad;
            }
        }
    }
}

void Proyectil_Barra(bool colision,Vector2 List_Proyectil[100], bool una_vez){
    int velocidad = 7;
    if (una_vez){
        for(int i=0; i<50;i++){
            if (i%2==0) List_Proyectil[i].x -= i*5;
            else List_Proyectil[i].x += i*5;
        }
    }

    if(!(colision)){
        for (int i = 0;i<50;i++){
            List_Proyectil[i].y += velocidad;
            }
        }
    }

int main(void){
    // Configuracion de ventana
    const int win_x = 800;
    const int win_y = 600;
    InitWindow(win_x, win_y, "Teto");
    InitAudioDevice();
    SetTargetFPS(60);

    // Var
    int velocidad = 10.0;
    bool colision = false;
    bool una_vez = true;
    bool barra = false;
    bool Hitbox = true; // Debug

    //  Vectores de posiciont
    Vector2 pos_Player = {win_x/2,win_y - 50};
    Vector2 pos_Proyectil = {400,100};
    Vector2 List_Proyectil[100];
    for (int i = 0; i < 100; i++) List_Proyectil[i] = pos_Proyectil;
    Vector2 pos_teto = {400,100};


    // Texturas
    //  Asignacion
    Texture2D teto = LoadTexture("Texture/Teto.png");
    Texture2D teto_l = LoadTexture("Texture/Teto_L.png");
    Texture2D defoko = LoadTexture("Texture/Defoko.png");
    Texture2D akita = LoadTexture("Texture/Akita.png");
    Texture2D rei = LoadTexture("Texture/Rei.png");
    Texture2D miku = LoadTexture("Texture/Miku.png");
    Texture2D miku_void = LoadTexture("Texture/Miku_Void.png");

    // Audio
    Sound rei_au = LoadSound("Sound/Rei_au.wav");


    // Bucle del juego
    while(!WindowShouldClose()){
        Vector2 mouse = GetMousePosition();

        // Movimiento
        if (!(colision)){
            if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D))    pos_Player.x += velocidad;
            if (IsKeyDown(KEY_LEFT)  || IsKeyDown(KEY_A))    pos_Player.x -= velocidad;
            if (IsKeyDown(KEY_DOWN)  || IsKeyDown(KEY_S))    pos_Player.y += velocidad;
            if (IsKeyDown(KEY_UP)    || IsKeyDown(KEY_W))    pos_Player.y -= velocidad;
        }

        // Paredes
        if (pos_Player.x > win_x) pos_Player.x = win_x;
        if (pos_Player.y > win_y) pos_Player.y = win_y;
        if (pos_Player.x < 0)     pos_Player.x = 0;
        if (pos_Player.y < 0)     pos_Player.y = 0;

        // Movimiento Proyectil
        if (IsKeyPressed(KEY_ONE)) barra = true;
        if(barra) {
            Proyectil_Barra(colision, List_Proyectil, una_vez);
            una_vez = false;
        }

        // Hitbox
        if (IsKeyPressed(KEY_H)) Hitbox = true;

        for (int i=0; i<100; i++){
            if(CheckCollisionCircles(pos_Player, 14, List_Proyectil[i], 7)){
                for (int i=0; i<100; i++) List_Proyectil[i] = pos_teto;
                colision = true;
                PlaySound(rei_au); // au;
            }
        }

        if (CheckCollisionCircles(pos_Player, 14, pos_teto, 49)){
            for (int i=0; i<100; i++) List_Proyectil[i] = pos_teto;
            colision = true;
            PlaySound(rei_au); // au;
        }

        // Dibujado
        BeginDrawing();
            ClearBackground(BLACK);

            //  Creacion
            float escala = 0.0925f;
            Rectangle origen_rei  = {0, 0, rei.width, rei.height};
            Rectangle destino_rei = {pos_Player.x, pos_Player.y, rei.width*escala, rei.height*escala};
            Vector2 centro_rei = {rei.width*escala / 2.0f, rei.height*escala / 2.0f};

            Rectangle origen_teto  = {0, 0, teto.width, teto.height};
            Rectangle destino_teto = {400, 100, teto.width*0.5, teto.height*0.5};
            Vector2 centro_teto = {teto.width*0.5 / 2.0f, teto.height*0.5 / 2.0f};

            // Colision
            if (!(colision)){
                // Texturas
                DrawTexturePro(rei,origen_rei,destino_rei,centro_rei,0.0f, WHITE); // Jugador
                if (barra) for (int i=0; i<50; i++) DrawCircleV(List_Proyectil[i],7,RED);
                else for (int i=0; i<100; i++) DrawCircleV(List_Proyectil[i],7,RED);
                DrawTexturePro(teto,origen_teto,destino_teto,centro_teto,0.0f, WHITE); // La gorda conchuda
                if (List_Proyectil[1].y > win_y){
                    for (int i=0; i<50; i++) List_Proyectil[i] = pos_teto; 
                    barra = false;
                    una_vez = true;
                }
            }

            else{
                // Muerte
                pos_Player.x = 400;
                pos_Player.y = 550;

                // Texto
                Vector2 Text_pos = {win_x/2,win_y/2};
                Vector2 Text_size = MeasureTextEx(GetFontDefault(),"BOLUDO",49,2);
                Vector2 Text_centro = {Text_size.x / 2, Text_size.y /2};
                DrawTextPro(GetFontDefault(),"BOLUDO",Text_pos,Text_centro,0,49,2,WHITE);

                // Boton
                mouse = GetMousePosition();
                Rectangle boton1 = {330,335,142,40};
                if (CheckCollisionPointRec(mouse,boton1) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
                    for (int i = 0; i < 100; i++) List_Proyectil[i] = pos_Proyectil;
                    colision = false;
                    una_vez = true;
                    barra = false;
                }
                Vector2 Text_pos2 = {401,355};
                Vector2 Text_size2 = MeasureTextEx(GetFontDefault(),"wachin",35,2);
                Vector2 Text_centro2 = {Text_size2.x / 2, Text_size2.y /2};
                
                DrawRectangleRec(boton1,WHITE);
                DrawRectangleLinesEx(boton1,7,LIGHTGRAY);
                DrawTextPro(GetFontDefault(),"wachin",Text_pos2,Text_centro2,0,35,2,BLACK);
            }
            
            if (Hitbox){         // Hitbox
                DrawCircleLinesV(pos_Player,14, GREEN);
                DrawCircleLinesV(pos_teto, 63, GREEN);
            }

            
        EndDrawing();
    }

    // Unload Texture
    UnloadTexture(teto);
    UnloadTexture(teto_l);
    UnloadTexture(defoko);
    UnloadTexture(akita);
    UnloadTexture(miku);
    UnloadTexture(miku_void);

    // Unload Sound
    UnloadSound(rei_au);

    CloseWindow();
}