# 01059 — Number Order Puzzle

Source: https://judge.hkoi.org/task/01059 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

A board of 2 rows and 3 columns contains 5 numbers 1, 2, 3, 4, 5 and an empty site. A move is to move a number which is adjacent (horizontally or vertically, but not diagonally) to the empty site into the empty site. You may make several moves to reach the final arrangement:
```
1  2  3
4  5
```
What is the minimum number of moves to reach the final arrangement from the initial arrangement? Output the arrangement after each move.

## Input

It contains 2 lines, each line contains 3 integers. The integers of each line are separated by two blank spaces. The empty site is represented by a blank space.

## Output

Output the arrangement after each move. The output format is the same as the input. There is a blank line between two consecutive arrangements.

## Samples

Sample 1 input:
```
1  5  2
4     3
```
Sample 1 output:
```
1  5  2
4     3

1     2
4  5  3

1  2
4  5  3

1  2  3
4  5
```

## Constraints

The board is fixed at 2 rows × 3 columns with the numbers 1–5 and one empty site.

## Notes

The sample output prints FOUR arrangements for a 3-move solution: it includes the initial arrangement as well as the arrangement after each move, although the Output section only mentions the arrangements after each move. The archived program follows the sample and prints the initial arrangement first. The shortest sequence is found by breadth-first search over the 720 possible arrangements.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
