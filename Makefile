CC ?= gcc
CFLAGS ?= -std=c11 -Wall -Wextra -Iinclude
BUILD_DIR := build
BIN_DIR := bin
TARGET := $(BIN_DIR)/scenic
SRC := src/graph.c
EXAMPLE_SRC := examples/main.c
OBJ := $(BUILD_DIR)/graph.o

.PHONY: all clean dirs

all: dirs $(TARGET)

$(TARGET): $(OBJ) $(EXAMPLE_SRC)
	$(CC) $(CFLAGS) $(OBJ) $(EXAMPLE_SRC) -o $@

$(OBJ): $(SRC) | dirs
	$(CC) $(CFLAGS) -c $< -o $@

dirs:
	mkdir -p $(BUILD_DIR) $(BIN_DIR)

clean:
	rm -rf $(BUILD_DIR) $(BIN_DIR)
