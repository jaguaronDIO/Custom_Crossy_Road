# Compilation
CC = clang
CFLAGS = -std=gnu11 -Wall -pedantic -O3

# Debug
CFLAGS  += -g
CFLAGS  += -fsanitize=address -fno-omit-frame-pointer
LDFLAGS += -fsanitize=address

# Libraries
LIBS = -lSDL2 -lSDL2_image -lSDL2_ttf -lSDL2_mixer
CC = clang

main_sdl: main_sdl.c
	$(CC) $(CFLAGS) -g -o main_sdl main_sdl.c $(LIBS)

run: main_sdl
	./main_sdl

clean:
	rm -f main_sdl *.o