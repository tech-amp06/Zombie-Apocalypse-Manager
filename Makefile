CC = gcc
CFLAGS = -Wall -Iinclude
SRC_DIR = src
SIM_DIR = simulation
OBJ_DIR = obj
BIN_DIR = bin

# Targets
all: setup manager infector orphan

setup:
	mkdir -p $(OBJ_DIR) $(BIN_DIR)

manager: $(OBJ_DIR)/main.o $(OBJ_DIR)/monitor.o $(OBJ_DIR)/reaper.o
	$(CC) $(CFLAGS) $^ -o $(BIN_DIR)/manager

infector: $(SIM_DIR)/infector.c
	$(CC) $(CFLAGS) $< -o $(BIN_DIR)/infector

orphan: $(SIM_DIR)/orphan.c
	$(CC) $(CFLAGS) $< -o $(BIN_DIR)/orphan

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(OBJ_DIR) $(BIN_DIR)