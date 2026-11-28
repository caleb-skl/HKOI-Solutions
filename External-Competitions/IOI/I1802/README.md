# I1802 — Road Service

Source: https://judge.hkoi.org/task/I1802 · Time limit: 1.000 s · Memory limit: 256 MB (the limits are nominal — see below) · Languages on the judge: C++, C++11, C++14, C++17

## Problem

The I1802 page itself contains no statement; it says only "This task is identical to M1861 Road Service" and links to https://judge.hkoi.org/task/M1861. The statement below is M1861's.

A country has N cities and M roads. Roads connect pairs of cities; each road is two-way and has a length; there is at most one road between any pair of cities. The cities are numbered from 1 to N. The government has a list of K queries; each query is a pair of cities (S, T) and asks for the length of the shortest path between S and T after new roads are built. You may build new roads; the length of each new road must be equal to the minimum length L of an existing road. Choose the roads to build to minimise the total distance over all queries.

This is an **output-only** task: no program is run. For each input file `road.<i>.in` you produce an output file `road.<i>.out`.

## Input (per test file)

The first line contains three integers N, M, K. The next M lines each contain three integers A, B, L, describing a road between cities A and B of length L. The next K lines each contain a pair of integers S and T, the endpoints of the i-th query. Constraints: 1 ≤ N ≤ 500; 0 ≤ M ≤ N(N−1)/2; 1 ≤ L ≤ 10^6; 1 ≤ K ≤ 100000. The graph formed by the existing roads is connected.

## Output (per test file)

The first line contains a single integer R, the number of roads you want to build. The next R lines each contain a pair of integers X_j and Y_j (1 ≤ X_j, Y_j ≤ N), describing a new undirected road between cities X_j and Y_j.

## Scoring

Let W be the sum of the distances between the query pairs after the new roads are built, W_0 the same sum before any are built, and P the number of points for the test case. If the output is invalid the score is 0. Otherwise, with S = 1 − W/W_0, the score is min(P, P × 20^S). An output is invalid if it is larger than 2^24 bytes (16 MB), is not in the correct format, has R negative, or has a new road with X_j or Y_j outside 1..N.

## Samples

Sample 1 input:
```
4 3 3
1 2 1
2 3 1
3 4 1
1 3
2 4
1 4
```
Sample 1 output:
```
1
1 4
```
Sample 2 has the same input; its output is:
```
1
1 2
```

## Notes

The page's sample explanations are internally inconsistent: Sample 1 calls the original total distance 10 and the improved total 8 and then states S = 0, although 1 − 8/10 = 0.2; Sample 2, on the same input, computes S = 1 − 10/8 = −0.25, treating W_0 as 8 rather than 10. In fact the printed input gives W_0 = 7 (distances 2 + 2 + 3), and Sample 1's road brings W to 5. The output specification does not forbid building a road that already exists (Sample 2 does exactly that) and states no bound on R other than the 16 MB file-size limit. The archived program is a solver for the input format: it greedily adds, one at a time, the length-L road between query cities with the largest exact reduction in W (recomputed with Dijkstra), stopping when nothing improves; on the sample input it adds roads 1–3, 1–4 and 2–4, reducing W from 7 to 3. The page's footer (on M1861): "Copyright IOI 2018 organizer. Licensed under the Creative Commons Attribution 3.0 Unported licence. The task statement may have been modified."

## Answer

See [`solution.py`](./solution.py) in this folder. It reads one test file's data on stdin and writes a valid output file's content to stdout.

---
Copyright IOI 2018 organizer. Licensed under the Creative Commons Attribution 3.0 Unported licence (as stated on the judge).
