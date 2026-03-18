# Variables
CC = gcc
CFLAGS = -Wall -Wextra -std=c11 $(shell find Headers/Inc -type d | sed 's/^/-I/') `sdl2-config --cflags` `pkg-config --cflags SDL2_image`
LDFLAGS = `sdl2-config --libs` `pkg-config --libs SDL2_image` -lm
SRC = main.c $(shell find Sources/src -name '*.c') # Trouve tous les fichiers .c de manière récursive
OBJ = $(SRC:.c=.o) # Convertit les fichiers .c en fichiers .o
TARGET = exe

# Règles
all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(OBJ) -o $(TARGET) $(LDFLAGS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(TARGET)

# Pour éviter les conflits avec des fichiers nommés "clean"
.PHONY: clean all