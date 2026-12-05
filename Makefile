.PHONY: build run

all: build

CC = gcc
CFLAGS = -Wall -Werror

SRCS = $(wildcard src/*.c)

build: 
	@mkdir -p bin
	gcc $(CFLAGS) $(SRCS) -o bin/nummy

run:
	@./bin/nummy
