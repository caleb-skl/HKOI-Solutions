# M16B6 AVX Substrings

Source: Internal Competitions / Special Topics — M16B6 AVX Substrings (2016 Misc CS Topics). C only (function task), 1.000 s / 256 MB.

## Problem

Optimise the given function `int strcount(const char* s, const char* t, unsigned int slen, unsigned int tlen)` — the number of (possibly overlapping) occurrences of pattern t in string s; 1 ≤ tlen ≤ 32, characters A–Z, a–z, 0–9, both null-terminated. The test table runs to slen = 30,000 with 30,000 calls (given code 3.358 s; memcmp and KMP reference columns are slower than the given code on several tests; author's best 0.541 s). Sample: `ABABABACABA ABA` → 4. Note the given code's loop runs strncmp at every i < slen, but positions beyond slen − tlen can never match because the comparison reaches the terminator.

## Answer

`solution.c` keeps the page's frame: for each block of 32 start positions, AND together the `_mm256_cmpeq_epi8` masks of s shifted by k against broadcast t[k] for all k in [0, tlen) — a surviving lane is an occurrence — and popcount the movemask. Only starts ≤ slen − tlen are considered, the vector loop never reads past s[slen − 1], and a memcmp tail finishes the remainder. Verified locally: the sample, 60 random cases (including planted occurrences) against a naive counter, and the adversarial all-'A' worst case (30,000 × 'A' vs 32 × 'A' → 29,969) — all exact.

File: `solution.c` (C with AVX2 intrinsics).
