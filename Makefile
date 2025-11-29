CC = gcc
CFLAGS = -Wall -Wextra -Iinclude
LDFLAGS = -Llib -lraylib -lGL -lm -lpthread -ldl -lX11 \
          -Wl,-rpath=./lib

SRC  = $(wildcard src/*.c)
OBJ  = $(patsubst src/%.c, build/%.o, $(SRC))

BIN = dcell

all: build $(BIN)

build:
	mkdir -p build

$(BIN): $(OBJ)
	$(CC) $(OBJ) -o $(BIN) $(LDFLAGS)

build/%.o: src/%.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf build $(BIN)
