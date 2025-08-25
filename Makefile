# Usage:
#   make        # build
#   make run    # build then run
#   make clean  # remove build artifacts
#   make debug  # build with -g (for gdb)

CC      := gcc
CFLAGS  := -std=c11 -O2 -Wall -Wextra
DBGFLAGS:= -std=c11 -g -O0 -Wall -Wextra
INCL    := -Iinclude

# All .c files in src/
SRCS    := $(wildcard src/*.c)
OBJS    := $(SRCS:.c=.o)

BIN_DIR := bin
TARGET  := $(BIN_DIR)/gothamdb

.PHONY: all run clean debug

all: $(TARGET)

$(TARGET): $(OBJS) | $(BIN_DIR)
	$(CC) $(CFLAGS) -o $@ $(OBJS)

# Compile each .c -> .o
src/%.o: src/%.c
	$(CC) $(CFLAGS) $(INCL) -c $< -o $@

$(BIN_DIR):
	mkdir -p $(BIN_DIR)

run: all
	./$(TARGET)

clean:
	rm -f $(OBJS) $(TARGET)

debug: CFLAGS=$(DBGFLAGS)
debug: clean all
