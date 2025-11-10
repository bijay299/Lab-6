CC = gcc
CFLAGS = -std=c99 -Wall -Wextra -O2

OBJS = schedsim.o util.o

# Build your simulator
all: schedsim

schedsim: $(OBJS)
	$(CC) $(CFLAGS) -o $@ $(OBJS)

schedsim.o: schedsim.c process.h util.h
	$(CC) $(CFLAGS) -c schedsim.c

util.o: util.c util.h process.h
	$(CC) $(CFLAGS) -c util.c

.PHONY: clean
clean:
	rm -f schedsim $(OBJS)
