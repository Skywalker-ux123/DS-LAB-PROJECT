CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Werror -Iinclude

CORE_SRCS = src/graph.c src/hash.c src/stack.c src/student.c

all: build/learning_platform build/test_platform

build/learning_platform: $(CORE_SRCS) src/main.c
	@mkdir -p build
	$(CC) $(CFLAGS) $(CORE_SRCS) src/main.c -o $@

build/test_platform: $(CORE_SRCS) tests/test_platform.c
	@mkdir -p build
	$(CC) $(CFLAGS) $(CORE_SRCS) tests/test_platform.c -o $@

test: build/test_platform
	./build/test_platform

clean:
	rm -rf build
