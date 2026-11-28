# C401 — Clear the String

Source: https://judge.hkoi.org/task/C401 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

You are given a binary string S of length N. In one operation, you can perform the following any number of times: choose a consecutive pair of characters that is either "01" or "10", then remove both of them. Determine whether it is possible to make the string empty.

## Input

The first line contains a single integer N. The second line contains a binary string S of length N.

## Output

Output `Yes` if it is possible to make the string empty, or `No` otherwise.

## Samples

Sample 1 input:
```
6
011001
```
Sample 1 output:
```
Yes
```

Sample 2 input:
```
3
001
```
Sample 2 output:
```
No
```

## Constraints

1 ≤ N ≤ 2 × 10^5.

## Notes

Each removal deletes exactly one 0 and one 1, so equal counts are necessary. They are also sufficient: while the string is non-empty with equally many 0s and 1s, both characters occur, so some adjacent pair must be "01" or "10"; deleting it keeps the counts equal, and induction finishes the string.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
