# 20750 — 8 Queens Chess Problem

Source: https://judge.hkoi.org/task/20750 · Time limit: 4.000 s · Memory limit: 256 MB

## Problem

In chess it is possible to place eight queens on the board so that no one queen can be taken by any other. Write a program that will determine all such possible arrangements for eight queens given the initial position of one of the queens.

## Input

Input to your program will be two numbers separated by a blank. The numbers represent the square on which one of the eight queens must be positioned. A valid square will be represented; it will not be necessary to validate the input. To standardize the notation, assume that the upper left-most corner of the board is position (1,1). Rows run horizontally and the top row is row 1. Columns are vertical and column 1 is the left-most column. Any reference to a square is by row then column; thus square (4,6) means row 4, column 6.

## Output

Output from your program will consist of a one-line-per-solution representation. Each solution will consist of 8 numbers. Each of the 8 numbers will be the ROW coordinate for that solution. The column coordinate will be indicated by the order in which the 8 numbers are printed: the first number is the row of the queen in column 1, the second the row of the queen in column 2, and so on. Print the solutions in lexicographical order. (Do not submit the board matrices.)

## Samples

Sample 1 input:
```
1 1
```
Sample 1 output:
```
1 5 8 6 3 7 2 4
1 6 8 3 7 4 2 5
1 7 4 6 8 2 5 3
1 7 5 8 2 4 6 3
```

Sample 2 input:
```
8 8
```
Sample 2 output:
```
4 7 5 2 6 1 3 8
5 7 2 6 3 1 4 8
6 3 5 7 1 4 2 8
6 4 7 1 3 5 2 8
```

## Notes

This is UVa 750. The archived program places queens column by column (rows tried in increasing order, which yields the solutions in lexicographic order), forcing the given row in the given column, with the usual row/diagonal occupancy pruning. As a check, summing the number of solutions over all 64 choices of the fixed square gives 736 = 92 solutions × 8 queens. The page shows the two samples as separate tests; the program answers every pair of numbers in the input in turn. Footer on the page: "Copyright UVa Online Judge organizer. Task used under fair use as a license was not specified."

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
