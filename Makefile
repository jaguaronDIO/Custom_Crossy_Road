TARGET = main
SRCS = $(wildcard src/*.c)
SRCS_test = $(wildcard tests/*.c)
OBJS = $(patsubst %.c, obj/%.o, $(SRCS))
OBJS_test = $(patsubst %.c, obj/%.o, $(SRCS_test))
BINARY = bin/$(TARGET)

# Compilation
CC = clang
CFLAGS = -std=gnu11 -Wall -pedantic -O3 -D_XOPEN_SOURCE_EXTENDED
LDFLAGS = -lm -lncursesw

# Libs
# CFLAGS += $(shell pkg-config --cflags sdl2)
# LDFLAGS += $(shell pkg-config --libs sdl2)
# CFLAGS += $(shell pkg-config --cflags SDL2_image)
# LDFLAGS += $(shell pkg-config --libs SDL2_image)
# CFLAGS += $(shell pkg-config --cflags SDL2_ttf)
# LDFLAGS += $(shell pkg-config --libs SDL2_ttf)
# CFLAGS += $(shell pkg-config --cflags SDL2_mixer)
# LDFLAGS += $(shell pkg-config --libs SDL2_mixer)

# Source directories
VPATH = src:.

all: $(BINARY)

$(BINARY): $(OBJS)
	@mkdir -p $(dir $@)
	$(CC) $^ $(LDFLAGS) -o $@

obj/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(BINARY)

.PHONY: all clean

run: $(BINARY)
	./$(BINARY)

valgrind: $(BINARY)
	valgrind --verbose --leak-check=full --show-leak-kinds=all --track-origins=yes ./$(BINARY)

test: $(OBJS_test)
	$(CC) $^ $(LDFLAGS) -o $@

run_test: test
	./test
