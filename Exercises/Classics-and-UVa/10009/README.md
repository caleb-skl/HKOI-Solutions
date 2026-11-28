# 10009 — Filling Hexagons

Source: https://judge.hkoi.org/task/10009 · Time limit: 2.000 s · Memory limit: 64 MB

## Problem

Figure 1 shows a lattice formed by 19 hexagons. There are totally 19! ways to fill the numbers 1 to 19 into these 19 hexagons. By adding all numbers which are in a line, we will have 15 sums as illustrated in the figure.

It is easy to see that there is only one way to fill the hexagons that gives the same sum series as in the figure. Since the maximal 3 numbers should be filled in the line which have the sum 54 and so on, the hexagons can be uniquely filled. Nonetheless, given the sum series, it is not always possible to recover the filling pattern of the hexagons because there are multiple ways to fill the hexagons that give the same sum series. For example, the figure below illustrated two such filling patterns.

You are now required to write a program to determine the number of possible ways to fill the hexagons that give the same sum series as the input hexagons.

The 19 positions are numbered 1–19 in columns of 3, 4, 5, 4, 3 from left to right: column 1: 1, 4, 8; column 2: 2, 5, 9, 13; column 3: 3, 6, 10, 14, 17; column 4: 7, 11, 15, 18; column 5: 12, 16, 19. The 15 lines are the 5 columns, the 5 north-east diagonals {1, 2, 3}, {4, 5, 6, 7}, {8, 9, 10, 11, 12}, {13, 14, 15, 16}, {17, 18, 19}, and the 5 south-east diagonals {3, 7, 12}, {2, 6, 11, 16}, {1, 5, 10, 15, 19}, {4, 9, 14, 18}, {8, 13, 17}. (For the identity filling these give the figure's sums: columns 13, 29, 50, 51, 47; north-east 6, 22, 50, 58, 54; south-east 22, 35, 50, 45, 38.)

## Input

The input contains 19 integers, a_1, a_2, …, a_19. They are the numbers filled in the hexagons with labels 1 to 19 respectively as in Figure 1. The input is a permutation of 1 to 19.

## Output

Output the number of possible ways to fill the hexagons that give the same sum series as the input hexagons.

## Samples

Sample 1 input:
```
1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16 17 18 19
```
Sample 1 output:
```
1
```

Sample 2 input:
```
10 7 13 11 1 15 4 14 17 18 9 19 2 16 6 12 8 5 3
```
Sample 2 output:
```
1
```

## Notes

The archived program computes the 15 line sums of the input filling, then counts all permutations of 1–19 reproducing them by backtracking: cells are filled in an order chosen so that lines complete as early as possible ({1, 2, 3} first, then the rest of the {3, 7, 12} diagonal, and so on), and after each placement every affected line must either be complete with exactly its target sum or still be able to reach it — checked exactly when one or two cells of the line remain, and by the smallest/largest sums formable from the still-unused numbers otherwise. The two filling patterns in the page's Figure 2 have the same sum series as each other, so for either of them as input the count is at least 2.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
