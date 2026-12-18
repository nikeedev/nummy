.PHONY: build run

all: run

CC := gcc
CFLAGS := -Wall -Werror -g

SRCS := $(wildcard src/*.c)

run: nummy
	@./nummy

nummy: $(SRCS)
	gcc $(CFLAGS) $(SRCS) -o nummy


