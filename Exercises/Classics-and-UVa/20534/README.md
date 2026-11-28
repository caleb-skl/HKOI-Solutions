# 20534 — Frogger

Source: https://judge.hkoi.org/task/20534 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Freddy Frog is sitting on a stone in the middle of a lake. Suddenly he notices that Fiona Frog is sitting on another stone. He plans to visit her, but the water is dirty and full of tourists' sunscreen, so he wants to avoid swimming and instead reach her by jumping. Unfortunately Fiona's stone is out of his jump range. Therefore Freddy considers using other stones as intermediate stops. To keep the jump distance as small as possible, he wants to find a route which minimises the largest jump distance. Find the minimal possible maximal jump distance.

## Input

The first line of each test case contains the number n of stones (2 ≤ n ≤ 200). The next n lines each contain two integers x_i, y_i (0 ≤ x_i, y_i ≤ 1000) representing the coordinates of stone #i. Stone #1 is Freddy's stone, stone #2 is Fiona's stone, and the other n − 2 stones are unoccupied.

## Output

For each test case, print the frog distance, corrected to three decimal places, on a single line.

## Samples

Sample 1 input:
```
2
0 0
3 4
```
Sample 1 output:
```
5.000
```

Sample 2 input:
```
3
17 4
19 4
18 5
```
Sample 2 output:
```
1.414
```

## Notes

This is the minimax-path problem (UVa 534): the answer is the smallest D such that stone 2 is reachable from stone 1 using jumps of length at most D. The archived program runs a minimax variant of Dijkstra (the cost of a path is its largest jump; relax by the minimum possible bottleneck). The page gives no termination rule for the test cases; the program reads cases until the input is exhausted (a 0 also stops it). Unlike the original UVa problem, this page asks for no "Scenario #i" headers — just the distance per case. Footer on the page: "Copyright UVa Online Judge organizer. Task used under fair use as a license was not specified."

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
