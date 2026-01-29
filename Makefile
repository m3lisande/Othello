build: othello.c dicts.c 
	gcc -o othello dicts.c othello.c

build: othello.c dicts.c
	gcc -Wall -pedantic -std=c99 -fsanitize=address -O0 -o othello dicts.c othello.c

run: othello
	./othello

all: build run
