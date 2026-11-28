# I1412 — Wall

Source: https://judge.hkoi.org/task/I1412 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

There are N columns, numbered 0 to N−1, all initially of height 0. There are K phases. In each phase you are given op, L, R, H: if op = 1 (adding), every column i with L ≤ i ≤ R is raised to at least H (height[i] = max(height[i], H)); if op = 2 (removing), every column i with L ≤ i ≤ R is lowered to at most H (height[i] = min(height[i], H)). Output the final height of every column after all K phases.

## Input

The first line contains N and K (in the samples they are printed on separate lines; the values are whitespace-separated either way). Each of the next K lines contains op L R H.

## Output

N lines, the final height of each column in order.

## Samples

Sample 1 input:
```
10
3
1 3 4 91220
1 5 9 48623
2 3 5 39412
```
Sample 1 output:
```
0
0
0
39412
39412
39412
48623
48623
48623
48623
```
Sample 2 input:
```
10
6
1 1 8 4
2 4 9 1
2 3 6 5
1 0 5 3
1 2 2 5
2 6 7 0
```
Sample 2 output:
```
3
4
5
4
3
3
0
0
1
0
```

## Constraints

(1) 7 pts: N, K ≤ 100, H ≤ 100. (2) 12 pts: N, K ≤ 2,000, H ≤ 100,000. (3) 14 pts: N, K ≤ 100,000, H ≤ 100,000. (4) 22 pts: N, K ≤ 500,000, H ≤ 100,000. (5) 30 pts: N ≤ 2,000,000, K ≤ 500,000, H ≤ 100,000. (6) 15 pts: as (5).

## Notes

The archived program uses a segment tree with a composable clamp tag: each node stores the segment minimum and maximum and a pending tag (lo, hi) meaning every value v becomes min(max(v, lo), hi); both operations are range clamps (op 1 clamps below at H, op 2 clamps above at H). It reproduces both samples and was verified against naive simulation on random small cases. The page's footer: "Copyright © IOI 2014 organizer. Licensed under the Creative Commons Attribution 3.0 Unported licence. The task statement may have been modified."

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Copyright IOI 2014 organizer. Licensed under the Creative Commons Attribution 3.0 Unported licence (as stated on the judge).
