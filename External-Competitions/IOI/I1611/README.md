# I1611 — Detecting Molecules

Source: https://judge.hkoi.org/task/I1611 · Time limit: 1.000 s · Memory limit: 1024 MB

## Problem

There are n molecules with weights w_0 … w_{n−1}. Given integers l and u, find a subset of the molecules whose total weight is between l and u inclusive, if such a subset exists. It is guaranteed that u − l ≥ w_max − w_min, where w_max and w_min are the maximum and minimum weights. (The guarantee does not by itself ensure that a suitable subset exists.)

## Input

The first line contains three integers n, l, u. The second line contains n integers w_0 … w_{n−1}.

## Output

If there is no subset with total weight in [l, u], output a single integer 0. Otherwise output the number of molecules in the subset on the first line, and their (0-based) indices, separated by spaces, on the second line. Any valid subset is accepted.

## Samples

Sample 1 input:
```
4 15 17
6 8 8 7
```
Sample 1 output:
```
2
1 3
```
Sample 2 input:
```
4 14 15
5 5 6 6
```
Sample 2 output:
```
0
```
Sample 3 input:
```
4 10 20
15 17 16 18
```
Sample 3 output:
```
1
0
```

## Constraints

1 ≤ n ≤ 100000; 0 ≤ l ≤ u ≤ 10^18; 0 ≤ w_i ≤ 10^9; u − l ≥ w_max − w_min. Subtasks: (1) 7 pts, n ≤ 100; (2) 13 pts, n ≤ 10000; (3) 21 pts, n ≤ 50000, w_i ≤ 10^6; (4) 27 pts, n ≤ 100000, w_i ≤ 10^6; (5) 32 pts, no additional constraints.

## Notes

The archived program sorts the molecules by weight and scans with two pointers: under the gap guarantee, whenever any subset has total weight in [l, u], some set of consecutive molecules in the sorted order does too, and the scan finds one (verified against brute-force subset enumeration on random instances satisfying the guarantee). One stray line on the page: the output section says "Print a blank line after each test case", although the input describes a single test case with no test-case count; the archived program prints no blank line. The page's footer: "Copyright IOI 2016 organizer. Licensed under the Creative Commons Attribution 3.0 Unported licence. The task statement may have been modified."

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Copyright IOI 2016 organizer. Licensed under the Creative Commons Attribution 3.0 Unported licence (as stated on the judge).
