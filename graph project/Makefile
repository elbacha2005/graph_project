# V2V Network Threat Propagation Simulator
# Makefile
#
# Authors: [Your Names]
# Date: December 2025
# Course: Graph Algorithms - UM6P

# Compiler settings
CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -g
LDFLAGS =

# Directories
SRC_DIR = src
INC_DIR = include
OBJ_DIR = obj
BIN_DIR = bin

# Source files
SRCS = $(wildcard $(SRC_DIR)/*.c)
OBJS = $(SRCS:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)

# Target executable
TARGET = $(BIN_DIR)/v2v_simulator

# Default target
all: directories $(TARGET)

# Create necessary directories
directories:
	@mkdir -p $(OBJ_DIR)
	@mkdir -p $(BIN_DIR)

# Link object files to create executable
$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $(TARGET) $(LDFLAGS)
	@echo ""
	@echo "╔═══════════════════════════════════════════════════════════════════╗"
	@echo "║           BUILD SUCCESSFUL!                                       ║"
	@echo "║           Run with: ./bin/v2v_simulator                           ║"
	@echo "╚═══════════════════════════════════════════════════════════════════╝"

# Compile source files to object files
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c $(INC_DIR)/*.h
	$(CC) $(CFLAGS) -I$(INC_DIR) -c $< -o $@

# Clean build files
clean:
	rm -rf $(OBJ_DIR) $(BIN_DIR)
	@echo "Cleaned build files."

# Rebuild from scratch
rebuild: clean all

# Run the program
run: all
	./$(TARGET)

# Debug build with extra debugging symbols
debug: CFLAGS += -DDEBUG -O0
debug: clean all

# Release build with optimizations
release: CFLAGS += -O2 -DNDEBUG
release: clean all

# Show help
help:
	@echo ""
	@echo "V2V Network Threat Propagation Simulator - Build System"
	@echo ""
	@echo "Available targets:"
	@echo "  make          - Build the project"
	@echo "  make run      - Build and run the program"
	@echo "  make clean    - Remove build files"
	@echo "  make rebuild  - Clean and rebuild"
	@echo "  make debug    - Build with debug symbols"
	@echo "  make release  - Build with optimizations"
	@echo "  make help     - Show this help message"
	@echo ""

.PHONY: all directories clean rebuild run debug release help
