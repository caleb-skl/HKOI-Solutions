# M16B3 AVX Origin Circle

Source: Internal Competitions / Special Topics — M16B3 AVX Origin Circle (2016 Misc CS Topics). C only (function task), 0.800 s / 256 MB.

## Problem

Optimise the given scalar function `float circle(const float* x, const float* y, unsigned int len)` — the area π·max_i(x_i² + y_i²) of the smallest origin-centred circle enclosing all points (|x_i|, |y_i| < 1000, len ≥ 1) — using AVX intrinsics. Answers are accepted with relative error < 10⁻⁶. The test table runs up to len = 40,000 with 400,000 calls (given code 7.743 s; author's best 0.788 s). The page's in-text limit was corrected by strikethrough from 2.5 s to 0.8 s, matching the header. Samples: (1.7, 3.5), (−4.2, 0.4), (2.7, −2.6) → 55.920; a 10-point sample → 1.916.

## Answer

`solution.c` keeps the page's frame: two independent `_mm256` max-accumulators over x² + y² (max is exact in any order, so the reduction is safe), a horizontal max, a scalar tail, and the page's own π constant. Verified locally: both samples exactly at the printed precision, plus 30 random point sets up to 5,000 points against a double-precision reference; ≈ 16× the scalar loop locally at the largest test shape.

File: `solution.c` (C with AVX intrinsics).
