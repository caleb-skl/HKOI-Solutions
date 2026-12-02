# M16B2 AVX Hamming Distance

Source: Internal Competitions / Special Topics — M16B2 AVX Hamming Distance (2016 Misc CS Topics). C only (function task), header limit 0.900 s / 256 MB.

## Problem

Optimise the given scalar function `int dist(const char* s, const char* t, unsigned int len)` — the number of positions where two equal-length strings differ (characters A–Z, a–z, 0–9; len ≥ 1) — using AVX intrinsics. The test table runs up to len = 20,000 with 1,000,000 calls (given code 0.491 s; author's best 0.050 s). Page defect: the text says "the time limit of 1 second", contradicting the 0.900 s header; Test 5's author's-best cell again holds two values (0.137 s / 0.050 s). Sample: `aaabbbccc abcabcabc` → 6.

## Answer

`solution.c` keeps the page's frame: per 32-byte block, `_mm256_cmpeq_epi8` + `_mm256_movemask_epi8` gives one bit per equal byte, so the block contributes 32 − popcount(mask) differences; a scalar loop finishes the tail. Verified locally: the sample plus 30 random string pairs up to length 5,000 against the naive count — all exact; ≈ 1.6× the scalar loop locally at the largest test shape (the compiler already vectorises the naive loop well; the judge-side margin depends on its compiler).

File: `solution.c` (C with AVX2 intrinsics).
