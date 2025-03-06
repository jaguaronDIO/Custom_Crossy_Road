CFLAGS = -std=c99 -Wall -Wextra -pedantic -g3 -fsanitize=address
LDFLAGS = -fsanitize=address
LIBS =
CC = clang

main: main.o base_func.o
	$(CC) -o main $(LDFLAGS) main.o base_func.o $(LIBS)

main.o : main.c base_func.h
	$(CC) -c main.c $(CFLAGS)

base_func.o : base_func.c base_func.h
	$(CC) -c base_func.c $(CFLAGS) 
run: main
	./main

clean:
	rm -f main *.o