CC ?= cc
CFLAGS ?= -std=gnu11 -Wall -O2
.PHONY: all clean
all: build/esh build/life build/fat32

build:
	mkdir -p $@
build/esh: Lab1-Shell/esh.c | build
	$(CC) $(CFLAGS) $< -o $@
build/life: $(wildcard Lab4-Parallel-Game-of-Life/*.c) | build
	$(CC) $(CFLAGS) $^ -pthread -o $@
build/fat32: $(wildcard Lab5-FAT32/*.c) | build
	$(CC) $(CFLAGS) $^ -o $@
clean:
	$(RM) build/esh build/life build/fat32
