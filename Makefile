# SPDX-License-Identifier: GPL-3.0-or-later
CC := gcc

CFLAGS := -std=c17 -Wall -Wextra -g -fsanitize=address,undefined

LDFLAGS := -fsanitize=address,undefined

all: build/can-decoder

build/can-decoder: main.c
	mkdir -p build
	$(CC) $(CFLAGS) main.c -o $@ $(LDFLAGS)

clean:
	rm -rf build

.PHONY: all clean
