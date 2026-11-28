# C802 — Simple maze

Source: https://judge.hkoi.org/task/C802 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

A maze of H × W cells ('.' empty, '#' blocked) has its entrance at the north-west corner and its exit at the south-east corner. It is guaranteed that the exit can be reached from the entrance moving only east and south. Find the shortest path from the entrance to the exit, output as a string of steps: S (south) and E (east). Any shortest path has length H + W − 2, so it uses only E and S steps; when several shortest paths exist, output the lexicographically smallest one (E before S — as both samples show; see the Notes).

## Input

The first line contains two integers H and W, the height and the width of the maze. The next H lines describe the maze ('.' empty, '#' blocked). The north-west and south-east corners are empty.

## Output

Output the shortest path as a string of S and E steps.

## Samples

Sample 1 input:
```
6 7
.##....
..#.#..
#......
...#...
.###.##
...#...
```
Sample 1 output:
```
SESEEESSSEE
```

Sample 2 input:
```
3 3
...
...
...
```
Sample 2 output:
```
EESS
```

## Constraints

2 ≤ H, W ≤ 20.

## Notes

The page does not state a tie-break rule for multiple shortest paths. Both samples match the lexicographically smallest monotone path (prefer E whenever the east cell can still reach the exit): in the open 3 × 3 maze the answer is EESS rather than e.g. SESE, and the greedy E-first walk reproduces Sample 1's SESEEESSSEE exactly (verified). A reachability table is computed backwards from the exit, then the path is built greedily.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
