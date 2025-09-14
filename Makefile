CC      := gcc
CFLAGS  := -std=c11 -Wall -Wextra -Wpedantic -O2
LDFLAGS :=

SRC_DIR := src
BIN_DIR := build

PROGS := a0_multi_fork a1_fork_exec a2_multi_exec a3_echo_arg a4_grep_file
OBJS  := $(patsubst %,$(BIN_DIR)/%.o,$(PROGS))

all: $(PROGS)

a0_multi_fork: $(SRC_DIR)/a0_multi_fork.c
	$(CC) $(CFLAGS) $< -o $(BIN_DIR)/$@ $(LDFLAGS)

a1_fork_exec: $(SRC_DIR)/a1_fork_exec.c
	$(CC) $(CFLAGS) $< -o $(BIN_DIR)/$@ $(LDFLAGS)

a2_multi_exec: $(SRC_DIR)/a2_multi_exec.c
	$(CC) $(CFLAGS) $< -o $(BIN_DIR)/$@ $(LDFLAGS)

a3_echo_arg: $(SRC_DIR)/a3_echo_arg.c
	$(CC) $(CFLAGS) $< -o $(BIN_DIR)/$@ $(LDFLAGS)

a4_grep_file: $(SRC_DIR)/a4_grep_file.c
	$(CC) $(CFLAGS) $< -o $(BIN_DIR)/$@ $(LDFLAGS)

clean:
	rm -rf $(BIN_DIR)/*

.PHONY: all clean

