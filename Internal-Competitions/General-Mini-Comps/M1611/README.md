# M1611 Alice and Geometry Problem

Source: [HKOI Online Judge — M1611](https://judge.hkoi.org/task/M1611) · Standard I/O.

## Problem

There are N squares with side lengths s_i and M rectangles with side lengths a_i × b_i (a_i < b_i). A square and a rectangle can be stuck together along a shared segment; the pair's perimeter is minimised when the shared segment is as long as possible, i.e. min(s, b), giving perimeter 4s + 2(a + b) − 2·min(s, b) and area s² + a·b. (The statement never prints this formula; it is the unique rule consistent with all sample queries.) Answer Q queries: given p, find the maximum area of a pair whose perimeter is at most p (0 if none).

Bounds: N, M, Q ≤ 10^5 (Q ≤ 10^6 in the last subtask); s_i, a_i, b_i ≤ 10^9; p ≤ 10^10.

## Answer

[solution.cpp](solution.cpp). For a fixed rectangle the perimeter is increasing in s, so its best square for any p is a predecessor query among the sorted squares. Rectangles are first pruned by 3D dominance (u = a + b, a·b, b): if u_1 ≤ u_2, a_1b_1 ≥ a_2b_2 and b_1 ≥ b_2, rectangle 1 is at least as good as rectangle 2 with every square. Then one of two exact methods is used, whichever is cheaper: generate all (perimeter, area) pairs of surviving rectangles × squares, sort them and build the skyline (prefix-max area) answered by binary search; or evaluate each query directly over the surviving rectangles (two predecessor cases: s ≤ b with perimeter 2(s + u), and s > b with perimeter 4s + 2a).

Validated against brute-force pair enumeration on 150 small random cases, and the two methods cross-checked against each other on 60 medium random cases (0 mismatches).

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
