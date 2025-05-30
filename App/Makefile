TARGET = main
SRCS = $(wildcard src/*.c)
SRCS_test = $(wildcard tests/*.c)
OBJS = $(patsubst %.c, obj/%.o, $(SRCS))
OBJS_test = $(patsubst %.c, obj/%.o, $(SRCS_test))
OBJS_test += $(OBJS)
BINARY = bin/$(TARGET)
VPATH = src:.
OBJ_test = $(filter-out main.o, $(OBJS))
SRCS_without_main = $(filter-out src/main.c, $(SRCS))
OBJS_without_main = $(patsubst %.c, obj/%.o, $(SRCS_without_main))
OBJS_test = $(OBJS_without_main) $(patsubst %.c, obj/%.o, $(SRCS_test))

# Compilation
CC = clang
CFLAGS = -std=gnu11 -Wall -fno-omit-frame-pointer -pedantic -gdwarf-4 -D_XOPEN_SOURCE_EXTENDED -I/usr/local/include/ncursesw # compilation sans optimisation (pour valgrind)
# CFLAGS = -std=gnu11 -Wall -fno-omit-frame-pointer -pedantic -O3 -D_XOPEN_SOURCE_EXTENDED -I/usr/local/include/ncursesw # compilation avec optimisation
LDFLAGS = -lm -v -I/usr/local/include/ncursesw -L/usr/local/lib -lncursesw
# LDFLAGS = -lm -lncurses 

# Libs
CFLAGS += $(shell pkg-config --cflags sdl2)
LDFLAGS += $(shell pkg-config --libs sdl2)
CFLAGS += $(shell pkg-config --cflags SDL2_image)
LDFLAGS += $(shell pkg-config --libs SDL2_image)
CFLAGS += $(shell pkg-config --cflags SDL2_ttf)
LDFLAGS += $(shell pkg-config --libs SDL2_ttf)
CFLAGS += $(shell pkg-config --cflags SDL2_mixer)
LDFLAGS += $(shell pkg-config --libs SDL2_mixer)


all: $(BINARY) copy_assets

$(BINARY): $(OBJS)
	@mkdir -p $(dir $@)
	$(CC) $^ $(LDFLAGS) -o $@

obj/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(BINARY)
	rm -f $(OBJS_test) $(BINARY)
	rm -f bin/test
	rm -rf bin/fonts bin/images bin/sounds
	rm -rf bin/*.txt

.PHONY: all clean

run: $(BINARY) copy_assets
	./$(BINARY)

valgrind: $(BINARY)
	valgrind --verbose --leak-check=full --show-leak-kinds=all --track-origins=yes ./$(BINARY)

test: $(OBJS_test)
	@mkdir -p bin
	$(CC) $^ $(LDFLAGS) -o bin/test

run_test: test
	./bin/test

# Recopier les ressources dans le dossier bin pour que l'exécutable puisse les trouver
copy_assets:
	@mkdir -p bin/fonts bin/images bin/sounds
	cp -r ressources/fonts/* bin/fonts/
	cp -r ressources/images/* bin/images/
	cp -r ressources/sounds/* bin/sounds/
	touch bin/save.txt
