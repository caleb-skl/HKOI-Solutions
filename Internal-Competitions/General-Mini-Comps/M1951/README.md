# M1951 Spiral Sum

Source: [HKOI Online Judge — M1951](https://judge.hkoi.org/task/M1951) · Standard I/O with file I/O (`spiral.in` / `spiral.out`), 1.000 s, 256 MB. The judge serves **two versions** of the statement; they differ only in the sample and one constraint clause (see below). The problem itself is identical.

## Problem

An N × N grid is filled by a robot that starts at the top-left corner facing south, writes 1, then repeatedly: if the cell ahead is written or outside, it turns left 90°, then steps forward — writing 2, 3, 4, … until the grid is full (for N = 4: first column 1–4, bottom row 5–7, right column 8–10 upwards, top row 11–12 backwards, inner 2×2 is 13–16). Given the single query N, r1, c1, r2, c2, output the sum of the numbers in the subrectangle with corners (r1, c1) and (r2, c2). N ≤ 10^9.

## Sample

Version 2 (seen on the last loads): input `4 2 2 4 3` → output `69` (= 13 + 16 + 14 + 15 + 5 + 6 from the example grid).

Version 1's sample is broken: it claims input `3 1 1 3 3` gives `8` with the explanation "1 + 2 + 3 + 4 = 8" — the whole 3×3 grid actually sums to 45, and 1 + 2 + 3 + 4 = 10. Version 1 also adds "the answer is guaranteed to fit in 64-bit signed integer", which cannot hold in general (the full-grid sum at N = 10^9 is ≈ 5×10^35). This solution therefore computes in `__int128` and prints the exact value; it agrees with the guarantee whenever the guarantee holds.

## Answer

[solution.cpp](solution.cpp) — O(1) per query. A cell's layer is k = min(r−1, c−1, N−r, N−c); with m = N − 2k the layer starts at base = N² − m² and runs down the left column, right along the bottom row, up the right column and back along the top row, which gives each cell's value in O(1). For a rectangle sum, split the grid into four **cones** according to which margin attains k (ties resolved in the same order the value formula checks the sides). Inside one cone the value is a quadratic polynomial in the row/column — base is quadratic in the cone coordinate and the offset is linear — so the rectangle ∩ cone is a stack of intervals whose endpoints are linear in the cone coordinate, and each cone contributes a few polynomial range sums (power sums up to cubes, evaluated in `__int128`; every intermediate stays below ~10^37).

Verified against a direct simulation of the robot: every rectangle for all N ≤ 25 (about 590,000 cases), random rectangles up to N = 150, single cells at N up to 10^9 against the closed form, and full-grid sums against N²(N²+1)/2.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
