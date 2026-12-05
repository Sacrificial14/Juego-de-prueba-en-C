CC = gcc
CFLAGS = -Wall -Wextra -O2 $(shell pkg-config --cflags raylib)
LDFLAGS = $(shell pkg-config --libs raylib) -lm

juego: main.c
	$(CC) main.c -o juego $(CFLAGS) $(LDFLAGS)

run: juego
	./juego