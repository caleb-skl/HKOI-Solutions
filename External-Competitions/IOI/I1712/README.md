# I1712 — Wiring

Source: https://judge.hkoi.org/task/I1712 · Time limit: 1.000 s · Memory limit: 1024 MB

## Problem

There are m + n connection points on a line, each coloured red or blue: m red points and n blue points at distinct integer coordinates. A wire connects a red point and a blue point; its length is the distance between them. A wiring scheme is valid if every connection point is connected by at least one wire. Find the minimum total length over all valid wiring schemes.

## Input

The first line contains two integers m and n. The second line contains m integers, the coordinates of the red points in increasing order. The third line contains n integers, the coordinates of the blue points in increasing order. All m + n coordinates are distinct.

## Output

Output one integer, the minimum total length of wires in a valid wiring scheme.

## Samples

Sample input:
```
4 5
1 2 3 7
0 4 5 9 10
```
Sample output:
```
10
```

## Constraints

1 ≤ m, n ≤ 100000; 0 ≤ coordinate ≤ 10^9. Subtasks: (1) 10 pts, m, n ≤ 5; (2) 10 pts, m, n ≤ 100, coordinates ≤ 1000; (3) 15 pts, among every 7 consecutive points there is at least one red and one blue point; (4) 20 pts, coordinates ≤ 10^6; (5) 25 pts, m, n ≤ 1000; (6) 20 pts, no additional constraints.

## Notes

The archived program merges the points in coordinate order into monochromatic blocks and runs a DP over the blocks: across each block boundary, the points covered there are a suffix of the left block and a prefix of the right block, paired in boundary order (extra points on one side all wire to the nearest point on the other side), and each block's points must be covered across its two boundaries together. This was verified against a brute-force minimum edge cover on random small instances. The page's footer: "Copyright IOI 2017 organizer. Licensed under the Creative Commons Attribution 3.0 Unported licence. The task statement may have been modified."

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Copyright IOI 2017 organizer. Licensed under the Creative Commons Attribution 3.0 Unported licence (as stated on the judge).
