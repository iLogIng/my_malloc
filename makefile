
CC=gcc

INCLUDE= my_allocator.h my_malloc.h
SOURCE= test.c

FLAGES= -Wall -g

test: $(INCLUDE) $(SOURCE)
	$(CC) $^ $(FLAGES) -o $@

# = = = = = = =

.PHONY:
	clean

clean:
	rm test

