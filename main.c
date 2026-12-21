#include "raylib.h"
#include <stdlib.h>
#include <time.h>
#include <stdio.h>
#include <string.h>
// SABİTLER VE TANIMLAR
#define MAX_DUSMAN 10
#define MAX_MATERYAL 5
#define MAX_KUTU 2
// Dosya yolu herkesin kendi bilgisayarına göre düzenlenmelidir
#define DOSYA_YOLU "/Users/ysabanci/CLionProjects/oyun/raylibdokusu/"
#define SKOR_DOSYASI "highscores.txt"
#define MAX_SKOR 10
// Oyun modlarını tanımlayan enum
typedef enum { NORMAL_MOD, SEYTANI_MOD, ILAHI_MOD } OyunModu;

// Oyun elementlerinin struct yapıları
typedef struct { Vector2 pozisyon; Vector2 hiz; float yaricap; int can; int skor; Texture2D doku; } Oyuncu;
typedef struct { Rectangle alan; bool aktif; Texture2D doku; } Dusman;
typedef struct { Vector2 pozisyon; float yaricap; bool aktif; Texture2D doku; float donusAcisi; } Simit;
typedef struct { Rectangle alan; bool aktif; Texture2D doku; } GizemliKutu;
typedef struct { char isim[9]; int skor; } SkorKaydi;

// FIZIK AYARI VE OYUN MEKANIGI TABLOSU (Sırasıyla Normal, Şeytani, İlahi Mod)
const float HIZ_MODU[]       = { 200.0f, 500.0f, 200.0f };
const float YERCEKIMI_MODU[] = { 800.0f, 800.0f, 400.0f };
const float ZIPLAMA_MODU[]   = { -350.0f, -350.0f, -250.0f };
const int   DUSMAN_IHTIMALI[]= { 10, 30, 2 };
const int   SIMIT_IHTIMALI[] = { 10, 2, 30 };

// GLOBAL DEGISKENLER
const int ekranGenisligi = 1080;
const int ekranYuksekligi = 600;
SkorKaydi enYuksekSkorlar[MAX_SKOR];
char OyuncuAdi[9] = {0};
int IsimHarfSayisi = 0;
bool isimGirildi = false;
// Skorları dosyadan yükleyen fonksiyon
void SkorlariYukle() {
    FILE *dosya = fopen(SKOR_DOSYASI, "r");
    if (dosya) {
        for (int i = 0; i < MAX_SKOR; i++) {
            if (fscanf(dosya, "%8s %d", enYuksekSkorlar[i].isim, &enYuksekSkorlar[i].skor) != 2) {
                strcpy(enYuksekSkorlar[i].isim, "*"); enYuksekSkorlar[i].skor = 0;
            }
        }
        fclose(dosya);
    } else {
        for (int i = 0; i < MAX_SKOR; i++) { strcpy(enYuksekSkorlar[i].isim, "*"); enYuksekSkorlar[i].skor = 0; }
    }
}
// Skorları dosyaya kaydeden fonksiyon
void SkorlariKaydet() {
    FILE *dosya = fopen(SKOR_DOSYASI, "w");
    if (dosya) {
        for (int i = 0; i < MAX_SKOR; i++) {
            if (enYuksekSkorlar[i].skor > 0) fprintf(dosya, "%s %d\n", enYuksekSkorlar[i].isim, enYuksekSkorlar[i].skor);
        }
        fclose(dosya);
    }
}
// Skorları sıralayan ve yeni skoru ekleyen fonksiyon
void SiralaVeSkorEkle(const char* isim, int skor) {
    // Eğer skor listedeki en düşük skordan büyükse listeye ekle
    if (skor > enYuksekSkorlar[MAX_SKOR-1].skor) {
        strcpy(enYuksekSkorlar[MAX_SKOR-1].isim, isim);
        enYuksekSkorlar[MAX_SKOR-1].skor = skor;

        // Kabarcık Sıralaması (Bubble Sort) - Buyukten kucuge
        for (int i = 0; i < MAX_SKOR - 1; i++) {
            for (int j = 0; j < MAX_SKOR - i - 1; j++) {
                if (enYuksekSkorlar[j].skor < enYuksekSkorlar[j+1].skor) {
                    SkorKaydi gecici = enYuksekSkorlar[j];
                    enYuksekSkorlar[j] = enYuksekSkorlar[j+1];
                    enYuksekSkorlar[j+1] = gecici;
                }
            }
        }
        SkorlariKaydet();
    }
}
// Oyunu sıfırlayan fonksiyon
void OyunuSifirla(Oyuncu *o, Dusman dusmanlar[], Simit simitler[], GizemliKutu kutular[], float *hiz, float *sogumaSuresi) {
    o->pozisyon = (Vector2){ 100, 225 }; o->hiz = (Vector2){ 0, 0 };
    o->can = 10; o->skor = 0; o->yaricap = 9.0f;
    for(int i=0; i<MAX_DUSMAN; i++) dusmanlar[i].aktif = false;
    for(int i=0; i<MAX_MATERYAL; i++) simitler[i].aktif = false;
    for(int i=0; i<MAX_KUTU; i++) kutular[i].aktif = false;
    *hiz = 200.0f;
    *sogumaSuresi = 0.0f;
}

