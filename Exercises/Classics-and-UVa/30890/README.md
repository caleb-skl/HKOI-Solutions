# 30890 — Maze II

Source: https://judge.hkoi.org/task/30890 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

You are in a maze of size N × M, laid out in a grid with cells numbered (row, column), (0, 0) at the bottom left. There are T treasures hidden in some cells of the maze. You start from the cell (0, 0) and you have to reach the cell (N−1, M−1). At each step you can move to any of the four neighbouring cells (up, down, left, right), staying within the maze; each step costs 1. Determine the minimum cost required to reach the exit while collecting at least S treasures.

## Input

The first line contains three integers N, M, S: the number of rows (1 ≤ N ≤ 10), the number of columns (1 ≤ M ≤ 10), and the number of treasures to collect. After that there are T lines, each containing two integers X, Y, the coordinates of the i-th treasure. (The value of T is not given in the input; the treasure lines run until the next test case's first line or the end of input.)

## Output

Print the minimum cost required to reach the exit while collecting at least S treasures.

## Samples

Sample 1 input:
```
4 4 4
2 0
2 1
2 2
0 2
```
Sample 1 output:
```
10
```

Sample 2 input:
```
4 4 2
2 0
2 1
2 2
0 2
```
Sample 2 output:
```
6
```

## Notes

There are no walls: the cost of a route is its length in steps, and the problem is the shortest walk from (0, 0) to (N−1, M−1) visiting at least S of the treasure cells (revisits allowed). The archived program runs Dijkstra over (cell, set of collected treasures). The statement's remark that "the cost of visiting a treasure cell does not require any cost" contradicts the samples — Sample 1's 10 is the plain step count of the route (0,0)→(0,2)→(2,2)→(2,0)→(3,3) = 2+2+2+4 — so every step costs 1, including steps into treasure cells. Problem setter: Syed Monowar Hossain (as credited on the page).

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task used under fair use as a license was not specified (as stated on the judge; statement © UVa Online Judge organizer).
