# E4531 — Choose a Diagonal

Source: https://judge.hkoi.org/task/E4531 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given a square N × N numeric grid and a letter, print the numbers along the chosen diagonal from top to bottom: 'M' means the main diagonal (grid[0][0], grid[1][1], …) and 'O' means the anti-diagonal (grid[0][N−1], grid[1][N−2], …). (Note: this page's variant changed between loads on 28 Nov 2026 — an earlier load used the letter 'D' for the main diagonal, and that version's sample output contradicted its own explanation. The archived program accepts 'M' or 'D' for the main diagonal and follows the consistent version's rule.)

## Input

Line 1: N, the size of the grid. Then N lines, each with N space-separated integers. Last line: a letter, 'M' or 'O'.

## Output

Print N space-separated integers: the values along the chosen diagonal, from top to bottom.

## Constraints

- 1 ≤ N ≤ 10
- Each grid value is between -10^9 and 10^9

## Samples

### Sample 1

Input:
```
4
1 2 3 4
5 6 7 8
9 10 11 12
13 14 15 16
M
```

Output:
```
1 6 11 16
```

### Sample 2

Input:
```
3
0 1 2
3 4 5
6 7 8
O
```

Output:
```
2 4 6
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
