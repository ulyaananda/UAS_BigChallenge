CC      = gcc
CFLAGS  = -Wall -Wextra -std=c99

OBJ_UTAMA = main.o processing.o sorting.o binary.o display.o search.o
OBJ_TEST  = test_binary.o processing.o binary.o

all: program

program: $(OBJ_UTAMA)
	$(CC) $(CFLAGS) -o $@ $^

test_binary: $(OBJ_TEST)
	$(CC) $(CFLAGS) -o $@ $^

%.o: %.c $(wildcard *.h)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f *.o program test_binary hasil.bin

.PHONY: all clean