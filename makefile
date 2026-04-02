
CC=gcc

OBJS= my_allocator.o my_malloc.o test.o

FLAGES= -Wall -g

test: $(OBJS)
	$(CC) $^ $(FLAGES) -o $@

%.o: %.c
	$(CC) $(FLAGES) -c $< -o $@

# = = = = = = =

.PHONY:
	clean

clean:
	rm test *.o

