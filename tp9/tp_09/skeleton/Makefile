CC      = gcc -std=c11
CFLAGS  = -g -Wall -Wextra -Wpedantic
LDLIBS  = -lm
LDFLAGS = -fsanitize=address -fsanitize=leak

PROG      = main

SRCS = $(wildcard *.c)
OBJS = $(SRCS:%.c=%.o)

.PHONY: all run test clean

all: $(PROG)

$(PROG): $(OBJS)
	$(CC) $(CFLAGS) $^ $(LDLIBS) -o $(PROG) $(LDFLAGS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

$(TEST_PROG): $(PROG).c $(TEST_PROG).c
	$(CC) $(CFLAGS) -DTP_TEST -o $@ $^ $(LDLIBS)

run: $(PROG)
	./$(PROG)

clean:
	rm -f $(PROG) $(OBJS)
