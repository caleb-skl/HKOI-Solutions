# 20851 — Maze UVA

Source: https://judge.hkoi.org/task/20851 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

A maze is an n × n grid of cells, each free (".") or a wall ("O"), in mathematical coordinates: the origin is the lower-left cell, x increases to the right and y increases upwards. The southwestern-most cell is the start and the northeastern-most cell is the goal. A compass built into the maze points in one of the four cardinal directions and starts pointing north. Two kinds of action are available:

- Rotation: the compass rotates clockwise by 90 degrees, and all the walls in the maze move by 1 step in the direction in which the compass points.
- Move: move one step in the direction indicated by the compass (equivalently, the maze moves one step in the opposite direction relative to you).

All cells outside the maze are considered walls. Find the minimal number of actions needed to reach the goal from the start, or report 0 if it is impossible.

## Input

The input consists of multiple test cases. For each case, the first line contains a single integer n (1 ≤ n ≤ 8). The following n lines describe the maze row by row from north to south, each with n characters "O" or ".". The input is terminated by a case with n = 0.

## Output

For each case, output the minimal number of actions to reach the goal from the start. If it is impossible, output "0".

## Samples

Sample 1 input:
```
4
OO.O
...O
OO..
O..O
```
Sample 1 output (as shown on the page):
```
east
north
```

## Notes

The page's sample does not follow from its own statement: the Output section asks for a number of actions (or 0), but the sample output shows the words "east" and "north" (apparently one per test case, although only one maze is shown), and in the sample maze both the start cell (south-west) and the goal cell (north-east) are walls. The archived program implements the statement as written, with these readings of its ambiguities: a rotation first turns the compass 90° clockwise and then shifts every wall one step in the new compass direction; walls that would leave the board disappear (outside the maze is wall in any case); a rotation that would push a wall onto the player's cell is not possible; a move steps to the adjacent cell in the compass direction and is possible only if that cell is inside the board and free. It searches the state space (player cell, compass direction, wall configuration) breadth-first. Under these rules the sample maze is impossible (the player starts inside a wall) and the program outputs 0 for it. Footer on the page: "Copyright UVa Online Judge organizer. Task used under fair use as a license was not specified."

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
