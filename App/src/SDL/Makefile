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

main_sdl: main_sdl.o draw_aux.o main_loop.o
	$(CC) -o main_sdl $(LDFLAGS) main_sdl.o draw_aux.o main_loop.o $(LIBS)

main_sdl.o: main_sdl.c
	$(CC) $(CFLAGS) -c main_sdl.c

draw_aux.o: draw_aux.c
	$(CC) $(CFLAGS) -c draw_aux.c

main_loop.o: main_loop.c
	$(CC) $(CFLAGS) -c main_loop.c

run: main_sdl
	./main_sdl

clean:
	rm -f main_sdl *.o