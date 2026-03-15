# server.py
import ctypes
import json
import os

print("--- C ve Python Entegrasyonu Başlıyor ---")

# 1. C Struct'ının Python Karşılığını Tanımla
# 1. C Struct'ının Python Karşılığını Tanımla (DÜZELTİLDİ)
class Sarki(ctypes.Structure):
    pass

Sarki._fields_ = [
    ("id", ctypes.c_int),
    ("baslik", ctypes.c_char * 100),   # c_char_p (pointer) yerine sabit dizi
    ("sanatci", ctypes.c_char * 100),  # c_char_p (pointer) yerine sabit dizi
    ("album", ctypes.c_char * 100),    # c_char_p (pointer) yerine sabit dizi
    ("sure", ctypes.c_int),
    ("ref_sayisi", ctypes.c_int),
    ("sonraki", ctypes.POINTER(Sarki))
]

# 2. .so Dosyasını Yükle (Az önce derlediğimiz C motoru)
so_yolu = os.path.join(os.path.dirname(__file__), "ministream.so")
c_lib = ctypes.CDLL(so_yolu)

# C Fonksiyonlarının dönüş tiplerini belirt
c_lib.hashmap_olustur.restype = ctypes.c_void_p
c_lib.sarki_olustur.restype = ctypes.POINTER(Sarki)
c_lib.hashmap_ekle.argtypes = [ctypes.c_void_p, ctypes.POINTER(Sarki)]
c_lib.sarki_ara_map.argtypes = [ctypes.c_void_p, ctypes.c_int]
c_lib.sarki_ara_map.restype = ctypes.POINTER(Sarki)

# 3. Python üzerinden C motorunu kullanarak veri oluştur
print("C kütüphanesi yüklendi! Hash Map oluşturuluyor...")
map_ptr = c_lib.hashmap_olustur()

# C motoru ile şarkı ekle
sarki1 = c_lib.sarki_olustur(101, b"Bohemian Rhapsody", b"Queen", b"A Night at the Opera", 354)
c_lib.hashmap_ekle(map_ptr, sarki1)

sarki2 = c_lib.sarki_olustur(404, b"Python vs C", b"Yazilimcilar", b"Backend Geceleri", 200)
c_lib.hashmap_ekle(map_ptr, sarki2)

# 4. Arama Yap ve JSON'a Çevir (Frontend'e göndermeye hazır)
aranan_id = 404
print(f"ID {aranan_id} Hash Map'te C hizinda araniyor...")
bulunan = c_lib.sarki_ara_map(map_ptr, aranan_id)

if bulunan:
    # C'den gelen veriyi Python Sözlüğüne çevir
    sarki_dict = {
        "id": bulunan.contents.id,
        "baslik": bulunan.contents.baslik.decode('utf-8'),
        "sanatci": bulunan.contents.sanatci.decode('utf-8'),
        "album": bulunan.contents.album.decode('utf-8'),
        "sure": bulunan.contents.sure
    }
    print("\n[BULUNDU] Web API için JSON Çıktısı:")
    print(json.dumps(sarki_dict, indent=4, ensure_ascii=False))
else:
    print("\n[HATA] Şarkı bulunamadı!")