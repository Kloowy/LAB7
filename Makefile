CC := gcc
CFLAGS := -Wall -Wextra -g -Iinclude
LDFLAGS := -lraylib -lopengl32 -lgdi32 -lwinmm -lm

SRCS := $(wildcard src/*.c)
TARGET := build/app.exe

.PHONY: all asan run clean

all: $(TARGET)

$(TARGET): $(SRCS)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SRCS) -o $(TARGET) $(LDFLAGS)

asan: $(SRCS)
	@mkdir -p build
	$(CC) $(CFLAGS) -fsanitize=address $(SRCS) -o $(TARGET) $(LDFLAGS)

run: all
	./$(TARGET)

clean:
	rm -rf build
