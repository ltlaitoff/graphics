CC=gcc
CFLAGS=-Wall -Wextra -g

main: main.c
	$(CC) $(CFLAGS) $< -o $@.out -lglfw -lGL -lm -lpthread -ldl

test: test.c
	$(CC) $(CFLAGS) $< -o $@.out -lglfw -lGL -lm -lpthread -ldl

clean:
	rm -f main.out test.out
