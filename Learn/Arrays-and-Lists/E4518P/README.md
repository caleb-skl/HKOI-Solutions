# E4518P — Character Grid Input (Python)

Source: https://judge.hkoi.org/task/E4518P · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Read a grid of characters: H, W, then H rows, each a string of W characters with no spaces. Then, given a 1-based row R and column C, output the character stored at that position.

## Input

Line 1: H and W. Then H lines, each a string of W characters. Last line: R and C, the 1-based row and column.

## Output

Output a single character: the character stored at row R, column C.

## Constraints

- 1 ≤ H, W ≤ 10
- 1 ≤ R ≤ H
- 1 ≤ C ≤ W

## Samples

### Sample 1

Input:
```
3 3
###
#.#
###
2 2
```

Output:
```
.
```

### Sample 2

Input:
```
2 5
HELLO
WORLD
1 5
```

Output:
```
O
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
