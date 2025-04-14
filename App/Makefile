TARGET = main
SRCS = $(wildcard src/*.c)
SRCS_test = $(wildcard tests/*.c)
OBJS = $(patsubst %.c, obj/%.o, $(SRCS))
OBJS_test = $(patsubst %.c, obj/%.o, $(SRCS_test))
OBJS_test += $(OBJS)
BINARY = bin/$(TARGET)
VPATH = src:.
OBJ_test = $(filter-out main.o, $(OBJ))
SRCS_without_main = $(filter-out src/main.c, $(SRCS))
OBJS_without_main = $(patsubst %.c, obj/%.o, $(SRCS_without_main))
OBJS_test = $(OBJS_without_main) $(patsubst %.c, obj/%.o, $(SRCS_test))

# Compilation
CC = clang
CFLAGS = -std=gnu11 -Wall -fno-omit-frame-pointer -pedantic -O3 -D_XOPEN_SOURCE_EXTENDED -I/usr/local/include/ncursesw
LDFLAGS = -lm -v -I/usr/local/include/ncursesw -L/usr/local/lib -lncursesw
# LDFLAGS = -lm -lncurses 

# Libs
# CFLAGS += $(shell pkg-config --cflags sdl2)
# LDFLAGS += $(shell pkg-config --libs sdl2)
# CFLAGS += $(shell pkg-config --cflags SDL2_image)
# LDFLAGS += $(shell pkg-config --libs SDL2_image)
# CFLAGS += $(shell pkg-config --cflags SDL2_ttf)
# LDFLAGS += $(shell pkg-config --libs SDL2_ttf)
# CFLAGS += $(shell pkg-config --cflags SDL2_mixer)
# LDFLAGS += $(shell pkg-config --libs SDL2_mixer)


all: $(BINARY)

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

.PHONY: all clean

run: $(BINARY)
	./$(BINARY)

valgrind: $(BINARY)
	valgrind --verbose --leak-check=full --show-leak-kinds=all --track-origins=yes ./$(BINARY)

test: $(OBJS_test)
	@mkdir -p bin
	$(CC) $^ $(LDFLAGS) -o bin/test

run_test: test
	./bin/test
