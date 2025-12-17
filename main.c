#include "raylib.h"
#include <stdio.h>
#include<stdbool.h>

#define GENISLIK 1280
#define YUKSEKLIK 720


typedef struct {
    Rectangle konum;
    Color renk;
    float hiz;
} Oyuncu;

typedef struct {
    bool game;
    Oyuncu karakter;
} Oyun;

void karakterCiz(Oyuncu *oyuncu){
    DrawRectangleRec(oyuncu->konum, oyuncu->renk);
}

void hareket(Oyuncu *oyuncu){
    if(IsKeyDown(KEY_LEFT) && oyuncu->konum.x > 0)
        oyuncu->konum.x -= oyuncu->hiz;
    if(IsKeyDown(KEY_RIGHT) && oyuncu->konum.x < GENISLIK - oyuncu->konum.width)
        oyuncu->konum.x += oyuncu->hiz;
    if(IsKeyDown(KEY_UP) && oyuncu->konum.y > 0)
        oyuncu->konum.y -= oyuncu->hiz;
    if(IsKeyDown(KEY_DOWN) && oyuncu->konum.y < YUKSEKLIK - oyuncu->konum.height)
        oyuncu->konum.y += oyuncu->hiz;
}
// Skor ekleyecem. Düşmanlar skor arttıracak. Skor, hız, hasar ve bina, bir
// .dat dosyasında tutulacak. sürekli yenilenecek.
//ekranda bir butona bastığında hız, bina ve hasar değerlerini
// görüp skor ile yükseltebileceğiz.
int main(){
    Oyun game;
    game.game = true;
    game.karakter.hiz = 5;
    game.karakter.renk = YELLOW;
    game.karakter.konum.x = 0;
    game.karakter.konum.y = 0;
    game.karakter.konum.height = 60;
    game.karakter.konum.width = 70;
    InitWindow(GENISLIK, YUKSEKLIK, "Aziz Misak Raylib Project");
    SetTargetFPS(60);
    while(!WindowShouldClose()){
        BeginDrawing();
        if(game.game){
            ClearBackground(GRAY);
            karakterCiz(&game.karakter);
            hareket(&game.karakter);
        }
        EndDrawing();
    }
    CloseWindow();
    return 0;
}