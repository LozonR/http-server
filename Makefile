.PHONY: server client

CFLAGS = -std=c23 -IIncludes -Wall -Wextra

server:
	clang $(CFLAGS) server.c Includes/*.c -o server
	./server


message_contents = "hello"

client:
	clang $(CFLAGS) client.c Includes/*.c -o client
	./client "$(message_contents)"