# M1012 Penguin Party

Source: [HKOI Online Judge — M1012](https://judge.hkoi.org/task/M1012) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB.

## Problem

n penguins stand in a line, numbered by a permutation of 1..n. One operation chooses any 3 penguins and rearranges them arbitrarily. Print the minimum number of operations needed to sort the penguins into increasing order. (3 ≤ n ≤ 80,000.)

Sample: `2 4 1 3` → `2`.

## Answer

[solution.cpp](solution.cpp). The answer is Σ ⌊L/2⌋ over the cycles of length L ≥ 2 of the permutation. A 3-cycle costs one operation; an odd-length cycle is a product of (L−1)/2 3-cycles; an even-length cycle costs one transposition (splitting off a fixed point) plus (L−2)/2 3-cycles. Mixing cycles never helps: one operation raises the total cycle count by at most 2, and merging two cycles first only adds work. For the sample, 2 4 1 3 is a single 4-cycle, giving ⌊4/2⌋ = 2. Verified against BFS over the full state graph for every permutation with n ≤ 7 (0 mismatches); the sample reproduces.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
