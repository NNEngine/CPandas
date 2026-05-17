CC = gcc

CFLAGS = -Wall -Wextra -std=c11 -Iincludes

SRC = src/main.c
EXAMPLE = examples/demo.c

OUT = demo.exe

all:
	$(CC) $(CFLAGS) $(SRC) $(EXAMPLE) -o $(OUT)

run: all
	./$(OUT)

clean:
	del /Q $(OUT)
