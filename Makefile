CC ?= cc
CFLAGS ?= -std=c11 -Wall -Wextra -Wpedantic
CURL_CFLAGS := $(shell pkg-config --cflags libcurl)
CURL_LIBS := $(shell pkg-config --libs libcurl)

COMMON_OBJ := src/array_post.o
POST_ARRAY_OBJ := src/post_array.o
ANTS_ARRAY_OBJ := src/ants_array.o

.PHONY: all test clean

all: post_array ants_array

post_array: $(POST_ARRAY_OBJ) $(COMMON_OBJ)
	$(CC) $(CFLAGS) $(POST_ARRAY_OBJ) $(COMMON_OBJ) $(CURL_LIBS) -o $@

ants_array: $(ANTS_ARRAY_OBJ) $(COMMON_OBJ)
	$(CC) $(CFLAGS) $(ANTS_ARRAY_OBJ) $(COMMON_OBJ) $(CURL_LIBS) -o $@

src/%.o: src/%.c src/array_post.h
	$(CC) $(CFLAGS) $(CURL_CFLAGS) -c $< -o $@

test: post_array
	python3 tests/test_post_array.py

clean:
	rm -f post_array ants_array src/*.o
