.PHONY: check fap launch

check:
	mkdir -p build
	$(CC) $(CFLAGS) -std=c17 -Wall -Wextra -Wpedantic -Werror -Isrc tests/check.c src/game.c -o build/check
	./build/check

fap:
	ufbt

launch:
	ufbt launch
