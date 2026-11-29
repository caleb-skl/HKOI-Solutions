# AP153 Palembang Bridges

Source: [HKOI Online Judge — AP153](https://judge.hkoi.org/task/AP153) · APIO 2015 · Time limit: 2.000 s · Memory limit: 256 MB

## Problem

A river separates districts A and B. Each of N citizens has a home on one side and an office on the other side or the same side, at given positions along the river. Exactly K bridges (K is 1 or 2) may be built at any positions. A citizen whose home and office are on the same side walks directly, distance |S − T|. A citizen crossing the river walks to the bridge that suits them best, crosses it — the crossing itself adds 1 to the journey — and walks on: the journey is |S − x| + 1 + |x − T| for a bridge at x. Place the bridges to minimise the total walking distance of all citizens.

## Input

The first line contains K and N. Each of the next N lines contains P_i, S_i, Q_i, T_i: the side and position of the citizen's home, then of the office (sides are A or B; 0 ≤ S_i, T_i ≤ 1,000,000,000).

## Output

One integer: the minimum total walking distance.

## Samples

Input:
```
1 5
B 0 A 4
B 1 B 3
A 5 B 7
B 2 A 6
B 1 A 7
```
Output:
```
24
```

The same input with K = 2 gives output `22`.

## Subtasks

1. (8 points) K = 1, N ≤ 1000.
2. (14 points) K = 1, N ≤ 100000.
3. (9 points) K = 2, N ≤ 100.
4. (32 points) K = 2, N ≤ 1000.
5. (37 points) K = 2, N ≤ 100000.

## Answer

[solution.py](solution.py) — same-side citizens contribute |S − T| regardless, and each cross citizen pays the +1 crossing once whichever bridge is used. Writing a cross citizen's endpoints as l ≤ r, the rest of their journey is (r − l) + 2·dist(x, [l, r]), so the task is to minimise the sum of distances from the bridge points to the citizens' intervals. One bridge: a median of all endpoints is optimal. Two bridges: some optimum splits the citizens into two groups by interval midpoint, so prefix/suffix one-bridge costs give the best split. Verified on both samples and against brute-force bridge placement on 120 random small instances.

---
*Statement summarised from the task page. Copyright APIO 2015 Indonesia organizer. Task used under fair use as a license was not specified.*
