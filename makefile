
CC=gcc

INCLUDE= my_block_struct.h my_core_logic.h my_malloc.h
SOURCE=main.c

FLAGES= -Wall -g

main: $(INCLUDE) $(SOURCE)
	$(CC) $^ $(FLAGES) -o $@

# = = = = = = =

.PHONY:
	clean

clean:
	rm main

