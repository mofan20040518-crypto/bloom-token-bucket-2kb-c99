#include "bloom_bucket.h"
#include <string.h>

#define BLOOM_PROBE_COUNT 4u

static uint64_t splitmix64(uint64_t x) {
    x += 0x9e3779b97f4a7c15ULL;
    x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
    x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
    return x ^ (x >> 31);
}

static void bloom_hashes(const void *key, size_t len, uint64_t *h1_out, uint64_t *h2_out) {
    const uint8_t *p = (const uint8_t *)key;
    uint64_t h1 = 14695981039346656037ULL;
    uint64_t h2 = 0x517cc1b727220a95ULL;
    for (size_t i = 0; i < len; ++i) {
        h1 ^= (uint64_t)p[i];
        h1 *= 1099511628211ULL;
        h2 = (h2 * 1315423911ULL) ^ ((uint64_t)p[i] + (uint64_t)i * 0x9e3779b9ULL);
    }
    *h1_out = splitmix64(h1);
    *h2_out = splitmix64(h2) | 1ULL;
}

void bloom2kb_clear(BloomFilter2KB *bf) {
    if (!bf) {
        return;
    }
    memset(bf->words, 0, sizeof(bf->words));
}

void bloom2kb_insert(BloomFilter2KB *bf, const void *key, size_t len) {
    if (!bf || (!key && len > 0)) {
        return;
    }
    uint64_t h1 = 0, h2 = 0;
    bloom_hashes(key, len, &h1, &h2);
    for (uint32_t i = 0; i < BLOOM_PROBE_COUNT; ++i) {
        uint32_t bit = (uint32_t)((h1 + (uint64_t)i * h2) & (BLOOM_2KB_BITS - 1u));
        bf->words[bit >> 6] |= (1ULL << (bit & 63u));
    }
}

int bloom2kb_contains(const BloomFilter2KB *bf, const void *key, size_t len) {
    if (!bf || (!key && len > 0)) {
        return 0;
    }
    uint64_t h1 = 0, h2 = 0;
    bloom_hashes(key, len, &h1, &h2);
    for (uint32_t i = 0; i < BLOOM_PROBE_COUNT; ++i) {
        uint32_t bit = (uint32_t)((h1 + (uint64_t)i * h2) & (BLOOM_2KB_BITS - 1u));
        if ((bf->words[bit >> 6] & (1ULL << (bit & 63u))) == 0ULL) {
            return 0;
        }
    }
    return 1;
}

void token_bucket_init(TokenBucket *tb, double capacity, double refill_per_sec, double start_time_sec) {
    if (!tb) {
        return;
    }
    tb->capacity = (capacity > 0.0) ? capacity : 0.0;
    tb->tokens = tb->capacity;
    tb->refill_per_sec = (refill_per_sec > 0.0) ? refill_per_sec : 0.0;
    tb->last_time_sec = start_time_sec;
}

int token_bucket_allow(TokenBucket *tb, double now_sec, double cost) {
    if (!tb || cost < 0.0) {
        return 0;
    }
    if (now_sec > tb->last_time_sec) {
        double dt = now_sec - tb->last_time_sec;
        tb->tokens += dt * tb->refill_per_sec;
        if (tb->tokens > tb->capacity) {
            tb->tokens = tb->capacity;
        }
        tb->last_time_sec = now_sec;
    }
    if (tb->tokens >= cost) {
        tb->tokens -= cost;
        return 1;
    }
    return 0;
}
