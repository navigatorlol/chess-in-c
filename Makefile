CC = gcc
CFLAGS = -Wall -Wextra -std=c11 $(shell pkg-config --cflags sdl2 SDL2_ttf)
LDLIBS = $(shell pkg-config --libs sdl2 SDL2_ttf)

SOURCES = main.c visuals.c game.c
TARGET = chess.exe

$(TARGET): $(SOURCES)
	$(CC) $(CFLAGS) $(SOURCES) -o $(TARGET) $(LDLIBS)

clean:
	rm -f $(TARGET)
