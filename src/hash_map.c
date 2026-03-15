#include <stdlib.h>
#include "hash_map.h"
#include "bellek_izci.h"
#include "linked_list.h"

/* Hash fonksiyonu: Şarkının ID'sini tablo boyutuna bölüp kalanı alır */
int hash_fonk(int id) {
    return id % TABLO_BOYUTU;
}

/* 1. Hash Map Oluştur */
HashMap* hashmap_olustur(void) {
    HashMap* map = (HashMap*)izlenen_malloc(sizeof(HashMap));
    if (map != NULL) {
        for (int i = 0; i < TABLO_BOYUTU; i++) {
            map->kovalar[i] = NULL;
        }
    }
    return map;
}

/* 2. Hash Map'e Şarkı Ekle (Chaining yöntemi ile çakışmaları çözer) */
void hashmap_ekle(HashMap* map, Sarki* sarki) {
    if (map == NULL || sarki == NULL) return;
    
    int idx = hash_fonk(sarki->id);
    sarki->sonraki = map->kovalar[idx]; /* Mevcut başı, yeninin sonrasına tak */
    map->kovalar[idx] = sarki;          /* Yeni şarkıyı kovanın başına koy */
}

/* 3. Hash Map'te Arama Yap - O(1) */
Sarki* sarki_ara_map(HashMap* map, int id) {
    if (map == NULL) return NULL;
    
    int idx = hash_fonk(id);
    return sarki_ara_liste(map->kovalar[idx], id); /* O kova içindeki zincirde ara */
}

/* 4. Hash Map Temizle (RAM'i iade et) */
void hashmap_temizle(HashMap* map) {
    if (map == NULL) return;
    
    for (int i = 0; i < TABLO_BOYUTU; i++) {
        Sarki* curr = map->kovalar[i];
        while (curr) {
            Sarki* sonraki = curr->sonraki;
            izlened_free(curr, sizeof(Sarki));
            curr = sonraki;
        }
    }
    izlened_free(map, sizeof(HashMap));
}