# E3132 — Characters from Both Ends

Source: https://judge.hkoi.org/task/E3132 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given a word W of length L and an integer P, output the P-th character from the left (index P − 1) and the P-th character from the right (index L − P), on a single line separated by a single space. Positions are 1-based from each end.

## Input

Line 1: a word W. Line 2: an integer P.

## Output

One line: the left-counted character and the right-counted character, separated by a single space.

## Constraints

- 1 ≤ |W| ≤ 100
- English letters only
- 1 ≤ P ≤ L

## Samples

### Sample 1

Input:
```
abcdef
2
```

Output:
```
b e
```

### Sample 2

Input:
```
racecar
1
```

Output:
```
r r
```

### Sample 3

Input:
```
code
4
```

Output:
```
e c
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
