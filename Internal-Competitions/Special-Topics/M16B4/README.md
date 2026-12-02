# M16B4 AVX Primality Test

Source: Internal Competitions / Special Topics — M16B4 AVX Primality Test (2016 Misc CS Topics). C only (function task), 1.000 s / 256 MB.

## Problem

Optimise the given function `void isprime(const long long* array, char* result, unsigned int len)`, which writes '1' or '0' per element (the prose says 1/0; the code writes the characters) for array[i] prime or not; array[i] are positive integers < 2⁴⁰. The page explicitly forbids fast primality algorithms ("We will remove such submissions") and benchmarks three columns: the given code (trial division by every j), trial division with primes only, and the author's best (Test 6, len = 3000: 25.615 s / 2.186 s / 0.534 s). Sample: 4 5 6 7 8 9 10 11 12 13 → 0101000101. Page defect: the local harness arrays hold only 2000 values while Test 6 has len = 3000.

## Answer

`solution.c` keeps the page's frame and performs trial division by primes only: a sieve up to 2²⁰ (82,025 primes, built once) supplies the divisors, and the slow 64-bit `%` is replaced by an exact double-quotient test — for prime p and x < 2⁴⁰ the correctly rounded double quotient's floor is the true quotient or one less, so p divides x iff x − p·⌊x/p⌋ is 0 or p, checked in exact integer arithmetic. Semantics match the given code on every input (including x = 1 → '0'). Verified locally: the sample, 1,800 random values up to 2⁴⁰ against a reference implementation, and spot checks near 2⁴⁰ against deterministic Miller–Rabin — all correct. This is the page's own middle column made faster in its inner operation; it does not claim the author's-best timings, which presumably add SIMD division tricks on top.

File: `solution.c` (C).
