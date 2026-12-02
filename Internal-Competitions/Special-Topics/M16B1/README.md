# M16B1 AVX Array Sum

Source: Internal Competitions / Special Topics — M16B1 AVX Array Sum (2016 Misc CS Topics). C only (function task), header limit 0.900 s / 256 MB.

## Problem

Optimise the given scalar function `int sum(const int* array, unsigned int len)` — the sum of an int array, 0 ≤ array[i] ≤ 10000, len ≥ 1 — using AVX intrinsics (the page links the Intel Intrinsics Guide and prints the code frame, including a local test `main` under `#ifndef ONLINE_JUDGE`). The page's test table runs up to len = 100,000 with 100,000 calls (given code 3.112 s; author's best 0.835 s). Two page defects: the text says "the time limit of 4 seconds", contradicting the 0.900 s header; and Test 5's author's-best cell contains two values (2.269 s / 0.835 s). Sample: `4 1 2 3 4` → 10.

## Answer

`solution.c` keeps the page's frame and replaces the loop with AVX2: four independent `_mm256` accumulators over unaligned loads (32 ints per iteration), a horizontal reduction, and a scalar tail. The maximum possible sum (100,000 × 10,000 = 10⁹) fits in `int`, so 32-bit lanes never overflow beyond the defined result. Correctness verified locally (gcc -mavx2): the sample plus 30 random arrays up to len 20,000 against the scalar sum. On this machine the vector version runs ≈ 2.2–2.9× the (already auto-vectorised) scalar loop at the largest test shape — the same design class as the author's best; absolute judge timings depend on the judge's machine and compiler, which the archive cannot reproduce.

File: `solution.c` (C with AVX2 intrinsics).
