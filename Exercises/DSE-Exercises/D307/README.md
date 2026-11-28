# D307 — King movement

Source: https://judge.hkoi.org/task/D307 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

In chess, the king can move one square in any direction (horizontal, vertical and diagonal). Given the start square and the end square, find the minimum number of moves needed for the king to move from the start square to the end square — the Chebyshev distance, max of the file difference and the rank difference.

## Input

One line: two strings separated by a space, the start square and the end square; each is a lowercase letter 'a'–'h' followed by a digit '1'–'8'.

## Output

Output the minimum number of moves.

## Constraints

- No constraints are stated on the page

## Samples

### Sample 1

Input:
```
a3 e6
```

Output:
```
4
```

### Sample 2

Input:
```
a1 a1
```

Output:
```
0
```

### Sample 3

Input:
```
g8 d2
```

Output:
```
6
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
