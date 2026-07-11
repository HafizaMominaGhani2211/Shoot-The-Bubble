# =============================================================================
# Makefile for Shoot The Bubble
# =============================================================================
# WHAT IS A MAKEFILE?
# Instead of typing a long gcc command with a dozen flags every single
# time you want to compile, you write that command ONCE in this file.
# From then on you just type `make` in the terminal and it re-runs the
# saved command for you. It also only recompiles files that actually
# changed, which matters a lot once a project has many .c files.
#
# HOW TO USE THIS FILE:
#   make          -> builds the game (creates build/shoot_the_bubble)
#   make run      -> builds (if needed) AND runs the game
#   make clean    -> deletes everything Make has built, for a fresh start
#
# This Makefile calls the `simple2d` command-line tool (installed
# automatically when you install the Simple2D package) to ask it what
# compiler flags are needed to link against SDL2 and Simple2D, instead
# of hard-coding those flags ourselves - so this Makefile keeps working
# even if Simple2D changes its internal dependencies later.
# =============================================================================

CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Iinclude
SRC = $(wildcard src/*.c)
TARGET = build/shoot_the_bubble

# On Windows (MSYS2), executables need a .exe extension.
ifeq ($(OS),Windows_NT)
	TARGET := $(TARGET).exe
endif

.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(SRC)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SRC) $(shell simple2d --libs) -o $(TARGET)
	@echo ""
	@echo "Build succeeded -> $(TARGET)"

run: all
	./$(TARGET)

clean:
	rm -f $(TARGET)
	@echo "Cleaned."
