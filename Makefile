CC ?= gcc
CFLAGS ?= -std=c99 -Wall -Wextra -Wpedantic -Werror

test: test_cooling
	./test_cooling

test_cooling: src/cooling.c src/cooling.h tests/test_cooling.c
	$(CC) $(CFLAGS) src/cooling.c tests/test_cooling.c -o $@ -lm

demo: src/cooling.c src/cooling.h tools/demo.c
	$(CC) $(CFLAGS) src/cooling.c tools/demo.c -o $@

plot: demo
	./demo | python3 tools/plot.py

.PHONY: test plot
