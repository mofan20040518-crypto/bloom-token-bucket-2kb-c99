# bloom-token-bucket-2kb-c99

Fixed 2 KB (`256 x uint64_t`) double-hashing Bloom filter paired with a scalar continuous-refill token bucket rate limiter in zero-allocation portable C99.

## Features

- Strictly bounded 2,048-byte (`BLOOM_2KB_WORDS = 256`) stack-allocatable Bloom filter using Kirsch–Mitzenmacher double hashing.
- Scalar `TokenBucket` rate limiter with zero heap allocations and constant $O(1)$ time per event.
- Verified across 80,000-event streams with 0 OOM events and strict `-std=c99 -Wall -Wextra -Werror` compilation.

## Build & Verify

```sh
make test
```

## License

MIT License (see `LICENSE`).

More deterministic zero-allocation tools and benchmarks: https://physmatlab.com
