CFLAGS = -std=c99 -Wall -Wextra -pedantic -g3 -fsanitize=address -D_XOPEN_SOURCE_EXTENDED
LDFLAGS = -fsanitize=address
LIBS = -lncursesw
CC = clang

main: main.o create_print.o update.o generate.o array.o
	$(CC) -o main $(LDFLAGS) main.o create_print.o update.o generate.o array.o $(LIBS)

main.o: main.c create_print.h update.h generate.h array.h
	$(CC) -c main.c $(CFLAGS)

create_print.o: create_print.c create_print.h
	$(CC) -c create_print.c $(CFLAGS) 

update.o: update.c update.h
	$(CC) -c update.c $(CFLAGS) 

generate.o: generate.c generate.h
	$(CC) -c generate.c $(CFLAGS) 

array.o: array.c array.h
	$(CC) -c array.c $(CFLAGS) 

run: main
	./main

test: test_array test_generate test_update test_create_print
	./test_array
	./test_generate
	./test_update
	./test_create_print

test_array: test_array.o array.o
	$(CC) -o test_array $(LDFLAGS) test_array.o array.o $(LIBS)

test_array.o: test_array.c array.h
	$(CC) -c test_array.c $(CFLAGS)

test_generate: test_generate.o generate.o array.o
	$(CC) -o test_generate $(LDFLAGS) test_generate.o generate.o array.o $(LIBS)

test_generate.o: test_generate.c generate.h array.h
	$(CC) -c test_generate.c $(CFLAGS)

test_update: test_update.o update.o array.o
	$(CC) -o test_update $(LDFLAGS) test_update.o update.o array.o $(LIBS)

test_update.o: test_update.c update.h array.h
	$(CC) -c test_update.c $(CFLAGS)

test_create_print: test_create_print.o create_print.o array.o
	$(CC) -o test_create_print $(LDFLAGS) test_create_print.o create_print.o array.o $(LIBS)

test_create_print.o: test_create_print.c create_print.h array.h
	$(CC) -c test_create_print.c $(CFLAGS)

clean:
	rm -f main test_array test_generate test_update test_create_print *.o
