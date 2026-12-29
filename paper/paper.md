---
title: 'bloom-token-bucket-2kb-c99: Fixed 2 KB Double-Hashing Bloom Filter and Scalar Token Bucket in Portable C99'
tags:
  - C99
  - Bloom filter
  - token bucket
  - rate limiting
  - zero-allocation
authors:
  - name: Mo Fan
    orcid: 0009-0008-3164-4761
    affiliation: 1
affiliations:
  - name: Independent Researcher, China
    index: 1
date: 29 December 2026
bibliography: paper.bib
---

# Summary

Edge gateways, telemetry collectors, and embedded packet filters require deterministic deduplication and traffic shaping under hard memory ceilings. Dynamic hash tables risk unbounded heap growth and out-of-memory (OOM) failures under bursty or adversarial key cardinalities. `bloom-token-bucket-2kb-c99` provides a strictly fixed-size 2 KB (`256 x uint64_t` words, 16,384 bits) double-hashing Bloom filter paired with a scalar token bucket rate limiter in zero-dependency portable C99 [@bloom1970; @kirsch2006].

# Statement of Need

In constrained runtimes and deterministic worker loops, rate-limiting primitives must never invoke `malloc` or trigger allocator pauses on the hot path. Applying Kirsch–Mitzenmacher double hashing $(h_1 + i h_2) \bmod 16384$ reduces probe hashing to two base 64-bit hashes and bit-mask indexing, while a scalar continuous-refill token bucket enforces burst and sustained rate caps in constant $O(1)$ registers.

# Architecture and Verification

The library defines `BloomFilter2KB` (`sizeof == 2048` bytes) and `TokenBucket` with five entry points (`bloom2kb_clear`, `bloom2kb_insert`, `bloom2kb_contains`, `token_bucket_init`, `token_bucket_allow`) using only `<stddef.h>`, `<stdint.h>`, and `<string.h>`. Unit and stress tests verify exact 2,048-byte footprint, zero false negatives over 1,000 keys, exact token burst and refill accounting, and over 50 M ops/s throughput across 80,000-event streams with zero heap allocations.

# References
