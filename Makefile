# Compiler and flags
CC      := gcc
CFLAGS  := -Wall -Wextra -g -Iinclude

# Directories
SRCDIR  := src
INCDIR  := include
OBJDIR  := build

# Sources and objects
SRCS    := $(wildcard $(SRCDIR)/*.c)
OBJS    := $(patsubst $(SRCDIR)/%.c,$(OBJDIR)/%.o,$(SRCS))

# Final executable
EXEC    := $(OBJDIR)/main

.PHONY: all clean

all: $(EXEC)

# Link
$(EXEC): $(OBJS)
	$(CC) $(CFLAGS) $^ -o $@

# Compile
$(OBJDIR)/%.o: $(SRCDIR)/%.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(OBJDIR) $(EXEC)
