#include "raylib.h"
#include <stdbool.h>
#include <math.h>
#include <stdlib.h>
#include <stdio.h>
#include "raymath.h"

#define EKRAN_GENISLIK 1800
#define EKRAN_YUKSEKLIK 900
#define MAX_BULLETS 50
#define MAX_DUSMAN 200

typedef struct {
    Vector2 dunyaKonumu; // Artık Rectangle değil Vector2 kullanıyoruz (daha rahat matematik için)
    float hiz;
    Color renk;
    float boyut;
    int can, maxcan;
    int ganimet, skor, enyuksekskor;
} Oyuncu;

                                        typedef struct Bullet {
                                            Vector2 position;
                                            Vector2 speed;
                                            float radius;
                                            bool active; // Mermi şu an sahnede mi?
                                            Color color;
                                        } Bullet;

                                        
                                        typedef struct Dusman {
                                            Rectangle rec; // position yerine artık bunu kullanıyoruz (x, y, width, height)
                                            float speed;
                                            bool active;
                                            int can;
                                        } Dusman;

typedef struct 
{
    float zorluk;
    Color duvarrengi;
    float efektSuresi;
    float duvarefekti;
    float dashefekti;
    float dashbekleme;
} Durum;


//Kayıt sistemi
typedef struct {
    int hizgucu, duvargucu, maxcangucu, mermigucu, ganimet;
} Kayitsistemi;
int enyuksekpuan;
int main() {
    InitAudioDevice();
    Music muzik = LoadMusicStream("assets/raylibmusic.wav");
    PlayMusicStream(muzik);
    SetMusicVolume(muzik, 0.5f);

    bool oyunkaydedildi = false;
    Kayitsistemi kayit;
    FILE *skordosya = fopen("enyuksekskor.dat", "rb"); 
    if (skordosya == NULL){
        enyuksekpuan = 0;
    }
    else{
        fread(&enyuksekpuan, sizeof(enyuksekpuan), 1 , skordosya);
    }
    FILE *dosya = fopen("skorlar.dat", "rb"); // yazıcalağı zaman
    if (dosya == NULL){
        kayit.duvargucu = 0;
        kayit.ganimet = 0;
        kayit.hizgucu = 0;
        kayit.maxcangucu = 0;
        kayit.mermigucu = 0;
    }
    else{
        fread(&kayit, sizeof(Kayitsistemi), 1, dosya);
    }
    fclose(dosya);
    //eğer kayıt dosyası null ise en yüksek skor ve diğer değerler (ganimet, skiller) başta 0 olacak


    Durum oyunDurumu;
    oyunDurumu.zorluk = 0;
    oyunDurumu.duvarrengi = DARKGRAY;
    oyunDurumu.efektSuresi = 0;
    oyunDurumu.duvarefekti = 0;
    oyunDurumu.dashefekti = 0;
    oyunDurumu.dashbekleme = 0;

    //yükseltmeler
    int duvarmesafesi, duvarkalinlik,maxduvar,duvarcani;
    switch (kayit.duvargucu)
    {
    case 0:
        maxduvar = 100;
        duvarmesafesi = 70; 
        duvarkalinlik = 20;
        break;
    case 1:
        maxduvar = 120;
        duvarmesafesi = 80; 
        duvarkalinlik = 25;
        break;
    case 2:
        maxduvar = 135;
        duvarmesafesi = 90; 
        duvarkalinlik = 30;
        break;
    case 3:
        maxduvar = 150;
        duvarmesafesi = 100; 
        duvarkalinlik = 35;
        break;
    } 
    duvarcani = maxduvar;


    InitWindow(EKRAN_GENISLIK, EKRAN_YUKSEKLIK, "Aziz Misak Raylib Project");
    SetTargetFPS(60);

    // --- OYUNCU AYARLARI ---
    Oyuncu oyuncu;
    oyuncu.dunyaKonumu = (Vector2){ 0.0f, 0.0f }; // Dünyanın 0,0 noktasında başla
    switch (kayit.hizgucu)
    {
    case 0:
        oyuncu.hiz = 2.0f;
        break;
    case 1:
        oyuncu.hiz = 2.5f;
        break;
    case 2:
        oyuncu.hiz = 3.0f;
        break;
    case 3:
        oyuncu.hiz = 3.5f;
        break;
    } 
    oyuncu.renk = YELLOW;
    oyuncu.boyut = 40.0f;
    switch (kayit.maxcangucu)
    {
    case 0:
        oyuncu.maxcan = 100;
        break;
    case 1:
        oyuncu.maxcan = 120;
        break;
    case 2:
        oyuncu.maxcan = 135;
        break;
    case 3:
        oyuncu.maxcan = 150;
        break;
    } 
    oyuncu.can = oyuncu.maxcan;
    oyuncu.ganimet = kayit.ganimet;
    oyuncu.skor = 0;
    oyuncu.enyuksekskor = enyuksekpuan;

    //Duvarlar
    bool wallactive = true;
    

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

    //Mağaza butonu rectangle (buton olması için)
    typedef struct 
    {
        Rectangle konum;
        bool aktif;
        Color renk;
    } Buton;
    
    Buton magazabuton;
    magazabuton.konum.x = EKRAN_GENISLIK - 140;
    magazabuton.konum.y = EKRAN_YUKSEKLIK - 70;
    magazabuton.konum.height = 50;
    magazabuton.konum.width = 120;
    magazabuton.aktif = false;

    Buton yetenekbuton0;
    yetenekbuton0.konum.x = EKRAN_GENISLIK - 140;
    yetenekbuton0.konum.y = EKRAN_YUKSEKLIK - 140;
    yetenekbuton0.konum.height = 50;
    yetenekbuton0.konum.width = 120;
    yetenekbuton0.aktif = false;

    Buton yetenekbuton1;
    yetenekbuton1.konum.x = EKRAN_GENISLIK - 140;
    yetenekbuton1.konum.y = EKRAN_YUKSEKLIK - 210;
    yetenekbuton1.konum.height = 50;
    yetenekbuton1.konum.width = 120;
    yetenekbuton1.aktif = false;

    Buton yetenekbuton2;
    yetenekbuton2.konum.x = EKRAN_GENISLIK - 140;
    yetenekbuton2.konum.y = EKRAN_YUKSEKLIK - 280;
    yetenekbuton2.konum.height = 50;
    yetenekbuton2.konum.width = 120;
    yetenekbuton2.aktif = false;

    Buton yetenekbuton3;
    yetenekbuton3.konum.x = EKRAN_GENISLIK - 140;
    yetenekbuton3.konum.y = EKRAN_YUKSEKLIK - 350;
    yetenekbuton3.konum.height = 50;
    yetenekbuton3.konum.width = 120;
    yetenekbuton3.aktif = false;
    

    // --- KAMERA AYARLARI ---
    Camera2D kamera = { 0 };
    kamera.zoom = 1.0f;
    
    // Kamera kimi takip edecek? (Başlangıçta 0,0)
    kamera.target = oyuncu.dunyaKonumu; 
    
    // Kameranın odak noktası ekranın neresi olsun? (TAM ORTASI)
    kamera.offset = (Vector2){ EKRAN_GENISLIK / 2.0f, EKRAN_YUKSEKLIK / 2.0f };
    kamera.rotation = 0.0f;

    Texture2D cimenler = LoadTexture("assets/grass.png");

    //Mermi
                                        Bullet bullets[MAX_BULLETS] = { 0 }; // Tüm mermileri sıfırla/pasif yap
                                        for (int i = 0; i < MAX_BULLETS; i++) {
                                            bullets[i].position = (Vector2){ 0, 0 };
                                            bullets[i].speed = (Vector2){ 0, -10 }; // Y ekseninde yukarı gitmesi için negatif hız
                                            switch (kayit.mermigucu)
                                            {
                                            case 0:
                                                bullets[i].radius = 5;
                                                break;
                                            case 1:
                                                bullets[i].radius = 7;
                                                break;
                                            case 2:
                                                bullets[i].radius = 10;
                                                break;
                                            case 3:
                                                bullets[i].radius = 12;
                                                break;
                                            }
                                            bullets[i].active = false; // Başlangıçta hiçbiri aktif değil
                                            bullets[i].color = DARKPURPLE;
                                        }
                                        // Düşmanlar
                                        Dusman dusmanlar[MAX_DUSMAN] = { 0 };
                                        int dusmanSpawnSayaci = 0;
    while (!WindowShouldClose()) {
        UpdateMusicStream(muzik);
        
        //Mouse ile yapılan açı
        Vector2 mouseWorld = GetScreenToWorld2D(GetMousePosition(), kamera);
        Vector2 mouseKonum = GetMousePosition();

        float dy = mouseWorld.y - oyuncu.dunyaKonumu.y; 
        float dx = mouseWorld.x - oyuncu.dunyaKonumu.x;
        float bakisacisi = atan2f(dy, dx) * RAD2DEG;

        if(oyuncu.can > 0){
            oyunDurumu.zorluk += GetFrameTime();

                                                // --- DÜŞMAN OLUŞTURMA (SPAWNER) ---
                                        dusmanSpawnSayaci++;
                                        if (dusmanSpawnSayaci >= ((rand() % 60) + 60) - oyunDurumu.zorluk/2) // Her 60 karede (yaklaşık 1 saniye) bir düşman üret
                                        {
                                            dusmanSpawnSayaci = 0;
                                            for (int i = 0; i < MAX_DUSMAN; i++) 
                                            {
                                                // ... while döngüsü içindeki spawn kısmı ...
                                                    if (!dusmanlar[i].active) 
                                                    {
                                                        float rastgeleAci = (float)GetRandomValue(0, 360) * DEG2RAD;
                                                        float dogumMesafesi = 2300.0f; 

                                                        // Düşman boyutları (Örneğin 40x40 piksel)
                                                        float dusmanGenislik = 40.0f;
                                                        float dusmanYukseklik = 40.0f;

                                                        // Konum hesaplama (rec.x ve rec.y'ye atıyoruz)
                                                        dusmanlar[i].rec.x = oyuncu.dunyaKonumu.x + cosf(rastgeleAci) * dogumMesafesi;
                                                        dusmanlar[i].rec.y = oyuncu.dunyaKonumu.y + sinf(rastgeleAci) * dogumMesafesi;
                                                        
                                                        // Genişlik ve yüksekliği set etmeyi unutma!
                                                        dusmanlar[i].rec.width = dusmanGenislik;
                                                        dusmanlar[i].rec.height = dusmanYukseklik;

                                                        dusmanlar[i].speed = (rand() % 2) + 3;
                                                        dusmanlar[i].active = true;

                                                        dusmanlar[i].can = 100;
                                                        break;
                                                    }
                                            }
                                        }

                                                                                // --- DÜŞMAN HAREKETİ (TAKİP SİSTEMİ) ---
                                                                                // --- DÜŞMAN HAREKETİ VE DUVAR ÇARPIŞMASI (RECTANGLE İLE) ---
                                        for (int i = 0; i < MAX_DUSMAN; i++) 
                                        {
                                            if (dusmanlar[i].active) 
                                            {
                                                // 1. Düşmanın MERKEZİNİ bul (Rectangle x,y sol üst köşedir, ortasını hedef alalım)
                                                Vector2 dusmanMerkez = { 
                                                    dusmanlar[i].rec.x + dusmanlar[i].rec.width / 2, 
                                                    dusmanlar[i].rec.y + dusmanlar[i].rec.height / 2 
                                                };
                                                
                                                // 2. Oyuncuya olan yönü hesapla
                                                Vector2 yon = Vector2Subtract(oyuncu.dunyaKonumu, dusmanMerkez);
                                                yon = Vector2Normalize(yon); // Birim vektör yap

                                                // 3. Hız vektörünü hazırla
                                                float moveX = yon.x * dusmanlar[i].speed;
                                                float moveY = yon.y * dusmanlar[i].speed;

                                                // ---------------------------------------------------------
                                                // --- X EKSENİ HAREKETİ (Önce X'i uygula, çarpışma varsa geri al) ---
                                                // ---------------------------------------------------------
                                                dusmanlar[i].rec.x += moveX;

                                                // 4 Duvarı tek tek kontrol et (VEYA mantığıyla)
                                                if (CheckCollisionRecs(dusmanlar[i].rec, duvar1) || 
                                                    CheckCollisionRecs(dusmanlar[i].rec, duvar2) || 
                                                    CheckCollisionRecs(dusmanlar[i].rec, duvar3) || 
                                                    CheckCollisionRecs(dusmanlar[i].rec, duvar4) ) 
                                                {
                                                    if(wallactive){
                                                        dusmanlar[i].active = false;
                                                        duvarcani -= 5;
                                                        oyunDurumu.duvarefekti = 0.1f;
                                                        
                                                    }
                                                }

                                                // ---------------------------------------------------------
                                                // --- Y EKSENİ HAREKETİ (Sonra Y'yi uygula, çarpışma varsa geri al) ---
                                                // ---------------------------------------------------------
                                                dusmanlar[i].rec.y += moveY;

                                                // 4 Duvarı tekrar kontrol et
                                                if (CheckCollisionRecs(dusmanlar[i].rec, duvar1) || 
                                                    CheckCollisionRecs(dusmanlar[i].rec, duvar2) || 
                                                    CheckCollisionRecs(dusmanlar[i].rec, duvar3) || 
                                                    CheckCollisionRecs(dusmanlar[i].rec, duvar4)) 
                                                {
                                                    if(wallactive){
                                                        dusmanlar[i].active = false;
                                                        duvarcani -= 5;
                                                        oyunDurumu.duvarefekti = 0.1f;
                                                        
                                                    }
                                                }

                                                Rectangle oyuncuRec = { 
                                                    oyuncu.dunyaKonumu.x - (oyuncu.boyut),  // X Konumu
                                                    oyuncu.dunyaKonumu.y - (oyuncu.boyut),  // Y Konumu
                                                    oyuncu.boyut,                 // Oyuncunun Genişliği (Bunu çizim kodundaki boyuta eşitle)
                                                    oyuncu.boyut                  // Oyuncunun Yüksekliği
                                                };

                                                if(CheckCollisionRecs(oyuncuRec, dusmanlar[i].rec)){
                                                    oyuncu.can -= 5;
                                                    oyunDurumu.efektSuresi = 0.1f;
                                                    dusmanlar[i].active = false;
                                                }
                                                
                                                for(int a = 0; a < MAX_BULLETS; a++){
                                                    if (!bullets[a].active) continue;
                                                    Rectangle bulletRec = { 
                                                    bullets[a].position.x - bullets[a].radius, // X: Ortalamak için sola çek
                                                    bullets[a].position.y - bullets[a].radius, // Y: Ortalamak için yukarı çek
                                                    bullets[a].radius * 2,                     // Genişlik: Yarıçap x 2 (Çap)
                                                    bullets[a].radius * 2              // Oyuncunun Yüksekliği
                                                };
                                                    if(CheckCollisionRecs(bulletRec, dusmanlar[i].rec)){
                                                        bullets[a].active = false;
                                                        switch (kayit.mermigucu)
                                                        {
                                                        case 0:
                                                            dusmanlar[i].can -= 20;
                                                            break;
                                                        case 1:
                                                            dusmanlar[i].can -= 25;
                                                            break;
                                                        case 2:
                                                            dusmanlar[i].can -= 35;
                                                            break;
                                                        case 3:
                                                            dusmanlar[i].can -= 50;
                                                            break;
                                                        }
                                                        
                                                    }
                                                }
                                                if(dusmanlar[i].can <= 0){
                                                    oyuncu.skor ++;
                                                    oyuncu.ganimet += rand() % 3 + 1;
                                                    dusmanlar[i].active = false;
                                                }
                                            }
                                        }
                                                

        
                                                if (IsMouseButtonPressed(0))
                                                {
                                                    for (int i = 0; i < MAX_BULLETS; i++)
                                                    {
                                                        if (!bullets[i].active)
                                                        {
                                                            // 1. Mermiyi oyuncunun merkezine koy
                                                            bullets[i].position = (Vector2){ oyuncu.dunyaKonumu.x, oyuncu.dunyaKonumu.y }; 

                                                            // 2. HIZI HESAPLA (Sadece ateş anında 1 kere yapılır!)
                                                            // Bu sayede mermi namludan çıktıktan sonra yön değiştirmez.
                                                            float mermiHizi = 15.0f;
                                                            
                                                            // DİKKAT: Raylib koordinat sisteminde Y aşağı doğru artar, X sağa doğru artar.
                                                            // Matematiksel formül: X = cos, Y = sin
                                                            bullets[i].speed.x = cosf(bakisacisi * DEG2RAD) * mermiHizi;
                                                            bullets[i].speed.y = sinf(bakisacisi * DEG2RAD) * mermiHizi;

                                                            // 3. Mermiyi aktif et
                                                            bullets[i].active = true;
                                                            break; // Tek seferde 1 mermi at
                                                        }
                                                    }
                                                }



                                                            // Mermi oluşturma döngüsünün içi (Ateş etme tuşuna basıldığında)
                                            // Bütün mermileri gez ve hareket ettir
                for (int i = 0; i < MAX_BULLETS; i++)
                {
                    if (bullets[i].active)
                    {
                        // SENİN KODUNDAKİ HATALI KISIM ŞURASIYDI:
                        // bullets[i].position.y += bullets[i].speed.x; (YANLIŞTI)
                        
                        // DOĞRUSU:
                        bullets[i].position.x += bullets[i].speed.x; // X hızını X konumuna ekle
                        bullets[i].position.y += bullets[i].speed.y; // Y hızını Y konumuna ekle

                        // (İsteğe bağlı) Mermi çok uzağa gittiyse yok et
                        if (sqrt(pow(bullets[i].position.x - oyuncu.dunyaKonumu.x, 2) + pow(bullets[i].position.y - oyuncu.dunyaKonumu.y, 2)) > 2000)
                        {
                            bullets[i].active = false;
                        }
                    }
                }

                
        oyunDurumu.dashbekleme -= GetFrameTime();
        if(oyunDurumu.dashbekleme < 0){
            oyunDurumu.dashbekleme = 0;
        }
        // DASH
        if(IsKeyPressed(KEY_SPACE) && oyunDurumu.dashbekleme <= 0){
            oyunDurumu.dashefekti = 0.2f;
        }
        if(oyunDurumu.dashefekti > 0){
            oyuncu.hiz += 4.0f;
            oyunDurumu.dashefekti -= GetFrameTime();
            oyunDurumu.dashbekleme = 5;
        }
        else if(oyunDurumu.dashefekti <= 0){
            switch (kayit.hizgucu)
                {
                case 0:
                    oyuncu.hiz = 2.0f;
                    break;
                case 1:
                    oyuncu.hiz = 2.5f;
                    break;
                case 2:
                    oyuncu.hiz = 3.0f;
                    break;
                case 3:
                    oyuncu.hiz = 3.5f;
                    break;
                } 
        }



        // 1. HAREKET MANTIĞI
        if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D)){
            oyuncu.dunyaKonumu.x += oyuncu.hiz;
        } 
        if(oyuncu.dunyaKonumu.x > duvarmesafesi && wallactive){
            oyuncu.dunyaKonumu.x -= oyuncu.hiz;
        }
        if (IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A)){
            oyuncu.dunyaKonumu.x -= oyuncu.hiz;
        }
        if(oyuncu.dunyaKonumu.x < (duvarmesafesi - (oyuncu.boyut)) * -1 && wallactive){
            oyuncu.dunyaKonumu.x += oyuncu.hiz;
        } 
        if (IsKeyDown(KEY_UP) || IsKeyDown(KEY_W)){
            oyuncu.dunyaKonumu.y -= oyuncu.hiz;
        }
        if(oyuncu.dunyaKonumu.y < (duvarmesafesi -(oyuncu.boyut)) * -1 && wallactive){
            oyuncu.dunyaKonumu.y += oyuncu.hiz;
        }
        if (IsKeyDown(KEY_DOWN) || IsKeyDown(KEY_S)){
            oyuncu.dunyaKonumu.y += oyuncu.hiz;
        }
        if(oyuncu.dunyaKonumu.y > (duvarmesafesi ) && wallactive){
            oyuncu.dunyaKonumu.y -= oyuncu.hiz;
        }
        
        // Zoom yapma özelliği (Mouse tekerleği ile)
        kamera.zoom -= oyunDurumu.zorluk * 0.000001f;
            if (kamera.zoom < 0.5f) kamera.zoom = 0.5f; // Çok küçülmesin
        
        if(duvarcani <= 0){
            duvarcani = 0;
            wallactive = false;
        }
        if(duvarcani > 0){
            wallactive = true;
        }

        if(duvarcani > maxduvar){
            duvarcani = maxduvar;
        }

        //Duvar hasar efekti
        if(oyunDurumu.duvarefekti > 0){
            oyunDurumu.duvarefekti -= GetFrameTime();
            oyunDurumu.duvarrengi = BLACK;
        }
        else if(oyunDurumu.duvarefekti <= 0){
            oyunDurumu.duvarrengi = DARKGRAY;
        }
       
        //Mouse butonun üstünde mi?
        magazabuton.renk = MAROON; 
        if (CheckCollisionPointRec(mouseKonum, magazabuton.konum)) {
            
            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && magazabuton.aktif) {
                magazabuton.aktif = false;
            }
            else if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && !magazabuton.aktif) {
                magazabuton.aktif = true;
            }
        } else {
            // Fare üzerinde değilse normal renge dön
            magazabuton.renk = DARKBLUE;
        }
        yetenekbuton0.renk = RED;
        yetenekbuton1.renk = RED;
        yetenekbuton2.renk = RED;
        yetenekbuton3.renk = RED;
        if(magazabuton.aktif){
            if(CheckCollisionPointRec(mouseKonum, yetenekbuton0.konum)){
                yetenekbuton0.renk = BLUE;
                if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && oyuncu.ganimet >= 30 && kayit.hizgucu < 3){
                    kayit.hizgucu += 1;
                    oyuncu.ganimet -= 30;
                }
            }

            if(CheckCollisionPointRec(mouseKonum, yetenekbuton1.konum)){
                yetenekbuton1.renk = BLUE;
                if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && oyuncu.ganimet >= 40 && kayit.duvargucu < 3){
                    kayit.duvargucu += 1;
                    oyuncu.ganimet -= 40;
                }
            }
            
            if(CheckCollisionPointRec(mouseKonum, yetenekbuton2.konum)){
                yetenekbuton2.renk = BLUE;
                if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && oyuncu.ganimet >= 40 && kayit.maxcangucu < 3){
                    kayit.maxcangucu += 1;
                    oyuncu.ganimet -= 40;
                }
            }
      
            if(CheckCollisionPointRec(mouseKonum, yetenekbuton3.konum)){
                yetenekbuton3.renk = BLUE;
                if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && oyuncu.ganimet >= 35 && kayit.mermigucu < 3){
                    kayit.mermigucu += 1;
                    oyuncu.ganimet -= 35;
                }
            }

        }

        }

        if(oyuncu.can <= 0){
            if(!oyunkaydedildi){
                kayit.ganimet = oyuncu.ganimet;
                if(enyuksekpuan < oyuncu.skor){
                    enyuksekpuan = oyuncu.skor;
                }
                FILE *dosya = fopen("skorlar.dat", "wb"); // "wb" eskiyi siler yeniyi yazar
                if (dosya != NULL) {
                    fwrite(&kayit, sizeof(kayit), 1, dosya);
                    fclose(dosya);
                }
                FILE *skordosya = fopen("enyuksekskor.dat", "wb"); 
                if (skordosya != NULL) {
                    fwrite(&enyuksekpuan, sizeof(enyuksekpuan), 1, skordosya);
                    fclose(skordosya);
                }// "wb" eskiyi siler yeniyi yazar
                oyunkaydedildi = true;
            }
        }

        if(oyuncu.can <= 0 && IsKeyPressed(KEY_R)){
            oyunDurumu.zorluk = 0;
            kamera.zoom = 1.0f;
            FILE *skordosya = fopen("enyuksekskor.dat", "rb"); 
            if (skordosya == NULL){
                enyuksekpuan = 0;
            }
            else{
                fread(&enyuksekpuan, sizeof(enyuksekpuan), 1 , skordosya);
            }
            FILE *dosya = fopen("skorlar.dat", "rb"); // yazıcalağı zaman
            if (dosya == NULL){
                kayit.duvargucu = 0;
                kayit.ganimet = 0;
                kayit.hizgucu = 0;
                kayit.maxcangucu = 0;
                kayit.mermigucu = 0;
            }
            else{
                fread(&kayit, sizeof(Kayitsistemi), 1, dosya);
            }
            fclose(dosya);
            fclose(skordosya);

            for (int i = 0; i < MAX_BULLETS; i++) {
                                            bullets[i].position = (Vector2){ 0, 0 };
                                            bullets[i].speed = (Vector2){ 0, -10 }; // Y ekseninde yukarı gitmesi için negatif hız
                                            switch (kayit.mermigucu)
                                            {
                                            case 0:
                                                bullets[i].radius = 5;
                                                break;
                                            case 1:
                                                bullets[i].radius = 7;
                                                break;
                                            case 2:
                                                bullets[i].radius = 10;
                                                break;
                                            case 3:
                                                bullets[i].radius = 12;
                                                break;
                                            }
                                            bullets[i].active = false; // Başlangıçta hiçbiri aktif değil
                                            bullets[i].color = DARKPURPLE;
                                        }


            switch (kayit.maxcangucu)
                {
                case 0:
                    oyuncu.maxcan = 100;
                    break;
                case 1:
                    oyuncu.maxcan = 120;
                    break;
                case 2:
                    oyuncu.maxcan = 135;
                    break;
                case 3:
                    oyuncu.maxcan = 150;
                    break;
                }

            switch (kayit.hizgucu)
                {
                case 0:
                    oyuncu.hiz = 2.0f;
                    break;
                case 1:
                    oyuncu.hiz = 2.5f;
                    break;
                case 2:
                    oyuncu.hiz = 3.0f;
                    break;
                case 3:
                    oyuncu.hiz = 3.5f;
                    break;
                } 

            switch (kayit.duvargucu)
                {
                case 0:
                    maxduvar = 100;
                    duvarmesafesi = 70; 
                    duvarkalinlik = 20;
                    break;
                case 1:
                    maxduvar = 120;
                    duvarmesafesi = 80; 
                    duvarkalinlik = 25;
                    break;
                case 2:
                    maxduvar = 135;
                    duvarmesafesi = 90; 
                    duvarkalinlik = 30;
                    break;
                case 3:
                    maxduvar = 150;
                    duvarmesafesi = 100; 
                    duvarkalinlik = 35;
                    break;
                } 

                duvar1.x = (duvarmesafesi + duvarkalinlik) * -1;
                duvar1.y = duvarmesafesi;
                duvar1.height = duvarkalinlik;
                duvar1.width = (duvarmesafesi * 2) + (duvarkalinlik * 2);
                
                duvar2.x = (duvarmesafesi + duvarkalinlik) * -1;
                duvar2.y = duvarmesafesi * -1;
                duvar2.height = (duvarmesafesi * 2);
                duvar2.width = duvarkalinlik;

                duvar3.x = (duvarmesafesi + duvarkalinlik) * -1;
                duvar3.y = (duvarmesafesi + duvarkalinlik) * -1;
                duvar3.height = duvarkalinlik;
                duvar3.width = (duvarmesafesi * 2) + (duvarkalinlik * 2);

                duvar4.x = duvarmesafesi;
                duvar4.y = duvarmesafesi * -1;
                duvar4.height = (duvarmesafesi * 2);
                duvar4.width = duvarkalinlik;


                oyuncu.can = oyuncu.maxcan;
            duvarcani = maxduvar;
            for(int i = 0; i < MAX_DUSMAN; i++){
                if(i < 50){
                    bullets[i].active = false;
                }
                dusmanlar[i].active = false;
            }
            oyuncu.skor = 0;
            oyuncu.dunyaKonumu.x = 0;
            oyuncu.dunyaKonumu.y = 0;
            oyunkaydedildi = false;
        }

        if(oyuncu.can <= 0 && IsKeyPressed(KEY_T)){
            remove("skorlar.dat");
            oyuncu.ganimet = 0;
        }

        

        // 2. KAMERAYI GÜNCELLE
        // Kameranın hedefi artık oyuncunun yeni pozisyonu
        kamera.target = oyuncu.dunyaKonumu;
        // --- ÇİZİM ---
        BeginDrawing();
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

                // B) OYUNCUYU ÇİZ
                // Dikkat: Oyuncuyu çizmek için Rectangle oluşturuyoruz ama x,y değerleri dünya konumu
                Rectangle oyuncuRect = { 
                    oyuncu.dunyaKonumu.x - oyuncu.boyut/2, // Ortalamak için
                    oyuncu.dunyaKonumu.y - oyuncu.boyut/2, 
                    oyuncu.boyut, 
                    oyuncu.boyut 
                };
                Vector2 O = { oyuncu.boyut / 2.0f, oyuncu.boyut / 2.0f };
                DrawRectanglePro(oyuncuRect, O, bakisacisi + 5, YELLOW);

                if(wallactive){
                    DrawRectangleRec(duvar1, oyunDurumu.duvarrengi);
                    DrawRectangleRec(duvar2, oyunDurumu.duvarrengi);
                    DrawRectangleRec(duvar3, oyunDurumu.duvarrengi);
                    DrawRectangleRec(duvar4, oyunDurumu.duvarrengi);
                }
                
                // Referans olsun diye (0,0) noktasına kırmızı bir daire koyalım
                DrawCircle(0, 0, 3, RED); 
                                                            for (int i = 0; i < MAX_BULLETS; i++)
                                                        {
                                                            if (bullets[i].active)
                                                            {
                                                                DrawCircleV(bullets[i].position, bullets[i].radius, bullets[i].color);
                                                            }
                                                        }


                                                        // Çizim Bloğu
                                                        for (int i = 0; i < MAX_DUSMAN; i++) 
                                                        {
                                                            if (dusmanlar[i].active) 
                                                            {
                                                                DrawRectangleRec(dusmanlar[i].rec, RED); // Kırmızı kare düşman
                                                                // İstersen dış hat çizmek için:
                                                                // DrawRectangleLinesEx(dusmanlar[i].rec, 2, BLACK); 
                                                            }
                                                        }
            EndMode2D(); // !!! BÜYÜ BURADA BİTİYOR !!!
            
            // --- UI (ARAYÜZ) ÇİZİMİ ---
            // Burası kameradan etkilenmez, ekrana yapışık kalır (Can barı, skor vb.)
            DrawRectangle(0, 0,  250, 100, DARKGRAY);
            DrawText("K*ll 'Em All", 10, 10, 20, WHITE);
            DrawText(TextFormat("Konum: %.0f, %.0f", oyuncu.dunyaKonumu.x, oyuncu.dunyaKonumu.y), 10, 40, 20, YELLOW);
            DrawFPS(10, 70);
            
            //SOL ALT ARKA PLAN
            DrawRectangle(0, EKRAN_YUKSEKLIK - 170,  400, 170, DARKGRAY);
            //Duvar can barları
            DrawText("DUVAR CANI", 20, EKRAN_YUKSEKLIK - 90, 18, WHITE);
            DrawRectangle(20, EKRAN_YUKSEKLIK - 70,  maxduvar, 15, GRAY); // Max için arkaplan 
            DrawRectangle(20, EKRAN_YUKSEKLIK - 70,  duvarcani, 15, BLUE);
            
            //Karakter can barı
            DrawText("CAN", 20, EKRAN_YUKSEKLIK - 45, 18, WHITE);
            DrawRectangle(20, EKRAN_YUKSEKLIK - 25,  oyuncu.maxcan, 15, GRAY); // Max için arkaplan 
            DrawRectangle(20, EKRAN_YUKSEKLIK - 25,  oyuncu.can, 15, RED);
            DrawText(TextFormat("HIZ: %.1f", oyuncu.hiz),20 ,EKRAN_YUKSEKLIK - 120, 18, WHITE);
            DrawText("DASH:",270 ,EKRAN_YUKSEKLIK - 160, 20, WHITE);
            if(oyunDurumu.dashbekleme == 0){
                DrawRectangle(330, EKRAN_YUKSEKLIK - 160,  20, 20, GREEN);
            }
            DrawText(TextFormat("DUVAR KALINLIK: %d", duvarkalinlik),20 ,EKRAN_YUKSEKLIK - 140, 18, WHITE);
            DrawText(TextFormat("DUVAR MESAFESI: %d", duvarmesafesi),20 ,EKRAN_YUKSEKLIK - 160, 18, WHITE);

            //Sağ üst (skor)
            DrawRectangle(EKRAN_GENISLIK - 220, 0,  220, 160, DARKGRAY);
            DrawText(TextFormat("SKOR: %d",oyuncu.skor), EKRAN_GENISLIK - 200, 20, 25, WHITE);
            DrawText(TextFormat("GANIMET: %d",oyuncu.ganimet), EKRAN_GENISLIK - 200, 60, 25, YELLOW);
            DrawText(TextFormat("EN IYI SKOR:\n %d",oyuncu.skor < enyuksekpuan ? enyuksekpuan : oyuncu.skor), EKRAN_GENISLIK - 200, 100, 25, WHITE);
            

            //Sağ alt buton
            DrawRectangleRec(magazabuton.konum, magazabuton.renk);
            DrawText("Magaza", EKRAN_GENISLIK - 125, EKRAN_YUKSEKLIK - 55, 25, WHITE);
            //Yazılar
            if(!wallactive){
                DrawText("DUVAR YIKILDI...\n       KAÇ", (EKRAN_GENISLIK/2) - 300, 20, 80, RED);
            }
            else{
                DrawText("DUVARI SAVUN!", (EKRAN_GENISLIK/2) - 300, 20, 80, DARKPURPLE);
            }

            //Mağaza Menüsü
            if(magazabuton.aktif){
                 DrawRectangleRec(yetenekbuton0.konum, yetenekbuton0.renk); //hız
                 DrawRectangleRec(yetenekbuton1.konum, yetenekbuton1.renk); //duvar canı //bu kalınlıkla eşdeğer olsun ,duvar mesafesi
                 DrawRectangleRec(yetenekbuton2.konum, yetenekbuton2.renk); //karakter canı
                 DrawRectangleRec(yetenekbuton3.konum, yetenekbuton3.renk); //merminin götürdüğü can
                 DrawText("Yetenekler bir sonraki\noyunda aktif olur.",magazabuton.konum.x - 100, magazabuton.konum.y - 350,  20, WHITE); 
                 DrawText("Hiz -30", yetenekbuton0.konum.x + 20, yetenekbuton0.konum.y + 15, 18, WHITE);
                 DrawText("Duvar -40", yetenekbuton1.konum.x + 20, yetenekbuton1.konum.y + 15, 18, WHITE);
                 DrawText("Can -40", yetenekbuton2.konum.x + 20, yetenekbuton2.konum.y + 15, 18, WHITE);
                 DrawText("Mermi -35", yetenekbuton3.konum.x + 20, yetenekbuton3.konum.y + 15, 18, WHITE);
            }

            DrawText(TextFormat("Mermi: %d\nDuvar: %d\nCan: %d\nHiz: %d", kayit.mermigucu, kayit.duvargucu, kayit.maxcangucu, kayit.hizgucu), EKRAN_GENISLIK - 300, EKRAN_YUKSEKLIK - 100, 20, WHITE);
            //Hasar efekti
            if (oyunDurumu.efektSuresi > 0) 
            {
                oyunDurumu.efektSuresi -= GetFrameTime(); // Süreyi azalt

                // Ekran boyutunda kırmızı çerçeve çiz
                DrawRectangleLinesEx((Rectangle){0, 0, GetScreenWidth(), GetScreenHeight()}, 10, RED);
            }
                    
                if(oyuncu.can <= 0){
                    DrawRectangle(0,0, EKRAN_GENISLIK, EKRAN_YUKSEKLIK, BLACK);
                    DrawText("  RUHSUZ OLMAK\nBEDENINE YAKISTI", (EKRAN_GENISLIK/2) - 400, EKRAN_YUKSEKLIK/10, 80, RED);
                    DrawText("TEKRAR ICIN R'YE BAS", (EKRAN_GENISLIK/2) - 500, EKRAN_YUKSEKLIK/2, 80, GREEN);
                    DrawText("KAYDI SILMEK ICIN T'YE BAS", (EKRAN_GENISLIK/2) - 600, EKRAN_YUKSEKLIK - 200, 80, YELLOW);
                }
                EndDrawing();
            }

    CloseWindow();
    return 0;
}