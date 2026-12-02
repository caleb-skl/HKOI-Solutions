# M0512 Josephus II

Source: [HKOI Online Judge — M0512](https://judge.hkoi.org/task/M0512) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB.

## Problem

N men (2 ≤ N ≤ 40,000) are related by N−1 father–son pairs forming a tree. A man's "fons" are his father and sons — his tree neighbours. A man with exactly one fon still in the game is a "poor man". Each round, the poor man with the smallest label is eliminated by his only remaining fon. Print the eliminator ("killer") of each of the N−1 rounds, one per line.

Sample: N=5 with pairs 5-2, 1-3, 1-4, 1-5 → killers `5 1 1 5`.

## Answer

[solution.cpp](solution.cpp). Simulate with remaining-degree counts and a min-heap of poor men (degree exactly 1), with lazy deletion of stale entries: pop the smallest poor man, record his sole living neighbour as the killer, remove him, and push the neighbour if its degree drops to 1. O(N log N). Verified against a naive recompute-everything simulation on 60 random trees; the sample reproduces.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
