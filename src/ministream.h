/* src/ministream.h */
#ifndef MINISTREAM_H
#define MINISTREAM_H
#include <stdlib.h>

/* Şarkı Struct'ı */
typedef struct Sarki {
    int id;
    char baslik[100];
    char sanatci[100];
    char album[100];
    int sure_sn;
    int yil;
    int ref_sayisi;          /* Hangi şarkının kaç listede olduğunu takip edeceğiz */
    struct Sarki* sonraki;   /* Linked list ve Hash map çakışmaları için */
} Sarki;

/* Çalma Listesi Struct'ı */
typedef struct {
    int id;
    char isim[50];
    Sarki** sarkilar;        /* DİKKAT: Çift yıldız! Heap'teki pointer dizisi */
    int sarki_sayisi;
    int kapasite;
} CalmaListesi;

/* Kullanıcı Struct'ı */
typedef struct {
    int id;
    char isim[50];
    CalmaListesi** listeler;
    int liste_sayisi;
} Kullanici;
Sarki* csv_yukle(const char* dosya_yolu, int limit, int* toplam);
void liste_temizle_hepsi(Sarki* bas);
/* ministream.c içindeki temel fonksiyonlar */
Sarki* sarki_olustur(int id, const char* baslik, const char* sanatci, const char* album, int sure);
CalmaListesi* liste_olustur(int id, const char* isim);
int sarki_sil(Sarki* sarki);
void liste_temizle(CalmaListesi* liste);
int liste_sarki_ekle(CalmaListesi* liste, Sarki* sarki);
void liste_sarki_cikar(CalmaListesi* liste, int idx);
#endif