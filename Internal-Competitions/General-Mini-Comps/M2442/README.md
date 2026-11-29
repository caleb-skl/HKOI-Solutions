# M2442 Connecting the Lines

Source: [HKOI Online Judge — M2442](https://judge.hkoi.org/task/M2442) · Time limit: 2.000 s · Memory limit: 256 MB

## Problem

A grid has rows and columns numbered from 1; initially every cell is unpainted. There are M rules; rule j is (t_j, h_j, c_j, v_j) with t_j ∈ {1 = horizontal, 2 = vertical, 3 = diagonal (top-left to bottom-right), 4 = antidiagonal (bottom-left to top-right)}. A rule scores v_j points for every set of h_j consecutive cells in its direction (starting cells: horizontal (x, y..y+h−1); vertical (x..x+h−1, y); diagonal (x+d, y+d); antidiagonal (x+d, y−d)) that are all painted colour c_j; overlapping sets count separately. Then N operations paint cell (x_i, y_i) with colour z_i (repainting allowed). After each operation, output the total score.

## Input

First line: M. Then M lines t_j h_j c_j v_j. Then N. Then N lines x_i y_i z_i.

## Output

N lines, the total score after each operation.

## Samples

Input:
```
5
3 2 1 10
3 4 1 100
1 3 2 1000
1 2 2 10000
1 2 2 100000
8
1 1 1
2 2 1
3 3 1
4 4 1
3 1 2
3 2 2
3 4 2
3 3 2
```
Output:
```
0
10
20
130
130
110130
110130
332010
```
Samples 2–5 are downloadable files (satisfying Additional Properties B, C, D and none).

## Constraints

1 ≤ t_j ≤ 4; 2 ≤ h_j ≤ 2 × 10^9; 1 ≤ c_j, z_i ≤ 10^9; 1 ≤ v_j ≤ 10^6; 1 ≤ x_i, y_i ≤ 2 × 10^9. 25 test cases; the largest have N, M ≤ 2 × 10^5. Additional Properties: A: all coordinates ≤ 10; B: all rules horizontal; C: all rules diagonal; D: each cell painted at most once.

## Answer

[solution.cpp](solution.cpp) — For a fixed direction and colour, scoring runs are exactly the maximal blocks of consecutive cells of that colour along each line of the direction: a block of length len contributes F(len) = Σ v·max(0, len − h + 1) over the group's rules, evaluated in O(log) from the rules sorted by h with prefix sums of v and v·h. Each line keeps its blocks (all colours) in an ordered map; painting a cell does O(log) block surgery on the four lines through it (one per direction) — splitting the old colour's block and merging the new colour's — and adjusts the global total by the F-differences. Verified on the sample and against from-scratch scoring on random small instances.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test cases) is available under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
