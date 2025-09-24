# Makefile for Kruskal Algorithm Implementation

# Compiler and flags
CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -pedantic -g
INCLUDES = -Iinclude

# Directories
SRC_DIR = src
INCLUDE_DIR = include
BUILD_DIR = build
EXAMPLE_DIR = examples

# Source files
SOURCES = $(wildcard $(SRC_DIR)/*.c)
OBJECTS = $(SOURCES:$(SRC_DIR)/%.c=$(BUILD_DIR)/%.o)
TARGET = kruskal

# Main target
$(TARGET): $(OBJECTS)
	$(CC) $(OBJECTS) -o $(TARGET)

# Object files
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

# Create build directory
$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

# Clean build files
clean:
	rm -rf $(BUILD_DIR) $(TARGET)

# Clean and rebuild
rebuild: clean $(TARGET)

# Run with demo
demo: $(TARGET)
	./$(TARGET)

# Run with example input
test: $(TARGET)
	./$(TARGET) $(EXAMPLE_DIR)/graph1.txt

# Debug build
debug: CFLAGS += -DDEBUG -O0
debug: $(TARGET)

# Release build
release: CFLAGS += -O2 -DNDEBUG
release: $(TARGET)

# Install (optional)
install: $(TARGET)
	cp $(TARGET) /usr/local/bin/

# Uninstall
uninstall:
	rm -f /usr/local/bin/$(TARGET)

# Help
help:
	@echo "Available targets:"
	@echo "  $(TARGET)    - Build the program"
	@echo "  clean       - Remove build files"
	@echo "  rebuild     - Clean and rebuild"
	@echo "  demo        - Run demonstration"
	@echo "  test        - Run with example input"
	@echo "  debug       - Build with debug flags"
	@echo "  release     - Build optimized version"
	@echo "  install     - Install to /usr/local/bin"
	@echo "  uninstall   - Remove from /usr/local/bin"
	@echo "  help        - Show this help message"

# Phony targets
.PHONY: clean rebuild demo test debug release install uninstall help

# Dependencies
$(BUILD_DIR)/edge.o: $(INCLUDE_DIR)/edge.h
$(BUILD_DIR)/union_find.o: $(INCLUDE_DIR)/union_find.h
$(BUILD_DIR)/graph.o: $(INCLUDE_DIR)/graph.h $(INCLUDE_DIR)/edge.h
$(BUILD_DIR)/kruskal.o: $(INCLUDE_DIR)/kruskal.h $(INCLUDE_DIR)/graph.h $(INCLUDE_DIR)/edge.h $(INCLUDE_DIR)/union_find.h
$(BUILD_DIR)/main.o: $(INCLUDE_DIR)/graph.h $(INCLUDE_DIR)/kruskal.h