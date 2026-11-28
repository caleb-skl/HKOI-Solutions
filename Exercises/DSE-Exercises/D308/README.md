# D308 — Substrings

Source: https://judge.hkoi.org/task/D308 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

A substring T of S is formed by selecting consecutive characters in S. Find (1) the number of occurrences of T in S, counting overlapping occurrences by position, and (2) the maximum number of non-overlapping occurrences of T in S. For example, S = "ABABABA", T = "ABA" gives 3 occurrences but only 2 non-overlapping.

## Input

Two lines: S, then T. Both contain uppercase letters only.

## Output

Output the two answers on separate lines: the number of (possibly overlapping) occurrences, then the maximum number of non-overlapping occurrences.

## Constraints

- The lengths of S and T are between 1 and 50 inclusive

## Samples

### Sample 1

Input:
```
ABCDABC
ABC
```

Output:
```
2
2
```

### Sample 2

Input:
```
XYZX
DEF
```

Output:
```
0
0
```

### Sample 3

Input:
```
ABABABA
ABA
```

Output:
```
3
2
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
