/* src/ministream.c */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ministream.h"
#include "bellek_izci.h"

/* * 1. Şarkı Oluşturma Fonksiyonu
 * Heap'te (RAM'de) yeni bir şarkı için yer ayırır.
 */
Sarki* sarki_olustur(int id, const char* baslik, const char* sanatci, const char* album, int sure) {
    /* DİKKAT: malloc yerine kendi izleyicimizi kullanıyoruz! */
    Sarki* yeni_sarki = (Sarki*)izlenen_malloc(sizeof(Sarki));
    
    if (yeni_sarki != NULL) {
        yeni_sarki->id = id;
        strncpy(yeni_sarki->baslik, baslik, 99);
        strncpy(yeni_sarki->sanatci, sanatci, 99);
        strncpy(yeni_sarki->album, album, 99);
        yeni_sarki->sure_sn = sure;
        yeni_sarki->yil = 0; /* Parametre olarak gelmediği için şimdilik 0 veriyoruz */
        
        yeni_sarki->ref_sayisi = 0; /* Başlangıçta hiçbir listede değil */
        yeni_sarki->sonraki = NULL;
    }
    return yeni_sarki;
}

/* * 2. Çalma Listesi Oluşturma Fonksiyonu
 * Heap'te yeni bir liste ve şarkıların adreslerini tutacak bir dizi oluşturur.
 */
CalmaListesi* liste_olustur(int id, const char* isim) {
    /* Önce listenin kendisi için yer ayırıyoruz */
    CalmaListesi* yeni_liste = (CalmaListesi*)izlenen_malloc(sizeof(CalmaListesi));
    
    if (yeni_liste != NULL) {
        yeni_liste->id = id;
        strncpy(yeni_liste->isim, isim, 49);
        yeni_liste->sarki_sayisi = 0;
        yeni_liste->kapasite = 10; /* Başlangıç kapasitesi 10 olarak istendi */
        
        /* Şimdi şarkıların POINTER'larını (adreslerini) tutacak dizi için yer ayırıyoruz */
        /* DİKKAT: sizeof(Sarki) değil, sizeof(Sarki*) kullanıyoruz çünkü sadece adres tutacak! */
        yeni_liste->sarkilar = (Sarki**)izlenen_malloc(yeni_liste->kapasite * sizeof(Sarki*));
    }
    return yeni_liste;
}
/* * 3. Şarkı Silme Fonksiyonu
 * Şarkıyı RAM'den tamamen siler.
 * Güvenlik önlemi: Eğer şarkı hala bir listedeyse silmeyi reddeder!
 */
int sarki_sil(Sarki* sarki) {
    if (sarki == NULL) return -1;
    
    if (sarki->ref_sayisi > 0) {
        printf("UYARI: '%s' hala %d listede kullaniliyor!\n", sarki->baslik, sarki->ref_sayisi);
        return -1; /* Silme reddedildi */
    }
    
    /* Gerçekten siliyoruz */
    izlened_free(sarki, sizeof(Sarki));
    return 0;
}

/* * 4. Liste Temizleme Fonksiyonu */
void liste_temizle(CalmaListesi* liste) {
    if (liste == NULL) return;
    
    for (int i = 0; i < liste->sarki_sayisi; i++) {
        Sarki* s = liste->sarkilar[i];
        if (s != NULL) {
            s->ref_sayisi--;
            if (s->ref_sayisi == 0) {
                sarki_sil(s);
            }
        }
    }
    
    /* DİKKAT: realloc ile büyüse de, izlenen_malloc ile aldığımız orijinal 10'u siliyoruz */
    izlened_free(liste->sarkilar, 10 * sizeof(Sarki*));
    izlened_free(liste, sizeof(CalmaListesi));
}
/* * Yardımcı Fonksiyon: CSV satırından belirli bir alanı çıkarır.
 * Virgülleri ve tırnak işaretlerini doğru ayıklar.
 */
static void csv_alan_oku(const char* satir, int alan_no, char* hedef, int max_uzunluk) {
    int alan = 0;
    int i = 0;
    int tirnak_icinde = 0;

    /* İstenen alan numarasına kadar ilerle */
    while (alan < alan_no && satir[i] != '\0') {
        if (satir[i] == '"') tirnak_icinde = !tirnak_icinde;
        else if (satir[i] == ',' && !tirnak_icinde) alan++;
        i++;
    }

    /* Alanı oku */
    int j = 0;
    tirnak_icinde = 0;
    while (satir[i] != '\0' && j < max_uzunluk - 1) {
        if (satir[i] == '"') { 
            tirnak_icinde = !tirnak_icinde; 
            i++; 
            continue; 
        }
        if (satir[i] == ',' && !tirnak_icinde) break;
        hedef[j++] = satir[i++];
    }
    hedef[j] = '\0';
}

