CC = gcc
CFLAGS = -Wall -Wextra
TARGET = fractal
SRC = main.c
LIBS = $(shell pkg-config --cflags --libs sdl2) -lm

all: run

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET) $(LIBS)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all run clean