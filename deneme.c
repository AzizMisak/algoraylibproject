#include "raylib.h"
#include <stdbool.h>
#include <math.h>
#include <stdlib.h>

#define EKRAN_GENISLIK 1800
#define EKRAN_YUKSEKLIK 900

typedef struct {
    Vector2 dunyaKonumu; // Artık Rectangle değil Vector2 kullanıyoruz (daha rahat matematik için)
    float hiz;
    Color renk;
    float boyut;
} Oyuncu;

int main() {
    int duvarmesafesi = 270, duvarkalinlik = 20;
    InitWindow(EKRAN_GENISLIK, EKRAN_YUKSEKLIK, "Sonsuz Harita Ornegi");
    SetTargetFPS(60);

    // --- OYUNCU AYARLARI ---
    Oyuncu oyuncu;
    oyuncu.dunyaKonumu = (Vector2){ 0.0f, 0.0f }; // Dünyanın 0,0 noktasında başla
    oyuncu.hiz = 5.0f;
    oyuncu.renk = YELLOW;
    oyuncu.boyut = 40.0f;

    //Duvarlar
    bool wallactive = true;
    int healthofwalls = 100;
    Rectangle duvar1;
    duvar1.x = (duvarmesafesi + duvarkalinlik) * -1;
    duvar1.y = duvarmesafesi;
    duvar1.height = duvarkalinlik;
    duvar1.width = (duvarmesafesi * 2) + (duvarkalinlik * 2);
    
    Rectangle duvar2;
    duvar2.x = (duvarmesafesi + duvarkalinlik) * -1;
    duvar2.y = duvarmesafesi * -1;
    duvar2.height = (duvarmesafesi * 2);
    duvar2.width = duvarkalinlik;

    Rectangle duvar3;
    duvar3.x = (duvarmesafesi + duvarkalinlik) * -1;
    duvar3.y = (duvarmesafesi + duvarkalinlik) * -1;
    duvar3.height = duvarkalinlik;
    duvar3.width = (duvarmesafesi * 2) + (duvarkalinlik * 2);

    Rectangle duvar4;
    duvar4.x = duvarmesafesi;
    duvar4.y = duvarmesafesi * -1;
    duvar4.height = (duvarmesafesi * 2);
    duvar4.width = duvarkalinlik;

    // --- KAMERA AYARLARI ---
    Camera2D kamera = { 0 };
    kamera.zoom = 1.0f;
    
    // Kamera kimi takip edecek? (Başlangıçta 0,0)
    kamera.target = oyuncu.dunyaKonumu; 
    
    // Kameranın odak noktası ekranın neresi olsun? (TAM ORTASI)
    kamera.offset = (Vector2){ EKRAN_GENISLIK / 2.0f, EKRAN_YUKSEKLIK / 2.0f };
    kamera.rotation = 0.0f;

    Texture2D cimenler = LoadTexture("assets/grass.png");

    while (!WindowShouldClose()) {
        //Mouse ile yapılan açı
        Vector2 mouseWorld = GetScreenToWorld2D(GetMousePosition(), kamera);

        float dy = mouseWorld.y - oyuncu.dunyaKonumu.y; 
        float dx = mouseWorld.x - oyuncu.dunyaKonumu.x;
        float bakisacisi = atan2f(dy, dx) * RAD2DEG;

        // 1. HAREKET MANTIĞI
        if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D)) oyuncu.dunyaKonumu.x += oyuncu.hiz;
        if(oyuncu.dunyaKonumu.x > duvarmesafesi && wallactive){
            oyuncu.dunyaKonumu.x -= 5;
        }
        if (IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A))  oyuncu.dunyaKonumu.x -= oyuncu.hiz;
        if(oyuncu.dunyaKonumu.x < (duvarmesafesi - (oyuncu.boyut)) * -1 && wallactive){
            oyuncu.dunyaKonumu.x += 5;
        } 
        if (IsKeyDown(KEY_UP) || IsKeyDown(KEY_W))    oyuncu.dunyaKonumu.y -= oyuncu.hiz;
        if(oyuncu.dunyaKonumu.y < (duvarmesafesi -(oyuncu.boyut)) * -1 && wallactive){
            oyuncu.dunyaKonumu.y += 5;
        }
        if (IsKeyDown(KEY_DOWN) || IsKeyDown(KEY_S))  oyuncu.dunyaKonumu.y += oyuncu.hiz;
        if(oyuncu.dunyaKonumu.y > (duvarmesafesi ) && wallactive){
            oyuncu.dunyaKonumu.y -= 5;
        }
        
        // Zoom yapma özelliği (Mouse tekerleği ile)
        float tekerlek = GetMouseWheelMove();
        if (tekerlek != 0) {
            kamera.zoom += tekerlek * 0.1f;
            if (kamera.zoom < 0.1f) kamera.zoom = 0.1f; // Çok küçülmesin
        }
        
        //Ates
        if((IsMouseButtonDown(0))){
            healthofwalls -= 10;
        }
        if((IsMouseButtonDown(1))){
            healthofwalls += 10;
        }

        if(healthofwalls <= 0){
            healthofwalls = 0;
            wallactive = false;
        }
        if(healthofwalls > 0){
            wallactive = true;
        }


        // 2. KAMERAYI GÜNCELLE
        // Kameranın hedefi artık oyuncunun yeni pozisyonu
        kamera.target = oyuncu.dunyaKonumu;
        Color background;
        background.a = 255;
        background.r = 20;
        background.b = 48;
        background.g = 98;
        // --- ÇİZİM ---
        BeginDrawing();
            ClearBackground(background);

            // !!! BÜYÜ BURADA BAŞLIYOR !!!
            // Bu satırdan sonra çizilen her şey "Dünya Koordinatlarına" göre çizilir
            BeginMode2D(kamera);
                //Cimenler
                int w = cimenler.width;
                int h = cimenler.height;

                int ekrandaGorunenX = (EKRAN_GENISLIK / w) + 2; 
                int ekrandaGorunenY = (EKRAN_YUKSEKLIK/ h) + 2;

                int startCol = (int)(oyuncu.dunyaKonumu.x / w); 
                int startRow = (int)(oyuncu.dunyaKonumu.y / h);

                for (int i = -ekrandaGorunenX; i < ekrandaGorunenX; i++) 
                {
                    for (int j = -ekrandaGorunenY; j < ekrandaGorunenY; j++) 
                    {
                        // Çizilecek koordinatı hesapla:
                        // (Mevcut Kare + Döngü Kaydırması) * Resim Boyutu
                        int drawX = (startCol + i) * w;
                        int drawY = (startRow + j) * h;

                        DrawTexture(cimenler, drawX, drawY, WHITE);
                    }
                }

                // A) SONSUZ GRİD (IZGARA) ÇİZİMİ
                // Mantık: Oyuncunun olduğu yerin etrafına çizgiler çiziyoruz.
                // "rlgl" modülü kullanmadan basit matematik ile:
                int gridBoyutu = 100; // Karelerin büyüklüğü
                int cizimAlani = 1000; // Ekranda ne kadar ötesini çizelim?

                // Oyuncunun etrafındaki alanı hesapla
                int startX = (int)(oyuncu.dunyaKonumu.x - cizimAlani) / gridBoyutu * gridBoyutu;
                int endX = (int)(oyuncu.dunyaKonumu.x + cizimAlani);
                int startY = (int)(oyuncu.dunyaKonumu.y - cizimAlani) / gridBoyutu * gridBoyutu;
                int endY = (int)(oyuncu.dunyaKonumu.y + cizimAlani);

                // Dikey çizgiler
                for (int x = startX; x < endX; x += gridBoyutu) {
                    DrawLine(x, startY, x, endY, LIGHTGRAY);
                }
                // Yatay çizgiler
                for (int y = startY; y < endY; y += gridBoyutu) {
                    DrawLine(startX, y, endX, y, LIGHTGRAY);
                }

                // B) OYUNCUYU ÇİZ
                // Dikkat: Oyuncuyu çizmek için Rectangle oluşturuyoruz ama x,y değerleri dünya konumu
                Rectangle oyuncuRect = { 
                    oyuncu.dunyaKonumu.x - oyuncu.boyut/2, // Ortalamak için
                    oyuncu.dunyaKonumu.y - oyuncu.boyut/2, 
                    oyuncu.boyut, 
                    oyuncu.boyut 
                };
                Vector2 O = { oyuncu.boyut / 2.0f, oyuncu.boyut / 2.0f };
                DrawRectanglePro(oyuncuRect, O, bakisacisi + 5, RED);

                if(wallactive){
                    DrawRectangleRec(duvar1, DARKGRAY);
                    DrawRectangleRec(duvar2, DARKGRAY);
                    DrawRectangleRec(duvar3, DARKGRAY);
                    DrawRectangleRec(duvar4, DARKGRAY);
                }
                
                // Referans olsun diye (0,0) noktasına kırmızı bir daire koyalım
                DrawCircle(0, 0, 10, RED); 

            EndMode2D(); // !!! BÜYÜ BURADA BİTİYOR !!!
            
            // --- UI (ARAYÜZ) ÇİZİMİ ---
            // Burası kameradan etkilenmez, ekrana yapışık kalır (Can barı, skor vb.)
            DrawText("K*ll 'Em All", 10, 10, 20, WHITE);
            DrawText(TextFormat("Konum: %.0f, %.0f", oyuncu.dunyaKonumu.x, oyuncu.dunyaKonumu.y), 10, 40, 20, YELLOW);
            //Can barları
            DrawRectangle(EKRAN_GENISLIK - healthofwalls, 10,  healthofwalls - 10, 10, RED);

            //Yazılar
            if(!wallactive){
                DrawText("DUVAR YIKILDI...\n       KAÇ", (EKRAN_GENISLIK/2) - 300, 20, 80, RED);
            }
        EndDrawing();
    }

    CloseWindow();
    return 0;
}

//GRİD LER VE MODE2D Yİ GEMİNİ YARDIM ETTİ
//DUVAR SİSTEMİNİ BEN YAPTIM.

//Zoomu zamanla yavaşça artsın
//Dash ekle
//Buton menüsü ekled