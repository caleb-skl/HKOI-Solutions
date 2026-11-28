# I1413 — Game

Source: https://judge.hkoi.org/task/I1413 · Time limit: 1.000 s · Memory limit: 256 MB · Languages on the judge: C++, C++11, C++14, C++17, C++20, C, Pascal only

## Problem

There are N cities (numbered 0 … N−1), some connected by direct two-way flights. Mei-Yu will ask, about every pair of cities exactly once (R = N(N−1)/2 questions in total), "are cities x and y directly connected?" Jian-Jia answers each question immediately, and he may invent the network as the game progresses, choosing each answer based on the previous questions. Mei-Yu wins if, after some i < R answers, she can already infer whether or not travel between every pair of cities is possible (directly or indirectly); if she needs all R answers, Jian-Jia wins. Help Jian-Jia win by deciding his answers.

## Implementation

Implement two functions (include "game.h"): `void initialize(int N)`, called once first, and `int hasEdge(int u, int v)`, called once per question in the order Mei-Yu asks; return 1 if there is a direct flight between u and v, 0 otherwise.

## Examples

The page gives three examples with N = 4. In the first, the answers yes, yes, no, yes to (0,1), (3,0), (1,2), (0,2) already connect all four cities after round 4, so Jian-Jia loses. In the second, the answers no, no, no to (0,3), (2,0), (0,1) isolate city 0 after round 3, so Jian-Jia loses. In the third, the answers no, yes, no, yes, no, yes to (0,3), (1,0), (0,2), (3,1), (1,2), (2,3) leave the connectivity undecided until the final answer, so Jian-Jia wins.

## Constraints

Subtasks: (1) 15 pts, N = 4; (2) 27 pts, 4 ≤ N ≤ 80; (3) 58 pts, 4 ≤ N ≤ 1500.

## Notes

The archived program plays the standard winning strategy. Maintain the connected components ("groups") of the YES answers so far. A question inside one group is answered NO (the group is already connected by YES flights, so the NO cannot mislead her about connectivity). A question between groups A and B is answered NO unless every other pair between A and B has already been answered NO; in that case answer YES and merge the groups (a NO would complete an all-NO cut and prove the network disconnected). Two invariants make this win: a completed all-NO cut can never arise before the last question (its last-asked pair would have been answered YES), and the YES spanning tree can only be completed on the last question overall (when a group is formed, every pair inside it has already been asked — by induction on the merges). The strategy was verified exhaustively for N = 4 over all question orders and on random orders for N up to 8, checking after every proper prefix that both a connected and a disconnected completion remain consistent with the answers. The page's footer: "Copyright © IOI 2014 organizer. Licensed under the Creative Commons Attribution 3.0 Unported licence. The task statement may have been modified."

## Answer

See [`solution.py`](./solution.py) in this folder. It defines `initialize(N)` and `hasEdge(u, v)` over a module-level state.

---
Copyright IOI 2014 organizer. Licensed under the Creative Commons Attribution 3.0 Unported licence (as stated on the judge).
