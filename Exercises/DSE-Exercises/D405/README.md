# D405 — Buildings in Heung Shing

Source: https://judge.hkoi.org/task/D405 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Heung Shing is a grid of R rows and C columns; each cell is empty ('.') or a building ('#'). All buildings are the same height, so looking from one side, a building is visible only if no building in front of it blocks the view — in each row or column, only the first building from that side is visible. Count the buildings visible from the north, east, south and west. (The statement's picture did not render when the page was read; the samples below pin down the rule.)

## Input

Line 1: R and C. The next R lines are strings of length C made of '.' and '#'.

## Output

Output four integers, each on a separate line: visible from the north, the east, the south, and the west.

## Constraints

- 1 ≤ R, C ≤ 1000

## Samples

### Sample 1

Input:
```
5 6
..#.#.
.#..##
......
.##.#.
......
```

Output:
```
4
3
4
3
```

### Sample 2

Input:
```
4 3
.#.
...
.#.
.#.
```

Output:
```
1
3
1
3
```

### Sample 3

Input:
```
2 2
..
..
```

Output:
```
0
0
0
0
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
