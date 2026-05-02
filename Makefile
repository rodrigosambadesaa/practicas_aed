CC=gcc
CFLAGS=-std=c11 -Wall -Wextra -Wpedantic -O2 -Iinclude
LDFLAGS=-lm

SRC=src/aed.c
TEST=tests/main.c
OUT=build/aed_practicas

.PHONY: all clean run

all: $(OUT)

build:
	mkdir -p build

$(OUT): build $(SRC) $(TEST) include/aed.h
	$(CC) $(CFLAGS) $(SRC) $(TEST) -o $(OUT) $(LDFLAGS)

run: $(OUT)
	./$(OUT)

clean:
	rm -rf build
