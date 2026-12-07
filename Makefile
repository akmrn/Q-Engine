# Target executable name
TARGET := game

# Compiler and flags
CXX := g++
CXXFLAGS := -std=c++20 -Wall -Wextra -MMD -MP
LDFLAGS := -lSDL3 -lSDL3_image

# Directory structure
SRC_DIR := .
OBJ_DIR := build

# Automatically find all cpp files recursively
SRCS := $(shell find $(SRC_DIR) -name '*.cpp')
OBJS := $(SRCS:$(SRC_DIR)/%.cpp=$(OBJ_DIR)/%.o)
DEPS := $(OBJS:.o=.d)

# Build rules
.PHONY: all clean

all: $(TARGET)

# Final linking
$(TARGET): $(OBJS)
	@echo "Linking..."
	$(CXX) $(OBJS) -o $@ $(LDFLAGS)

# Compile object files
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp
	@mkdir -p $(dir $@)
	@echo "Compiling $<..."
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Include dependencies (for smart dependency tracking and incremental builds)
-include $(DEPS)

# Clean up build artifacts
clean:
	@echo "Cleaning up..."
	@rm -rf $(OBJ_DIR) $(TARGET)
