# 01041 — Shortest Path

Source: https://judge.hkoi.org/task/01041 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given an undirected road map of N cities with road lengths, find a shortest path from a start city to a destination city (at least one exists). If there are several shortest paths, any one of them may be output.

## Input

The first line is N (2 ≤ N ≤ 1000). The second line contains the start city and the destination. Each following line describes a road: the two cities it connects and its integer length L (1 ≤ L ≤ 1000). The list is terminated by `0 0 0`. There is at most one road between any pair of cities; there are at most 50000 roads.

## Output

Two lines: the shortest path length, then the cities on the path in order, separated by single spaces.

## Samples

Sample 1 input:
```
5
1 5
1 2 1
2 3 5
3 4 7
3 5 2
4 5 10
0 0 0
```
Sample 1 output:
```
8
1 2 3 5
```

## Constraints

2 ≤ N ≤ 1000; 1 ≤ L ≤ 1000; at most 50000 roads; a path is guaranteed to exist.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
