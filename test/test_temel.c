/* test/test_temel.c */
#include <stdio.h>
#include "../src/ministream.h"
#include "../src/bellek_izci.h"

int main() {
    int yuklenen_sayi = 0;
    printf("===== GÜN 1-2: CSV YÜKLEME VE BELLEK TESTİ =====\n");
    
    /* Sayacı sıfırla ve okumaya başla */
    izci_sifirla();
    
    /* data/sarkilar.csv dosyasından 1000 şarkı oku */
    Sarki* bas = csv_yukle("data/sarkilar.csv", 1000, &yuklenen_sayi);
    
   if (bas != NULL) {
        /* Yükleme sonrası durumu gör (Sızıntı olacak) */
        printf("\n--- Yükleme Sonrası ---\n");
        bellek_raporu_yazdir();
        
        /* Şarkıları temizle */
        liste_temizle_hepsi(bas);
        
        /* Temizlik sonrası durumu gör (Sızıntı 0 olmalı!) */
        printf("\n--- Temizlik Sonrası ---\n");
        bellek_raporu_yazdir();
    }
    
    return 0;
}