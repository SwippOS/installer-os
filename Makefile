CC ?= cc
CFLAGS ?= -std=c11 -Wall -Wextra -Werror -Iinclude
SRC := src/boot_info.c src/disk.c src/plan.c src/checksum.c src/ui.c
OBJ := $(SRC:src/%.c=build/%.o)

all: build/installer-os

build:
	mkdir -p build

build/%.o: src/%.c | build
	$(CC) $(CFLAGS) -c $< -o $@

build/installer-os: $(OBJ) src/main.c | build
	$(CC) $(CFLAGS) $(OBJ) src/main.c -o $@

build/smoke: $(OBJ) tests/smoke.c | build
	$(CC) $(CFLAGS) $(OBJ) tests/smoke.c -o $@

test: build/smoke build/installer-os
	./build/smoke
	./build/installer-os --dry-run

rust-test:
	cd rust/swipp-install-plan && cargo test

clean:
	rm -rf build

.PHONY: all test rust-test clean
