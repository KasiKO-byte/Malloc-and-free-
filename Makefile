CC = gcc
CFLAGS = -std=c99 -g

all: memgrind memtest

mymalloc.o: mymalloc.c mymalloc.h
	$(CC) $(CFLAGS) -c mymalloc.c

memgrind: memgrind.c mymalloc.o
	$(CC) $(CFLAGS) -o memgrind memgrind.c mymalloc.o

memtest: memtest.c mymalloc.o
	$(CC) $(CFLAGS) -o memtest memtest.c mymalloc.o

clean:
	rm -f *.o memgrind memtest