/* * 5. CSV Yükleme Fonksiyonu
 * Verilen yoldaki CSV dosyasını okur ve limit kadar şarkıyı RAM'e yükler.
 */
Sarki* csv_yukle(const char* dosya_yolu, int limit, int* toplam) {
    FILE* f = fopen(dosya_yolu, "r");
    if (!f) {
        printf("HATA: %s acilamadi!\n", dosya_yolu);
        return NULL;
    }

    char satir[2048]; /* Kaggle CSV satırları uzun olabilir */
    fgets(satir, sizeof(satir), f); /* İlk satır başlık olduğu için atlıyoruz */

    Sarki* bas = NULL;
    *toplam = 0;

    /* Dosya bitene kadar veya limite ulaşana kadar satır satır oku */
    while (fgets(satir, sizeof(satir), f) && *toplam < limit) {
        Sarki* s = (Sarki*)izlenen_malloc(sizeof(Sarki));
        if (!s) break;

        s->id = *toplam;
        s->ref_sayisi = 0;
        s->sonraki = bas; /* Yeni şarkıyı listenin en başına ekliyoruz */

        /* Kaggle CSV kolon sırası: 1:name, 2:album, 4:artists, 20:duration_ms, 22:year */
        csv_alan_oku(satir, 1, s->baslik, 100);
        csv_alan_oku(satir, 2, s->album, 100);
        csv_alan_oku(satir, 4, s->sanatci, 100);

        char gecici[32];
        csv_alan_oku(satir, 20, gecici, 32);
        s->sure_sn = atoi(gecici) / 1000; /* Milisaniyeyi saniyeye çeviriyoruz */

        csv_alan_oku(satir, 22, gecici, 32);
        s->yil = atoi(gecici);

        bas = s;
        (*toplam)++;
    }
    
    fclose(f);
    printf("%d sarki yuklendi: %s\n", *toplam, dosya_yolu);
    return bas;
}
/* * RAM'deki tüm bağlı listeyi (şarkı havuzunu) temizler */
void liste_temizle_hepsi(Sarki* bas) {
    Sarki* curr = bas;
    while (curr != NULL) {
        Sarki* sonraki = curr->sonraki; /* Sonraki adresi kaybetmemek için yedekle */
        izlened_free(curr, sizeof(Sarki)); /* O anki şarkıyı RAM'den sil */
        curr = sonraki; /* Bir sonrakine geç */
    }
}
/* * 5. Listeye Şarkı Ekleme
 * Şarkının sadece POINTER'ını listeye ekler ve şarkının referans sayısını artırır.
 */
int liste_sarki_ekle(CalmaListesi* liste, Sarki* sarki) {
    if (liste == NULL || sarki == NULL) return -1;

    /* Eğer liste dolduysa, kapasiteyi 2 katına çıkar (realloc) */
    if (liste->sarki_sayisi >= liste->kapasite) {
        liste->kapasite *= 2;
        
        /* DİKKAT: realloc bellek izleyici tarafından sayılmaz, bu beklenen bir durumdur.
           Çünkü biz asıl tasarrufu Sarki kopyalamayarak yapacağız. */
        liste->sarkilar = realloc(liste->sarkilar, liste->kapasite * sizeof(Sarki*));
        
        if (!liste->sarkilar) return -1;
    }

    /* Şarkının adresini listeye ekle */
    liste->sarkilar[liste->sarki_sayisi++] = sarki;
    
    /* Şarkının "kullanılıyor" sayacını artır (ÇOK ÖNEMLİ) */
    sarki->ref_sayisi++;
    
    return 0;
}

/* * 6. Listeden Şarkı Çıkarma
 * Şarkıyı listeden çıkarır ve referans sayısını azaltır.
 */
void liste_sarki_cikar(CalmaListesi* liste, int idx) {
    if (liste == NULL || idx < 0 || idx >= liste->sarki_sayisi) return;

    /* Önce çıkardığımız şarkının referans sayısını azalt (ÇOK ÖNEMLİ) */
    liste->sarkilar[idx]->ref_sayisi--;

    /* Dizideki boşluğu doldurmak için son elemanı silinen yere taşı */
    liste->sarkilar[idx] = liste->sarkilar[--liste->sarki_sayisi];
}
