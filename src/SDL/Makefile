CFLAGS = -std=c99 -Wall -Wextra -pedantic -fsanitize=address
LDFLAGS = -fsanitize=address
LIBS = -lSDL2 -lSDL2_image -lSDL2_ttf -lSDL2_mixer
CC = clang

main_sdl: main_sdl.c
	$(CC) $(CFLAGS) -g -o main_sdl main_sdl.c $(LIBS)

run: main_sdl
	./main_sdl

clean:
	rm -f main_sdl *.o