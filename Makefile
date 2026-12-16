CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -O2 -march=native -g
SDL_FLAGS = $(shell pkg-config --cflags --libs sdl2)

SRC = $(wildcard src/*.c)
TARGET = renderer

.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -lSDL2 -lm -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

clean:
	rm $(TARGET)
