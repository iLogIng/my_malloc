
CC=gcc

OBJS= my_allocator.o my_malloc.o test.o

CFLAGS= -Wall -g

test: $(OBJS)
	$(CC) $^ $(CFLAGS) -o $@

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# = = = = = = =

.PHONY:
	clean

clean:
	rm test *.o

