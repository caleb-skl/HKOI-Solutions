# AP152 Jakarta Skyscrapers

Source: [HKOI Online Judge — AP152](https://judge.hkoi.org/task/AP152) · APIO 2015 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

A building has N floors, numbered 0 to N−1, and M doges. Doge i is based at floor B_i and jumps exactly P_i floors per jump, up or down, never leaving the building. Doge 0 has news to pass to doge 1. Whenever a doge is on a floor, every doge based at that floor immediately learns the news and can carry it onward; handing over costs nothing. Find the minimum total number of jumps after which doge 1 learns the news, or −1 if it is impossible.

## Input

The first line contains N and M. Each of the next M lines contains B_i and P_i for doge i (0 ≤ B_i < N).

## Output

One integer: the minimum number of jumps, or −1.

## Samples

Input:
```
5 3
0 2
1 1
4 1
```
Output:
```
5
```

## Subtasks

1. (10 points) N ≤ 10, P_i ≤ 10, M is 2 or 3.
2. (12 points) N ≤ 100, P_i ≤ 100, M ≤ 2000.
3. (14 points) N ≤ 2000, P_i ≤ 2000, M ≤ 2000.
4. (21 points) N ≤ 2000, P_i ≤ 2000, M ≤ 30000.
5. (43 points) N ≤ 30000, P_i ≤ 30000, M ≤ 30000.

## Answer

[solution.py](solution.py) — Dijkstra over floors: when floor f is finalised with distance d, every doge based at f offers rides to f ± k·P_i at cost k, which is exactly the edge relaxation of the floor graph; the answer is the distance of floor B_1. Verified on the sample and against a Dijkstra over (doge, floor) states on 150 random small instances.

---
*Statement summarised from the task page. Copyright APIO 2015 Indonesia organizer. Task used under fair use as a license was not specified.*
