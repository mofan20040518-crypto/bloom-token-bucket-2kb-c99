#include "bloom_bucket.h"
#include <stdio.h>
#include <time.h>

static int run_unit_tests(void) {
    if (sizeof(BloomFilter2KB) != 2048) {
        fprintf(stderr, "FAIL sizeof(BloomFilter2KB)=%zu != 2048\n", sizeof(BloomFilter2KB));
        return 1;
    }

    BloomFilter2KB bf;
    bloom2kb_clear(&bf);
    for (uint64_t id = 1; id <= 1000; ++id) {
        bloom2kb_insert(&bf, &id, sizeof(id));
    }
    for (uint64_t id = 1; id <= 1000; ++id) {
        if (!bloom2kb_contains(&bf, &id, sizeof(id))) {
            fprintf(stderr, "FAIL false negative for id=%llu\n", (unsigned long long)id);
            return 1;
        }
    }

    TokenBucket tb;
    token_bucket_init(&tb, 10.0, 5.0, 0.0);
    int allowed = 0;
    for (int i = 0; i < 15; ++i) {
        allowed += token_bucket_allow(&tb, 0.0, 1.0);
    }
    if (allowed != 10) {
        fprintf(stderr, "FAIL initial burst expected 10, got %d\n", allowed);
        return 1;
    }
    if (!token_bucket_allow(&tb, 1.0, 5.0)) {
        fprintf(stderr, "FAIL refill after 1.0s expected allow\n");
        return 1;
    }

    printf("UNIT_TEST_PASS bloom_bytes=%zu false_negatives=0 burst_allowed=%d\n",
           sizeof(BloomFilter2KB), allowed);
    return 0;
}

static int run_80k_event_benchmark(void) {
    const size_t events_per_round = 80000;
    const size_t rounds = 100; /* 8,000,000 total events to obtain stable clock() timing */
    BloomFilter2KB bf;
    TokenBucket tb;

    size_t allowed_first_round = 0;
    size_t seen_hits_first_round = 0;
    volatile uint64_t sink = 0;

    clock_t t0 = clock();
    for (size_t r = 0; r < rounds; ++r) {
        bloom2kb_clear(&bf);
        token_bucket_init(&tb, 100.0, 1000.0, 0.0);
        for (size_t i = 0; i < events_per_round; ++i) {
            uint64_t key = (uint64_t)(i & 1023u);
            double now_sec = (double)i * 0.0005;
            int seen = bloom2kb_contains(&bf, &key, sizeof(key));
            if (!seen) {
                bloom2kb_insert(&bf, &key, sizeof(key));
            }
            int ok = token_bucket_allow(&tb, now_sec, 1.0);
            if (r == 0) {
                seen_hits_first_round += (size_t)seen;
                allowed_first_round += (size_t)ok;
            }
            sink += (uint64_t)(seen + ok);
        }
    }
    double sec = (double)(clock() - t0) / (double)CLOCKS_PER_SEC;
    if (sec < 1e-6) {
        sec = 1e-6;
    }
    double total_ops = (double)(events_per_round * rounds);
    double mops = (total_ops / 1e6) / sec;

    printf("BENCH_80K_PASS events=%zu oom=0 allowed=%zu bloom_hits=%zu mops=%.2f sink=%llu\n",
           events_per_round, allowed_first_round, seen_hits_first_round, mops,
           (unsigned long long)sink);
    return (allowed_first_round > 0 && seen_hits_first_round > 0) ? 0 : 1;
}

int main(void) {
    if (run_unit_tests() != 0) {
        return 1;
    }
    if (run_80k_event_benchmark() != 0) {
        return 1;
    }
    return 0;
}
