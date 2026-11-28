# C403 — Ball Collisions

Source: https://judge.hkoi.org/task/C403 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

There are N balls on an infinite line. The i-th ball starts at integer position X_i and moves at constant speed 1 in its initial direction D_i ∈ {L, R}. No two balls have the same starting position and initial direction. All balls have the same mass. When two balls meet, they have a perfectly elastic collision. Given T, output the positions of all N balls at time T in non-decreasing order.

## Input

The first line contains two integers N and T. The second line contains N integers X_1, ..., X_N. The third line contains a string D of length N consisting of 'L' and 'R', the initial direction of each ball.

## Output

Output N integers: the positions of the balls at time T in non-decreasing order.

## Samples

Sample 1 input:
```
5 4
5 3 3 6 1
RLRLR
```
Sample 1 output:
```
-1 2 5 7 9
```

## Constraints

1 ≤ N ≤ 2 × 10^5, 0 ≤ T ≤ 10^12; −10^9 ≤ X_i ≤ 10^9. No two balls share both starting position and direction.

## Notes

In a perfectly elastic collision of identical balls, the two balls simply exchange velocities — which is indistinguishable from the balls passing through each other. Since only the sorted positions are asked for (not which ball is where), the collisions can be ignored entirely: move every ball straight for time T and sort the results.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
