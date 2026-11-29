# M2553 Walk of Life

Source: [HKOI Online Judge — M2553](https://judge.hkoi.org/task/M2553) · Time limit: 2.000 s · Memory limit: 256 MB · C++20 only (function task; template zip provided)

## Problem

The vertices of a triangular grid with N layers are the cells (r, c) with 0 ≤ c ≤ r ≤ N−1. Vertex (r, c) (not on the last row) is joined to (r+1, c) and (r+1, c+1), and (not last in its row) to (r, c+1); all edges are bidirectional. Each vertex carries a bracket B[r][c], `(` or `)`.

A walk from (Sr, Sc) to (Er, Ec) (revisits allowed) is a **walk of life** if the brackets along it form a regular bracket sequence, and an **almost walk of life** if appending some `)`s at the end would make it regular. Implement

```cpp
std::optional<std::vector<std::pair<int, int>>> construct_walk(int N, int Sr, int Sc, int Er, int Ec, char B[][N]);
```

(called once) returning a walk of life with at most 2×10^6 vertices, or std::nullopt if none exists. (The statement proves a walk of life with at most 2×10^6 vertices exists whenever one exists at all.) Partial scoring: if a walk of life exists, returning an almost walk of life scores 45% for that test; wrongly returning a walk when none exists scores 0.

## Sample grader

Input: N Sr Sc Er Ec, then N lines, line r containing the r+1 characters of row r. Output: `Impossible`, or `Possible`, K, and the K vertices of the returned walk, one per line.

## Samples

Input:
```
5 1 1 3 1
(
((
)()
))((
)(()(
```
Output (one valid answer; the page's example walk is (1,1), (2,1), (2,0), (3,1), giving (())):
```
Possible
4
1 1
2 1
2 0
3 1
```

Input:
```
5 4 4 0 0
(
((
)()
))((
)(()(
```
Output:
```
Impossible
```
(The end vertex (0, 0) holds `(`, but a regular bracket sequence ends with `)`.)

## Constraints

2 ≤ N ≤ 1000; (Sr, Sc) ≠ (Er, Ec). Subtasks: (1) 4 pts: N even, (Sr, Sc) = (0, 0), Er = N−1, brackets alternate by row; (2) 14 pts: almost all `(`, with `)` only at (Er, Ec), (Er+1, Ec), (Er+1, Ec+1); (3) 15 pts: as (2) plus `(` forced around the start; (4) 24 pts: a walk of life spelling ()()…() always exists; (5) 17 pts: `)` at (Er, Ec), (Er+1, Ec), (Er+1, Ec+1), other brackets arbitrary; (6) 26 pts: no additional constraints.

## Answer

[solution.cpp](solution.cpp) — exact breadth-first search over (vertex, balance) states: stepping onto `(` adds 1, onto `)` subtracts 1, the balance may never go below 0, and reaching (end, 0) gives the required walk, reconstructed through parent pointers and verified (endpoints, adjacency, bracket sequence) before being returned. The depth is capped at the statement's 2×10^6 bound, with a state budget as a guard for adversarial grids. A `#ifdef LOCAL_TEST` main implements the sample-grader format. Verified on both samples and against an independent balance-capped BFS on random small grids (existence verdicts and produced walks all agree).

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test cases) is available under a Creative Commons Attribution-ShareAlike 4.0 International licence.*
