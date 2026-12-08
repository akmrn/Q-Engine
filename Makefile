# ==========================================
# Qeng Engine Makefile (Updated for Modular Player & Animation)
# ==========================================

# Target executable name
TARGET := game

# Compiler and flags
CXX := g++
CXXFLAGS := -std=c++20 -Wall -Wextra -MMD -MP \
            -I. \
            -Isrc \
            -Isrc/renderer \
            -Isrc/animation \
            -Isrc/platform \
            -Isrc/events \
            -Isrc/core \
            -Isrc/entities

LDFLAGS := -lSDL3 -lSDL3_image

# Directory structure
SRC_DIR := .
OBJ_DIR := build

# Automatically find all cpp files recursively
SRCS := $(shell find $(SRC_DIR) -name '*.cpp')
OBJS := $(SRCS:$(SRC_DIR)/%.cpp=$(OBJ_DIR)/%.o)
DEPS := $(OBJS:.o=.d)

# Build rules
.PHONY: all clean run

all: $(TARGET)

# Final linking
$(TARGET): $(OBJS)
	@echo "Linking $(TARGET)..."
	$(CXX) $(OBJS) -o $@ $(LDFLAGS)

# Compile object files
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp
	@mkdir -p $(dir $@)
	@echo "Compiling $<..."
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Include dependencies (smart incremental builds)
-include $(DEPS)

# Run shortcut
run: all
	./$(TARGET)

# Clean up build artifacts
clean:
	@echo "Cleaning up build directory and binaries..."
	@rm -rf $(OBJ_DIR) $(TARGET)
