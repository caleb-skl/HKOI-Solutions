# 32462 — Largest Rectangle in Histogram

Source: https://judge.hkoi.org/task/32462 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

A histogram is a polygon composed of a sequence of rectangular bars aligned at a common base line. All bars have equal widths but may have different integer heights. Given a histogram, compute the maximum area of all the possible rectangles that can be placed inside it. (It is not hard to prove that this area is always an integer.)

## Input

The first line contains N, the number of bars in the histogram (1 ≤ N ≤ 10^5). The following line contains N integers h_i, the height of the i-th bar from left to right (1 ≤ h_i ≤ 10^9).

## Output

Output a single integer on a single line — the area of the largest rectangle in this histogram.

## Samples

Sample 1 input:
```
3
2 2 2
```
Sample 1 output:
```
6
```

Sample 2 input:
```
5
3 2 1 2 3
```
Sample 2 output:
```
5
```

Sample 3 input:
```
6
1 2 3 4 5 6
```
Sample 3 output:
```
12
```

Sample 4 input:
```
7
1 2 3 4 3 2 1
```
Sample 4 output:
```
10
```

Sample 5 input:
```
10
2 1 2 1 1 2 1 2 2 1
```
Sample 5 output:
```
10
```

## Notes

The archived program uses the standard monotone-stack algorithm: for each bar, the widest rectangle of that bar's height extends to the nearest lower bars on either side, giving an O(N) pass. The prose of the statement lists seven bar heights (2, 3, 1, 7, 1, 3, 5) while its diagrams show six bars (2, 3, 1, 7, 3, 5); the worked rectangle areas match the six-bar diagram. All five samples check out against their inputs.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
