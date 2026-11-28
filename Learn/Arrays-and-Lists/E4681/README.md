# E4681 — Rectangular Transpose Coordinates

Source: https://judge.hkoi.org/task/E4681 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given the dimensions h and w of a grid, its transpose has w rows and h columns. Print the transposed dimensions, then for each cell of the transposed grid in row-major order print the source coordinates in the original grid: the cell at (output_row, output_column) in the transposed grid comes from (output_column, output_row) in the original. (The starter snippet shown on the page hard-codes the sample dimensions; the archived program reads the input.)

## Input

One line: h and w.

## Output

Line 1: w and h. Then w × h lines, each with source_row and source_column separated by a single space.

## Constraints

- 1 ≤ h, w ≤ 100

## Samples

### Sample 1

Input:
```
2 3
```

Output:
```
3 2
0 0
0 1
1 0
1 1
2 0
2 1
```

### Sample 2

Input:
```
1 1
```

Output:
```
1 1
0 0
```

### Sample 3

Input:
```
3 2
```

Output:
```
2 3
0 0
0 1
0 2
1 0
1 1
1 2
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
