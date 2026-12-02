# NP1811 鋪設道路 (Paving the Road)

Source: CSP-JS-and-NOIP group, NP1811. (The problem statement is © China Computer Federation.)
Problem page: https://judge.hkoi.org/task/NP1811 — file I/O: `road.in` / `road.ans` (note: the output file is `road.ans`, **not** `road.out`). Limits: 1 s, 512 MB.

## Problem

A road of $n$ regions has initial subsidence depths $d_1, \dots, d_n$. Each day, choose a contiguous interval $[L, R]$ whose regions are all still non-zero, and decrease every depth in it by 1. Find the minimum number of days to bring every depth to 0. ($n \le 10^5$; $0 \le d_i \le 10^4$.)

Sample 1: `4 3 2 5 3 5` → 9. Sample 2 is download-only (`road/road2.in` / `road/road2.ans`) and was not checked.

## Answer

The zero rule means an interval can never cross a region that has already reached 0, so the road splits at zeroes and each maximal non-zero segment is independent. Within a segment the greedy count is forced: the answer is

$$d_1 + \sum_{i=2}^{n} \max(0,\ d_i - d_{i-1})$$

(with the convention that the formula already handles zeroes correctly, since a rise from 0 contributes the full new depth). Reason: region $i$ must be covered by at least $\max(0, d_i - d_{i-1})$ intervals that start at $i$, and covering exactly those starts is always feasible. $O(n)$.

Verification: sample 1 gives 9; a BFS brute force over all interval choices on 200 tiny random depth vectors agreed with the formula every time.
