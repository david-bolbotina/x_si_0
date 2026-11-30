CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -Iinclude

all: test_game server

test_game: src/game.c tests/test_game.c
	$(CC) $(CFLAGS) src/game.c tests/test_game.c -o test_game

server: src/game.c src/server.c
	$(CC) $(CFLAGS) src/game.c src/server.c -o server

clean:
	rm -f test_game server