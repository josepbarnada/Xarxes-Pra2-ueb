
CC = gcc
CFLAGS = -Wall -Wextra -g

COMMON = p2-tTCP.c

CLIENT_SRC = p2-cliUEB.c p2-aDNSc.c p2-aUEBc.c
SERVER_SRC = p2-serUEB.c p2-aUEBs.c

all: client server

client: $(CLIENT_SRC) $(COMMON)
	$(CC) $(CFLAGS) -o client $(CLIENT_SRC) $(COMMON)

server: $(SERVER_SRC) $(COMMON)
	$(CC) $(CFLAGS) -o server $(SERVER_SRC) $(COMMON)

clean:
	rm -f client server *.o

.PHONY: all clean