int main(void)
{
    // PENCERE VE SES BAŞLATMA
    InitWindow(ekranGenisligi, ekranYuksekligi, "Martı Firarda");
    InitAudioDevice();
    SetTargetFPS(120);
    srand(time(NULL));

    // DOKU (TEXTURE) YÜKLEME
    Texture2D dokuMarti = LoadTexture(DOSYA_YOLU "marti.png");
    Texture2D dokuKartal = LoadTexture(DOSYA_YOLU "eagle.png");
    Texture2D dokuSimit = LoadTexture(DOSYA_YOLU "rawsimit.png");
    Texture2D dokuKutu   = LoadTexture(DOSYA_YOLU "mysterybox.png");
    Texture2D arkaPlanlar[3];
    arkaPlanlar[0] = LoadTexture(DOSYA_YOLU "normalbg.png");
    arkaPlanlar[1] = LoadTexture(DOSYA_YOLU "v2postapocalypticbg.png");
    arkaPlanlar[2] = LoadTexture(DOSYA_YOLU "heavenlikebg.png");

    // MÜZİK YÜKLEME
    Music muzikler[3][3] = { 0 }; // Diziyi 0 ile başlat (Güvenlik)

    muzikler[0][0] = LoadMusicStream(DOSYA_YOLU "normal.ogg");

    muzikler[1][0] = LoadMusicStream(DOSYA_YOLU "d1.ogg");
    muzikler[1][1] = LoadMusicStream(DOSYA_YOLU "d2.ogg");
    muzikler[1][2] = LoadMusicStream(DOSYA_YOLU "d3.ogg");

    muzikler[2][0] = LoadMusicStream(DOSYA_YOLU "h1.ogg");
    muzikler[2][1] = LoadMusicStream(DOSYA_YOLU "h2.ogg");
    muzikler[2][2] = LoadMusicStream(DOSYA_YOLU "h3.ogg");

    for(int m=0; m<3; m++) for(int t=0; t<3; t++) if(muzikler[m][t].stream.buffer) muzikler[m][t].looping = true; // Döngüsel yap

    // SES EFEKTİ YÜKLEME
    Sound efxSimit = LoadSound(DOSYA_YOLU "simit.ogg"); SetSoundVolume(efxSimit, 0.4f);
    Sound efxOyunBitti = LoadSound(DOSYA_YOLU "gameover.ogg");
    Sound efxHasar = LoadSound(DOSYA_YOLU "seagull.ogg"); SetSoundVolume(efxHasar, 0.6f);

    // DEĞİŞKENLER
    Oyuncu marti = { 0 }; marti.doku = dokuMarti;
    Dusman dusmanlar[MAX_DUSMAN] = { 0 };
    Simit simitler[MAX_MATERYAL] = { 0 };
    GizemliKutu kutular[MAX_KUTU] = { 0 };

    float kaydirmaHizi = 200.0f; // Başlangıçta ekran kayma hızı
    float kutuAlmaBeklemesi = 0.0f; //Gizemli kutu cooldown süresi

    OyunuSifirla(&marti, dusmanlar, simitler, kutular, &kaydirmaHizi, &kutuAlmaBeklemesi);

    float arkaPlanKaymasi = 0.0f; // Arkaplan kayma pozisyonu
    bool duraklat = false, oyunBitti = false, tamEkran = false;

    OyunModu mevcutMod = NORMAL_MOD;

    float efektSayaci = 0.0f, skorCarpanSayaci = 0.0f, ekranTemizlemeSayaci = 0.0f;
    int skorCarpani = 1;
    int mevcutMuzikIndeksi = 0;
    bool skorKaydedildi = false;

    SkorlariYukle();

    PlayMusicStream(muzikler[0][0]);

    // OYUN DÖNGÜSÜ
    while (!WindowShouldClose())
    {
        // İSİM GİRİŞ EKRANI
        if (!isimGirildi) {
            int tus = GetCharPressed();
            while (tus > 0) {
                if ((tus >= 32) && (tus <= 125) && (IsimHarfSayisi < 8)) {
                    OyuncuAdi[IsimHarfSayisi] = (char)tus;
                    OyuncuAdi[IsimHarfSayisi+1] = '\0';
                    IsimHarfSayisi++;
                }
                tus = GetCharPressed();
            }
            if (IsKeyPressed(KEY_BACKSPACE)) {
                IsimHarfSayisi--; if (IsimHarfSayisi < 0) IsimHarfSayisi = 0;
                OyuncuAdi[IsimHarfSayisi] = '\0';
            }
            if (IsKeyPressed(KEY_ENTER) && IsimHarfSayisi > 0) isimGirildi = true;

            //GİRİŞ EKRANI ÇİZİMİ
            BeginDrawing();
                ClearBackground(RAYWHITE);
                DrawText("ISMINIZI GIRINIZ (MAX 8 KARAKTER):", ekranGenisligi/2 - 180, ekranYuksekligi/2 - 50, 20, DARKGRAY);
                DrawText(OyuncuAdi, ekranGenisligi/2 - 50, ekranYuksekligi/2, 40, MAROON);
                DrawText("Baslamak icin ENTER", ekranGenisligi/2 - 100, ekranYuksekligi/2 + 60, 20, LIGHTGRAY);
            EndDrawing();
            continue;
        }

        if (IsKeyPressed(KEY_F)) { ToggleFullscreen(); tamEkran = !tamEkran; }
        if (IsKeyPressed(KEY_P)) duraklat = !duraklat;

        if (!oyunBitti && !duraklat)
        {
            float deltaZaman = GetFrameTime();

            // MÜZİK GÜNCELLEME
            if (IsAudioStreamValid(muzikler[mevcutMod][mevcutMuzikIndeksi].stream)) {
                UpdateMusicStream(muzikler[mevcutMod][mevcutMuzikIndeksi]);
            }

            // ZAMANLAYICI VE MOD GÜNCELLEMELERİ
            if (efektSayaci > 0 && (efektSayaci -= deltaZaman) <= 0) {
                StopMusicStream(muzikler[mevcutMod][mevcutMuzikIndeksi]);
                mevcutMod = NORMAL_MOD;
                mevcutMuzikIndeksi = 0; // Normale dönünce indeksi sıfırla
                PlayMusicStream(muzikler[mevcutMod][mevcutMuzikIndeksi]);
            }

            if (skorCarpanSayaci > 0 && (skorCarpanSayaci -= deltaZaman) <= 0) skorCarpani = 1;
            if (ekranTemizlemeSayaci > 0) ekranTemizlemeSayaci -= deltaZaman;
            if (kutuAlmaBeklemesi > 0) kutuAlmaBeklemesi -= deltaZaman;

            // Moda göre hız ve arka plan
            kaydirmaHizi = HIZ_MODU[mevcutMod];
            // Arka plan kayması
            Texture2D aktifArkaPlan = arkaPlanlar[mevcutMod];
            float bgOlcek = (float)ekranYuksekligi / aktifArkaPlan.height;
            arkaPlanKaymasi -= kaydirmaHizi * 0.5f * deltaZaman;
            if (arkaPlanKaymasi <= -(aktifArkaPlan.width * bgOlcek)) arkaPlanKaymasi = 0;

            // MARTI FİZİK
            if (IsKeyPressed(KEY_SPACE)) marti.hiz.y = ZIPLAMA_MODU[mevcutMod];
            marti.hiz.y += YERCEKIMI_MODU[mevcutMod] * deltaZaman;
            marti.pozisyon.y += marti.hiz.y * deltaZaman;

            // SINIRLAR
            if (marti.pozisyon.y - marti.yaricap < 0) {
                marti.pozisyon.y = marti.yaricap; marti.hiz.y = 0;
                marti.can--; PlaySound(efxHasar);
                if (marti.can <= 0) { oyunBitti = true; PlaySound(efxOyunBitti); }
            }
            if (marti.pozisyon.y + marti.yaricap >= ekranYuksekligi) { oyunBitti = true; PlaySound(efxOyunBitti); }

            // DÜŞMANLAR
            for (int i = 0; i < MAX_DUSMAN; i++) {
                if (!dusmanlar[i].aktif) {
                    if (GetRandomValue(0, 1000) < DUSMAN_IHTIMALI[mevcutMod]) {
                        dusmanlar[i].aktif = true; dusmanlar[i].doku = dokuKartal;
                        dusmanlar[i].alan = (Rectangle){ekranGenisligi + 50, GetRandomValue(50, ekranYuksekligi-50),
                                                      dokuKartal.width * (40.0f/dokuKartal.height), 40.0f};
                    }
                } else {
                    dusmanlar[i].alan.x -= kaydirmaHizi * deltaZaman;
                    if (CheckCollisionCircleRec(marti.pozisyon, marti.yaricap, dusmanlar[i].alan)) {
                        marti.can--; PlaySound(efxHasar); dusmanlar[i].aktif = false;
                        if (marti.can <= 0) { oyunBitti = true; PlaySound(efxOyunBitti); }
                    }
                    if (dusmanlar[i].alan.x < -50) dusmanlar[i].aktif = false;
                }
            }

            // SİMİTLER
            for (int i = 0; i < MAX_MATERYAL; i++) {
                if (!simitler[i].aktif) {
                    if (GetRandomValue(0, 1000) < SIMIT_IHTIMALI[mevcutMod]) {
                        simitler[i].aktif = true; simitler[i].doku = dokuSimit;
                        simitler[i].pozisyon = (Vector2){ekranGenisligi + 50, GetRandomValue(50, ekranYuksekligi-50)};
                        simitler[i].yaricap = 15; simitler[i].donusAcisi = 0;
                    }
                } else {
                    simitler[i].pozisyon.x -= kaydirmaHizi * deltaZaman; simitler[i].donusAcisi += 100 * deltaZaman;
                    if (CheckCollisionCircles(marti.pozisyon, marti.yaricap, simitler[i].pozisyon, simitler[i].yaricap)) {
                        marti.skor += 10 * skorCarpani; simitler[i].aktif = false; PlaySound(efxSimit);
                    }
                    if (simitler[i].pozisyon.x < -50) simitler[i].aktif = false;
                }
            }

            // GİZEMLİ KUTULAR
            for (int i = 0; i < MAX_KUTU; i++) {
                if (!kutular[i].aktif && mevcutMod == NORMAL_MOD) {
                    if (GetRandomValue(0, 1000) < 5) {
                        kutular[i].aktif = true; kutular[i].doku = dokuKutu;
                        kutular[i].alan = (Rectangle){ekranGenisligi+50, GetRandomValue(100, ekranYuksekligi-100),
                                                    dokuKutu.width*(30.0f/dokuKutu.height), 30.0f};
                    }
                } else if (kutular[i].aktif) {
                    kutular[i].alan.x -= kaydirmaHizi * deltaZaman;
                    if (kutuAlmaBeklemesi <= 0 && CheckCollisionCircleRec(marti.pozisyon, marti.yaricap, kutular[i].alan)) {
                        kutular[i].aktif = false; kutuAlmaBeklemesi = 1.5f;
                        int tip = GetRandomValue(1, 6);

                        if (tip == 1) {
                            for(int k=0; k<MAX_DUSMAN; k++) dusmanlar[k].aktif = false;
                            ekranTemizlemeSayaci = 2.0f;
                        } else if (tip == 2) {
                            skorCarpani = 2; skorCarpanSayaci = 10.0f;
                        } else {
                            StopMusicStream(muzikler[mevcutMod][mevcutMuzikIndeksi]);
                            mevcutMod = (GetRandomValue(0, 1) == 0) ? SEYTANI_MOD : ILAHI_MOD;
                            mevcutMuzikIndeksi = GetRandomValue(0, 2);

                            PlayMusicStream(muzikler[mevcutMod][mevcutMuzikIndeksi]);
                            SetMusicVolume(muzikler[mevcutMod][mevcutMuzikIndeksi], 1.0f);
                            for(int k=0; k<MAX_DUSMAN; k++) dusmanlar[k].aktif = false;
                            efektSayaci = 20.0f;
                        }
                    }
                    if (kutular[i].alan.x < -50) kutular[i].aktif = false;
                }
            }
        }
        else if (oyunBitti) {
            if (!skorKaydedildi) {
                SiralaVeSkorEkle(OyuncuAdi, marti.skor);
                skorKaydedildi = true;
            }
            if (IsKeyPressed(KEY_R)) {
                StopMusicStream(muzikler[mevcutMod][mevcutMuzikIndeksi]);
                OyunuSifirla(&marti, dusmanlar, simitler, kutular, &kaydirmaHizi, &kutuAlmaBeklemesi);
                oyunBitti = false; mevcutMod = NORMAL_MOD; mevcutMuzikIndeksi = 0; skorKaydedildi = false;
                isimGirildi = false; IsimHarfSayisi = 0; memset(OyuncuAdi, 0, 9); // İsim tekrar sorulsun
                PlayMusicStream(muzikler[0][0]);
            }
        }

        // ÇİZİMLER
        BeginDrawing();
            ClearBackground(RAYWHITE);

            Texture2D aktifArkaPlan = arkaPlanlar[mevcutMod];
            float bgOlcek = (float)ekranYuksekligi / aktifArkaPlan.height;
            float olcekliGenislik = aktifArkaPlan.width * bgOlcek;
            DrawTexturePro(aktifArkaPlan, (Rectangle){0,0,aktifArkaPlan.width,aktifArkaPlan.height}, (Rectangle){arkaPlanKaymasi,0,olcekliGenislik,ekranYuksekligi}, (Vector2){0,0},0,WHITE);
            DrawTexturePro(aktifArkaPlan, (Rectangle){0,0,aktifArkaPlan.width,aktifArkaPlan.height}, (Rectangle){arkaPlanKaymasi+olcekliGenislik,0,olcekliGenislik,ekranYuksekligi}, (Vector2){0,0},0,WHITE);

            if (!oyunBitti) {
                float martiYukseklik = marti.yaricap * 2;
                DrawTexturePro(marti.doku, (Rectangle){0,0,marti.doku.width,marti.doku.height},
                              (Rectangle){marti.pozisyon.x, marti.pozisyon.y, martiYukseklik*(marti.doku.width/(float)marti.doku.height), martiYukseklik},
                              (Vector2){(martiYukseklik*(marti.doku.width/(float)marti.doku.height))/2, martiYukseklik/2}, 0, WHITE);

                for(int i=0; i<MAX_DUSMAN; i++) if(dusmanlar[i].aktif) DrawTexturePro(dusmanlar[i].doku, (Rectangle){0,0,dusmanlar[i].doku.width,dusmanlar[i].doku.height}, dusmanlar[i].alan, (Vector2){0,0}, 0, WHITE);
                for(int i=0; i<MAX_MATERYAL; i++) if(simitler[i].aktif) { float sH = simitler[i].yaricap*2; DrawTexturePro(simitler[i].doku, (Rectangle){0,0,simitler[i].doku.width,simitler[i].doku.height}, (Rectangle){simitler[i].pozisyon.x,simitler[i].pozisyon.y,sH,sH}, (Vector2){sH/2,sH/2}, simitler[i].donusAcisi, WHITE); }
                for(int i=0; i<MAX_KUTU; i++) if(kutular[i].aktif) DrawTexturePro(kutular[i].doku, (Rectangle){0,0,kutular[i].doku.width,kutular[i].doku.height}, kutular[i].alan, (Vector2){0,0}, 0, (kutuAlmaBeklemesi>0)?Fade(WHITE,0.5f):WHITE);

                DrawText(TextFormat("SKOR: %d", marti.skor), 10, 10, 20, WHITE);
                int gosterilenYuksekSkor = (marti.skor > enYuksekSkorlar[0].skor) ? marti.skor : enYuksekSkorlar[0].skor;
                DrawText(TextFormat("EN YUKSEK: %d (%s)", gosterilenYuksekSkor, (marti.skor > enYuksekSkorlar[0].skor) ? OyuncuAdi : enYuksekSkorlar[0].isim), ekranGenisligi - 300, 10, 20, BLUE);
                DrawText(TextFormat("CAN: %d", marti.can), 10, 40, 20, RED);
                if(skorCarpani>1) DrawText("2X PUAN!(10s)", 10, 70, 20, GOLD);
                if(mevcutMod==SEYTANI_MOD) DrawText("SEYTANI MOD(20s)", (ekranGenisligi-210)/2, 10, 30, RED);
                if(mevcutMod==ILAHI_MOD) DrawText("ILAHI MOD(20s)", (ekranGenisligi-190)/2, 10, 30, DARKGREEN);
                if(ekranTemizlemeSayaci>0) DrawText("TEMIZLENDI!", (ekranGenisligi-250)/2, 280, 30, LIME);
                if(duraklat) DrawText("DURAKLATILDI", 350, 200, 40, WHITE);
            } else {
                DrawText("OYUN BITTI", (ekranGenisligi-280)/2, 150, 40, RED);
                DrawText(TextFormat("Son Skor: %d", marti.skor), (ekranGenisligi-150)/2, 200, 20, MAROON);
                DrawText("SKOR TABLOSU", (ekranGenisligi-190)/2, 240, 20, LIME);
                for(int i=0; i<5; i++) {
                    DrawText(TextFormat("%d. %s - %d", i+1, enYuksekSkorlar[i].isim, enYuksekSkorlar[i].skor), (ekranGenisligi-150)/2, 270 + i*25, 20, MAROON);
                }
                DrawText("Tekrar oynamak için 'R' tusuna bas", (ekranGenisligi-350)/2, 450, 20, GREEN);
            }
        EndDrawing();
    }

    UnloadTexture(dokuMarti); UnloadTexture(dokuKartal); UnloadTexture(dokuSimit); UnloadTexture(dokuKutu);
    for(int i=0; i<3; i++) UnloadTexture(arkaPlanlar[i]);
    for(int i=0; i<3; i++) for(int j=0; j<3; j++) UnloadMusicStream(muzikler[i][j]);
    UnloadSound(efxSimit); UnloadSound(efxOyunBitti); UnloadSound(efxHasar);

    CloseAudioDevice();
    CloseWindow();
    return 0;
}