# Makefile for HaveFun - Dynamic Terminal Visualization
#
# This Makefile builds the havefun visualization program with
# multiple pattern options.
# Works on both macOS and Linux (Pop_OS).
#
# Usage:
#   make         - Build the project
#   make clean   - Remove build artifacts
#   make run     - Build and run the program
#   make help    - Show available targets

# Compiler and flags
CC = gcc

# Compiler flags following best practices and Linux kernel style
CFLAGS = -Wall -Wextra -Werror -O2 -std=c99 -pedantic
LDFLAGS = -lm

# Directories
SRC_DIR = src
PATTERN_DIR = $(SRC_DIR)/patterns
BUILD_DIR = build

# Target executable
TARGET = havefun

# Source files
SOURCES = $(SRC_DIR)/main.c \
          $(SRC_DIR)/terminal.c \
          $(SRC_DIR)/visualization.c \
          $(PATTERN_DIR)/pattern_plasma.c \
          $(PATTERN_DIR)/pattern_ascii.c \
          $(PATTERN_DIR)/pattern_rain.c

# Object files (place in build directory)
OBJECTS = $(BUILD_DIR)/main.o \
          $(BUILD_DIR)/terminal.o \
          $(BUILD_DIR)/visualization.o \
          $(BUILD_DIR)/pattern_plasma.o \
          $(BUILD_DIR)/pattern_ascii.o \
          $(BUILD_DIR)/pattern_rain.o

# Header files for dependency tracking
HEADERS = $(SRC_DIR)/terminal.h \
          $(SRC_DIR)/visualization.h \
          $(PATTERN_DIR)/pattern_plasma.h \
          $(PATTERN_DIR)/pattern_ascii.h \
          $(PATTERN_DIR)/pattern_rain.h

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

# Compile main source files to object files
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c $(HEADERS)
	@echo "  CC      $<"
	@$(CC) $(CFLAGS) -c $< -o $@

# Compile pattern source files to object files
$(BUILD_DIR)/pattern_%.o: $(PATTERN_DIR)/pattern_%.c $(HEADERS)
	@echo "  CC      $<"
	@$(CC) $(CFLAGS) -c $< -o $@

# Clean build artifacts
.PHONY: clean
clean:
	@echo "Cleaning build artifacts..."
	@rm -rf $(BUILD_DIR) $(TARGET)
	@echo "Clean complete!"

# Build and run with default pattern
.PHONY: run
run: $(TARGET)
	@./$(TARGET)

# Run with plasma pattern
.PHONY: run-plasma
run-plasma: $(TARGET)
	@./$(TARGET) -p plasma

# Run with ASCII pattern
.PHONY: run-ascii
run-ascii: $(TARGET)
	@./$(TARGET) -p ascii

# Run with rain pattern
.PHONY: run-rain
run-rain: $(TARGET)
	@./$(TARGET) -p rain

# Help target
.PHONY: help
help:
	@echo "HaveFun Makefile"
	@echo ""
	@echo "Available targets:"
	@echo "  make              - Build the project"
	@echo "  make clean        - Remove build artifacts"
	@echo "  make run          - Build and run with default pattern"
	@echo "  make run-plasma   - Build and run with plasma pattern"
	@echo "  make run-ascii    - Build and run with ASCII pattern"
	@echo "  make run-rain     - Build and run with rain pattern"
	@echo "  make help         - Show this help message"
	@echo ""
	@echo "The executable will be created as: $(TARGET)"
	@echo ""
	@echo "Runtime options:"
	@echo "  ./$(TARGET) -h        - Show program help"
	@echo "  ./$(TARGET) -l        - List all patterns"
	@echo "  ./$(TARGET) -p NAME   - Run specific pattern"
	@echo "  ./$(TARGET) -v        - Show version"
