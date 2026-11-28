# 30049 — Self-describing Sequence

Source: https://judge.hkoi.org/task/30049 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Solomon Golomb's self-describing sequence {f(1), f(2), …} is the only nondecreasing sequence of positive integers such that n appears f(n) times. The first few values are:

| n | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 | 11 | 12 |
|---|---|---|---|---|---|---|---|---|---|----|----|----|
| f(n) | 1 | 2 | 2 | 3 | 3 | 4 | 4 | 4 | 5 | 5 | 5 | 6 |

You will need to write a program that for a given n, calculates f(n).

## Input

The input consists of multiple test cases. Each case is an integer n (1 ≤ n ≤ 2000000000). The input will be terminated by n = 0.

## Output

The output for each test case is f(n) on a line by itself.

## Samples

Sample 1 input:
```
100
```
Sample 1 output:
```
21
```

Sample 2 input:
```
123456
```
Sample 2 output:
```
1684
```

## Notes

This is Golomb's sequence. Answering f(n) for n up to 2×10^9 directly is impossible term-by-term, but f(n) itself stays below a million in that range, so the archived program precomputes f up to a few million with the recurrence f(n) = 1 + f(n − f(f(n−1))), builds the run table (the first index at which each value appears, using the fact that value v occurs f(v) times) until the runs cover 2×10^9, and answers each query by binary search. Footer on the page: "Copyright UVa Online Judge organizer. Task used under fair use as a license was not specified."

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
