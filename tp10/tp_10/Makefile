# Makefile – TP 10 : Pointeurs et mémoire dynamique

CC      = gcc
CFLAGS  = -Wall -Wextra -std=c11 -g -fsanitize=address -fsanitize=leak

PROG      = tp10
TEST_PROG = tp10_tests

.PHONY: all run test clean

all: $(PROG)

$(PROG): $(PROG).c
	$(CC) $(CFLAGS) -o $@ $<

$(TEST_PROG): $(PROG).c $(TEST_PROG).c
	$(CC) $(CFLAGS) -DTP_TEST -o $@ $^

run: $(PROG)
	./$(PROG)

test: $(TEST_PROG)
	./$(TEST_PROG)

clean:
	rm -f $(PROG) $(TEST_PROG)
