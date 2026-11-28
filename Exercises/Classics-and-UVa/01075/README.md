# 01075 — Sokoban

Source: https://judge.hkoi.org/task/01075 · Time limit: 1.000 s · Memory limit: 64 MB

## Problem

The objective of the game is to cover the target squares with boxes. You can push one box at a time only and you can only move step by step towards the four directions. You must not walk through a wall or a box. (If you do not know how to play Sokoban, Google Search please.)

## Input

The input map is a 9x9 maze. The given maze must be surrounded by walls, that means, you can never get out of the maze. The first 9 lines of the input each contains 9 characters representing the map. '#' represents a wall, '.' represents a free square and 'X' represents a target square. The next line contains two space-separated positive integers r and c representing your initial position. The following line contains a positive integer N (N < 4), the number of boxes. The remaining N lines each contain two space-separated positive integers representing the position of a box.

## Output

The output contains only a single integer indicating the minimum number of steps required to cover all target squares with boxes. Assume that a solution always exists and that the number of target squares is equal to the number of boxes.

## Samples

Sample 1 input:
```
#########
#......##
#.#..#.##
#......##
##.....##
#.#..#.##
#X.X...##
#########
#########
3 5
2
7 5
7 3
```
Sample 1 output:
```
16
```

## Constraints

The map is 9 × 9; the number of boxes N satisfies N < 4.

## Notes

Two things are never stated on the page but are forced by the sample: the row/column coordinates are 1-based (with 0-based coordinates the box at (7, 5) would sit inside a wall row), and one "step" is one move of the player, including a move that pushes a box (the sample's 16 counts 14 walks and 2 pushes). The archived program runs a breadth-first search over (player position, set of box positions) states.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
