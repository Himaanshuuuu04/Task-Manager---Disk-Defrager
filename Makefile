# Makefile for Windows Task Manager Clone
# Supports both MinGW and Visual Studio

# Compiler settings
CC = gcc
WINDRES = windres
CFLAGS = -Wall -Wextra -O2 -std=c11 -DUNICODE -D_UNICODE -D_WIN32_WINNT=0x0600
LDFLAGS = -mwindows
LIBS = -lcomctl32 -lpsapi -lpdh -ldwmapi

# Directories
SRC_DIR = src
BUILD_DIR = build
BIN_DIR = bin

# Source files
SOURCES = $(SRC_DIR)/main.c \
          $(SRC_DIR)/gui.c \
          $(SRC_DIR)/process.c \
          $(SRC_DIR)/cpu_monitor.c \
          $(SRC_DIR)/memory_monitor.c \
          $(SRC_DIR)/disk_analyzer.c

# Object files
OBJECTS = $(BUILD_DIR)/main.o \
          $(BUILD_DIR)/gui.o \
          $(BUILD_DIR)/process.o \
          $(BUILD_DIR)/cpu_monitor.o \
          $(BUILD_DIR)/memory_monitor.o \
          $(BUILD_DIR)/disk_analyzer.o

# Target executable
TARGET = $(BIN_DIR)/TaskManager.exe

# Default target
all: directories $(TARGET)

# Create directories
directories:
	@if not exist "$(BUILD_DIR)" mkdir "$(BUILD_DIR)"
	@if not exist "$(BIN_DIR)" mkdir "$(BIN_DIR)"

# Link
$(TARGET): $(OBJECTS)
	$(CC) $(LDFLAGS) -o $@ $^ $(LIBS)
	@echo Build complete: $(TARGET)

# Compile source files
$(BUILD_DIR)/main.o: $(SRC_DIR)/main.c
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/gui.o: $(SRC_DIR)/gui.c
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/process.o: $(SRC_DIR)/process.c
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/cpu_monitor.o: $(SRC_DIR)/cpu_monitor.c
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/memory_monitor.o: $(SRC_DIR)/memory_monitor.c
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/disk_analyzer.o: $(SRC_DIR)/disk_analyzer.c
	$(CC) $(CFLAGS) -c $< -o $@

# Clean build files
clean:
	@if exist "$(BUILD_DIR)" rmdir /S /Q "$(BUILD_DIR)"
	@if exist "$(BIN_DIR)" rmdir /S /Q "$(BIN_DIR)"
	@echo Clean complete

# Run the application
run: $(TARGET)
	@$(TARGET)

# Install (copy to system directory - requires admin)
install: $(TARGET)
	@echo Installing to C:\Program Files\TaskManagerClone\
	@if not exist "C:\Program Files\TaskManagerClone\" mkdir "C:\Program Files\TaskManagerClone\"
	@copy "$(TARGET)" "C:\Program Files\TaskManagerClone\"

# Help
help:
	@echo Available targets:
	@echo   all      - Build the project (default)
	@echo   clean    - Remove build files
	@echo   run      - Build and run the application
	@echo   install  - Install to Program Files (requires admin)
	@echo   help     - Show this help message

.PHONY: all directories clean run install help
