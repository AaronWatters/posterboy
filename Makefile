CC ?= cc
CFLAGS ?= -std=c11 -Wall -Wextra -Wpedantic
CURL_CFLAGS := $(shell pkg-config --cflags libcurl)
CURL_LIBS := $(shell pkg-config --libs libcurl)

SRC := src/post_array.c src/array_post.c
OBJ := $(SRC:.c=.o)

.PHONY: all test clean

all: post_array

post_array: $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) $(CURL_LIBS) -o $@

src/%.o: src/%.c src/array_post.h
	$(CC) $(CFLAGS) $(CURL_CFLAGS) -c $< -o $@

test: post_array
	python3 tests/test_post_array.py

clean:
	rm -f post_array src/*.o
