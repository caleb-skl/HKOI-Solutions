# 01043 — The Josephus Problem II

Source: https://judge.hkoi.org/task/01043 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

There are N people standing in a circle, numbered 0 to N-1. Josephus wants to find the last remaining person. The counting starts from person 0, going around the circle clockwise. In each step, K-1 people are skipped and the K-th person is killed. The counting restarts from the next person to the eliminated person, and repeats until only one person is left.

## Input

The first line contains two integers N and K, where N is the number of people in the circle (1 ≤ N ≤ 10000) and K is the counting parameter (1 ≤ K ≤ 1,000,000,000).

## Output

Output the index of the last remaining person.

## Samples

Sample 1 input:
```
5 2
```
Sample 1 output:
```
2
```

Sample 2 input:
```
3 4
```
Sample 2 output:
```
1
```

## Constraints

1 ≤ N ≤ 10000; 1 ≤ K ≤ 10^9.

## Notes

The judge page alternates between two versions of this statement. The other version numbers the people 1 to n, allows n up to 10^9, and asks for the last remaining person in that numbering; it is inconsistent with the samples (for n=5, k=2 the 1-based survivor would be 3, not 2; for n=3, k=4 it would be 2, not 1). The samples match the 0-based version above, which is the one archived here. The archived program uses the standard recurrence J(1) = 0, J(n) = (J(n-1) + K) mod n, with a batching shortcut that fast-forwards stretches where no wrap-around occurs, so it also stays fast for much larger N when K is small.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
