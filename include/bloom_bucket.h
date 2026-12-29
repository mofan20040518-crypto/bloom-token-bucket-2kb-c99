#ifndef BLOOM_BUCKET_H
#define BLOOM_BUCKET_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define BLOOM_2KB_WORDS 256u
#define BLOOM_2KB_BITS  (BLOOM_2KB_WORDS * 64u) /* 16384 bits = 2048 bytes */

/* Fixed 2 KB double-hashing Bloom filter (256 x uint64_t words, zero heap allocations). */
typedef struct {
    uint64_t words[BLOOM_2KB_WORDS];
} BloomFilter2KB;

/* Scalar continuous-refill token bucket rate limiter. */
typedef struct {
    double tokens;
    double capacity;
    double refill_per_sec;
    double last_time_sec;
} TokenBucket;

void bloom2kb_clear(BloomFilter2KB *bf);
void bloom2kb_insert(BloomFilter2KB *bf, const void *key, size_t len);
int bloom2kb_contains(const BloomFilter2KB *bf, const void *key, size_t len);

void token_bucket_init(TokenBucket *tb, double capacity, double refill_per_sec, double start_time_sec);
int token_bucket_allow(TokenBucket *tb, double now_sec, double cost);

#ifdef __cplusplus
}
#endif

#endif
