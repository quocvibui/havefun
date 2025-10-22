# Makefile for HaveFun - Dynamic Terminal Visualization
#
# This Makefile builds the havefun visualization program.
# Works on both macOS and Linux (Pop_OS).
#
# Usage:
#   make         - Build the project
#   make clean   - Remove build artifacts
#   make run     - Build and run the program
#   make help    - Show available targets

# Compiler and flags
CC = gcc

# Compiler flags following best practices
CFLAGS = -Wall -Wextra -Werror -O2 -std=c99 -pedantic
LDFLAGS = -lm

# Directories
SRC_DIR = src
BUILD_DIR = build

# Target executable
TARGET = havefun

# Source files
SOURCES = $(SRC_DIR)/main.c \
          $(SRC_DIR)/terminal.c \
          $(SRC_DIR)/visualization.c

# Object files (place in build directory)
OBJECTS = $(BUILD_DIR)/main.o \
          $(BUILD_DIR)/terminal.o \
          $(BUILD_DIR)/visualization.o

# Header files for dependency tracking
HEADERS = $(SRC_DIR)/terminal.h \
          $(SRC_DIR)/visualization.h

# Default target
.PHONY: all
all: $(TARGET)

# Create build directory if it doesn't exist
$(BUILD_DIR):
	@mkdir -p $(BUILD_DIR)

# Link object files to create executable
$(TARGET): $(BUILD_DIR) $(OBJECTS)
	@echo "  LD      $(TARGET)"
	@$(CC) $(OBJECTS) $(LDFLAGS) -o $(TARGET)
	@echo "Build complete! Run with: ./$(TARGET)"

# Compile source files to object files
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c $(HEADERS)
	@echo "  CC      $<"
	@$(CC) $(CFLAGS) -c $< -o $@

# Clean build artifacts
.PHONY: clean
clean:
	@echo "Cleaning build artifacts..."
	@rm -rf $(BUILD_DIR) $(TARGET)
	@echo "Clean complete!"

# Build and run
.PHONY: run
run: $(TARGET)
	@./$(TARGET)

# Help target
.PHONY: help
help:
	@echo "HaveFun Makefile"
	@echo ""
	@echo "Available targets:"
	@echo "  make          - Build the project"
	@echo "  make clean    - Remove build artifacts"
	@echo "  make run      - Build and run the program"
	@echo "  make help     - Show this help message"
	@echo ""
	@echo "The executable will be created as: $(TARGET)"
