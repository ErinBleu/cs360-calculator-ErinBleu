# Makefile for C project with demo.c and calculator.c

# Detect operating system
UNAME_S := $(shell uname -s)
ifeq ($(OS),Windows_NT)
    DETECTED_OS := Windows
else
    DETECTED_OS := $(UNAME_S)
endif

# Compiler and flags (OS-specific defaults)
ifeq ($(DETECTED_OS),Darwin)
    # macOS/Darwin
    CC = clang
    CFLAGS = -Wall -Wextra -std=c99 -O2 -Wno-deprecated-declarations  -Wno-unused-parameter -DUNITY_INCLUDE_DOUBLE
    LDFLAGS = 
    EXT = 
    RM = rm -f
    MKDIR = mkdir -p
else ifeq ($(DETECTED_OS),Linux)
    # Linux
    CC = gcc
    CFLAGS = -Wall -Wextra -std=c99 -O2  -Wno-unused-parameter -D_GNU_SOURCE -DUNITY_INCLUDE_DOUBLE
    LDFLAGS = 
    EXT = 
    RM = rm -f
    MKDIR = mkdir -p
else ifeq ($(DETECTED_OS),Windows)
    # Windows (MinGW/MSYS2)
    CC = gcc
    CFLAGS = -Wall -Wextra -std=c99 -O2 -D_WIN32_WINNT=0x0601 -DUNITY_INCLUDE_DOUBLE
    LDFLAGS = 
    EXT = .exe
    RM = del /Q 2>nul || true
    MKDIR = if not exist
else
    # Default fallback
    CC = gcc
    CFLAGS = -Wall -Wextra -std=c99 -O2 -DUNITY_INCLUDE_DOUBLE
    LDFLAGS = 
    EXT = 
    RM = rm -f
    MKDIR = mkdir -p
endif

# Demo program

# Target executable name (with OS-specific extension)
TARGET = demo$(EXT)

# Source files
SOURCES = demo.c calculator.c

# Object files (automatically derived from source files)
OBJECTS = $(SOURCES:.c=.o)

# Default target
all: $(TARGET)

# Link object files to create the executable
$(TARGET): $(OBJECTS)
	$(CC) $(OBJECTS) -o $(TARGET) $(LDFLAGS)

# Test program
#
# Target executable name (with OS-specific extension)
TEST_TARGET = ./test_calculator$(EXT)

# Source files
TEST_SOURCES = calculator.c test_calculator.c unity/unity.c

# Object files (automatically derived from source files)
TEST_OBJECTS = $(TEST_SOURCES:.c=.o)

# Link object files to create the executable
$(TEST_TARGET): $(TEST_OBJECTS)
	$(CC) $(TEST_OBJECTS) -o $(TEST_TARGET) $(LDFLAGS)

test: $(TEST_TARGET)
	$(TEST_TARGET)

# Compile source files to object files
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Clean up generated files
clean:
ifeq ($(DETECTED_OS),Windows)
	$(RM) *.o $(TARGET) .depend 
else
	$(RM) $(OBJECTS) $(TEST_OBJECTS) $(TARGET) .depend
endif

# Force rebuild
rebuild: clean all

# Create dependencies automatically
depend: $(SOURCES)
	$(CC) -MM $(SOURCES) > .depend

# Include dependencies if .depend file exists
-include .depend

# Display detected OS and configuration
info:
	@echo "Detected OS: $(DETECTED_OS)"
	@echo "Compiler: $(CC)"
	@echo "CFLAGS: $(CFLAGS)"
	@echo "Target: $(TARGET)"

# Phony targets (not actual files)
.PHONY: all clean rebuild depend info
