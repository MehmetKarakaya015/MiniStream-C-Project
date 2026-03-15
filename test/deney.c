/* test/deney.c */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "../src/ministream.h"
#include "../src/bellek_izci.h"

/* --- 1. KOPYA MODELİ --- */
void kopya_modeli_test(int n_sarki, int n_liste, int sarki_per_liste) {
    Sarki** havuz = (Sarki**)izlenen_malloc(n_sarki * sizeof(Sarki*));
    for (int i = 0; i < n_sarki; i++) {
        havuz[i] = sarki_olustur(i, "Sarki", "Sanatci", "Album", 180);
    }

    CalmaListesi** listeler = (CalmaListesi**)izlenen_malloc(n_liste * sizeof(CalmaListesi*));
    for (int i = 0; i < n_liste; i++) {
        listeler[i] = liste_olustur(i, "Kopya Liste");
        for (int j = 0; j < sarki_per_liste; j++) {
            Sarki* orijinal = havuz[rand() % n_sarki];
            Sarki* kopya = (Sarki*)izlenen_malloc(sizeof(Sarki));
            memcpy(kopya, orijinal, sizeof(Sarki));
            kopya->ref_sayisi = 0;
            kopya->sonraki = NULL;
            liste_sarki_ekle(listeler[i], kopya);
        }
    }

    for (int i = 0; i < n_liste; i++) {
        for(int j = 0; j < listeler[i]->sarki_sayisi; j++) {
            izlened_free(listeler[i]->sarkilar[j], sizeof(Sarki));
        }
        izlened_free(listeler[i]->sarkilar, 10 * sizeof(Sarki*));
        izlened_free(listeler[i], sizeof(CalmaListesi));
    }
    izlened_free(listeler, n_liste * sizeof(CalmaListesi*));
    for (int i = 0; i < n_sarki; i++) izlened_free(havuz[i], sizeof(Sarki));
    izlened_free(havuz, n_sarki * sizeof(Sarki*));
}

/* --- 2. POINTER MODELİ --- */
void pointer_modeli_test(int n_sarki, int n_liste, int sarki_per_liste) {
    Sarki** havuz = (Sarki**)izlenen_malloc(n_sarki * sizeof(Sarki*));
    for (int i = 0; i < n_sarki; i++) {
        havuz[i] = sarki_olustur(i, "Sarki", "Sanatci", "Album", 180);
        
        /* ÇÖZÜM (GİZLİ KAHRAMAN): Kütüphanedeki şarkıya "+1" referans veriyoruz ki
           listeler temizlenirken şarkıları yanlışlıkla RAM'den komple uçurmasın! */
        havuz[i]->ref_sayisi = 1;
    }

    CalmaListesi** listeler = (CalmaListesi**)izlenen_malloc(n_liste * sizeof(CalmaListesi*));
    for (int i = 0; i < n_liste; i++) {
        listeler[i] = liste_olustur(i, "Pointer Liste");
        for (int j = 0; j < sarki_per_liste; j++) {
            liste_sarki_ekle(listeler[i], havuz[rand() % n_sarki]);
        }
    }

    for (int i = 0; i < n_liste; i++) {
        liste_temizle(listeler[i]); 
    }
    izlened_free(listeler, n_liste * sizeof(CalmaListesi*));
    
    for (int i = 0; i < n_sarki; i++) {
        havuz[i]->ref_sayisi--; /* Kütüphane referansını kaldır */
        if (havuz[i]->ref_sayisi == 0) sarki_sil(havuz[i]); /* Şimdi güvenle silinebilir */
    }
    izlened_free(havuz, n_sarki * sizeof(Sarki*));
}

double ms_olc_deney(struct timespec t1, struct timespec t2) {
    return (t2.tv_sec - t1.tv_sec) * 1000.0 + (t2.tv_nsec - t1.tv_nsec) / 1e6;
}

int main() {
    int N_SARKI = 10000;
    int N_LISTE = 5000;
    int SARKI_PER_LISTE = 50;
    struct timespec t1, t2;

    printf("\n=== KOPYA MODELİ (Rakipler) ===\n");
    izci_sifirla();
    clock_gettime(CLOCK_MONOTONIC, &t1);
    kopya_modeli_test(N_SARKI, N_LISTE, SARKI_PER_LISTE);
    clock_gettime(CLOCK_MONOTONIC, &t2);
    bellek_raporu_yazdir();
    printf("Süre: %.3f ms\n", ms_olc_deney(t1, t2));

    printf("\n=== POINTER MODELİ (Biz) ===\n");
    izci_sifirla();
    clock_gettime(CLOCK_MONOTONIC, &t1);
    pointer_modeli_test(N_SARKI, N_LISTE, SARKI_PER_LISTE);
    clock_gettime(CLOCK_MONOTONIC, &t2);
    bellek_raporu_yazdir();
    printf("Süre: %.3f ms\n\n", ms_olc_deney(t1, t2));

    return 0;
}