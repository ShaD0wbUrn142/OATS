
CC = gcc

CFLAGS = -Wall -Wextra -std=c11 -I src -Wpedantic -fdiagnostics-color=always -fdiagnostics-show-caret

SRC = src/main.c \
      src/tools/wallpaper.c \

TARGET = oats

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all clean
