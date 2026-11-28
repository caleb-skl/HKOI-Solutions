# 01035 — Patrol Area

Source: https://judge.hkoi.org/task/01035 · Time limit: 10.000 s · Memory limit: 256 MB

## Problem

A patrol robot moves on a map of mx × my locations with given heights. From its current location it can move to an adjacent location if the absolute height difference is at most h. Given the map, h and the starting position (x, y), determine which locations the robot can reach.

## Input

The first line consists of 5 integers mx, my, h, x and y (1 ≤ mx, my, x, y ≤ 1000, 1 ≤ h ≤ 100): mx and my are the size of the map, h is the maximum climbable height difference, and (x, y) is the starting location. The next my lines each contain mx integers (0 to 32000): the height of each location.

## Output

The output consists of my lines, each containing mx characters: `1` if the location can be reached by the robot, `0` if not.

## Samples

Sample 1 input:
```
5 5 2 3 3
1 2 3 5 6
8 4 5 6 3
5 7 3 6 3
5 4 6 7 2
2 4 6 8 2
```
Sample 1 output:
```
11111
01110
11110
11110
11110
```

## Constraints

1 ≤ mx, my ≤ 1000; 1 ≤ h ≤ 100; heights are between 0 and 32000. (Credits: LAW Wing Hei, 2003-03-15.)

## Notes

The page never defines "adjacent" or which of x, y is the row; the sample is consistent with 4-directional moves (up/down/left/right) and inconsistent with 8-directional moves (cell (row 2, col 5) would otherwise be reachable diagonally), and the archived program reads x as the column and y as the row, both 1-based — the sample's square map and central start cannot distinguish the x/y order.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
