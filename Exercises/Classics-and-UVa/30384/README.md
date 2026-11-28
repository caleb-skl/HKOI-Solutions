# 30384 — The Wall Pushers

Source: https://judge.hkoi.org/task/30384 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Find the shortest path from the start position (S) to any of the exits of a maze. You are allowed to move between two squares within the maze if they are adjacent and (1) there is no wall separating the squares, or (2) there is an inner wall between the squares, which may be pushed in the direction of movement. A wall can be pushed if there is no wall behind it. It is not allowed to push any wall that lies on the boundary of the maze. You may assume there exists at least one solution for each maze.

From the start position in the statement's figure it is possible to move north or east, but not west or south; moving north pushes the wall between (2, 3) and (2, 2) to the position between (2, 2) and (2, 1), after which moving north again is impossible because there is a wall north of (2, 1).

## Input

The maze description starts with a single line containing two integers x and y (1 ≤ x ≤ 6, 1 ≤ y ≤ 4), the start position in the maze. Next follow four lines with six integers each. These integers p (0 ≤ p ≤ 15) describe each square in the maze: p is the sum of 1 (if there is a wall west of the square), 2 (north), 4 (east) and 8 (south). Each inner wall is thus mentioned twice. Each opening in the boundary is considered an exit.

## Output

Output a single line with the minimum number of steps required to exit the maze.

## Samples

Sample 1 input:
```
2 3
10 2 10 10 2 6
3 12 11 14 9 4
13 15 3 6 15 13
14 11 12 9 14 11
```
Sample 1 output:
```
16
```

The page also prints a shortest step sequence for the sample: NESESEENNWNWWWWW (the final step leaves the maze).

## Notes

The archived program searches breadth-first over (player square, set of wall segments). Segments are the sides of squares; a segment on the boundary of the 6 × 4 maze can never be pushed, while an inner segment can be pushed in the direction of movement when the segment directly behind it is free — and the pushed wall may land on a boundary segment, closing that exit (the sample's printed path relies on this: its 7th step pushes the wall between (5, 4) and (6, 4) eastwards onto the eastern boundary of (6, 4)). Coordinates: x runs 1–6 west to east and y runs 1–4 from the first (northern) input line, as in the statement's worked example. The exiting step counts, as the sample's 16 confirms. Footer on the page: "Copyright UVa Online Judge organizer. Task used under fair use as a license was not specified."

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task used under fair use as a license was not specified (as stated on the judge; statement © UVa Online Judge organizer).
