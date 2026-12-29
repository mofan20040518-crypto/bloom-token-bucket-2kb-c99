CC ?= gcc
CFLAGS ?= -O2 -std=c99 -Wall -Wextra -Werror -Iinclude

all: test

test:
	$(CC) $(CFLAGS) src/bloom_bucket.c tests/test_bloom_bucket.c -o test_bloom_bucket
	./test_bloom_bucket

clean:
	rm -f test_bloom_bucket test_bloom_bucket.exe
