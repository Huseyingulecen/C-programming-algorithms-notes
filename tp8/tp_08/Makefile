# Makefile – TP 8 : Le calcul d'intégrale

CC      = gcc
CFLAGS  = -Wall -Wextra -std=c11 -g
LDLIBS  = -lm

PROG      = tp8
TEST_PROG = tp8_tests

.PHONY: all run test clean

all: $(PROG)

$(PROG): $(PROG).c
	$(CC) $(CFLAGS) -o $@ $< $(LDLIBS)

$(TEST_PROG): $(PROG).c $(TEST_PROG).c
	$(CC) $(CFLAGS) -DTP8_TEST -o $@ $^ $(LDLIBS)

run: $(PROG)
	./$(PROG)

test: $(TEST_PROG)
	./$(TEST_PROG)

clean:
	rm -f $(PROG) $(TEST_PROG)
