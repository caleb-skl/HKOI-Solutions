# M16B7 AVX Correlation

Source: Internal Competitions / Special Topics — M16B7 AVX Correlation (2016 Misc CS Topics). C only (function task), 1.000 s / 256 MB.

## Problem

Optimise the given function `float correl(const float* x, const float* y, unsigned int len)` — the Pearson correlation coefficient (nΣxy − ΣxΣy) / (√(nΣx² − (Σx)²) · √(nΣy² − (Σy)²)); |x_i|, |y_i| < 1000, len ≥ 1. Accepted if the absolute error is at most 0.001. The test table runs to len = 60,000 with 60,000 calls (given code 5.131 s; author's best 0.714 s). Page defects: the last two table rows are both numbered Test 5 (len 40,000 and len 60,000); a scatter plot of the sample is printed under the sample. Sample: the 8-point data set printed on the page → 0.8517.

## Answer

`solution.c` keeps the page's frame: the five sums are accumulated with AVX in double precision (float blocks converted to four-lane doubles), which is both faster than the scalar float loop and more accurate than the given code — comfortably inside the 0.001 tolerance — with a scalar double tail and the final formula evaluated in double. Verified locally: the sample exactly at the printed precision, plus 20 random data sets up to 5,000 points against a double-precision reference, all well within tolerance.

File: `solution.c` (C with AVX intrinsics).
