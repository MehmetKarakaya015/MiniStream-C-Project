# Derleyici ve bayraklar
CC = gcc
CFLAGS = -g -Wall -Wextra

# Kaynak dosyalar
SRC = src/ministream.c src/bellek_izci.c src/hash_map.c src/linked_list.c

# Hedefler
all: test_temel benchmark deney

test_temel: $(SRC) test/test_temel.c
	$(CC) $(CFLAGS) $(SRC) test/test_temel.c -o test_temel

benchmark: $(SRC) test/benchmark.c
	$(CC) $(CFLAGS) $(SRC) test/benchmark.c -o benchmark

deney: $(SRC) test/deney.c
	$(CC) $(CFLAGS) $(SRC) test/deney.c -o deney

# Temizlik
clean:
	rm -f test_temel benchmark deney