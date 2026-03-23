CC = gcc
CFLAGS = -Wall -Wextra -Iinclude -lncurses
SRC = src/main.c src/snake_logic.c src/display.c
OBJ_DIR = obj
OBJ = $(OBJ_DIR)/main.o $(OBJ_DIR)/snake_logic.o $(OBJ_DIR)/display.o
TARGET = snake

all: $(TARGET)

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

$(OBJ_DIR)/%.o: src/%.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(TARGET): $(OBJ)
	$(CC) -o $@ $^ $(CFLAGS)

clean:
	rm -rf $(OBJ_DIR) $(TARGET)