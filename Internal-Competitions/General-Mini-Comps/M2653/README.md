# M2653 Tree Communication

Source: [HKOI Online Judge — M2653](https://judge.hkoi.org/task/M2653) · Time limit: 2.000 s · Memory limit: 256 MB · C++20 only

## Problem

Alice and Bob stand on different nodes of a tree with N nodes; neither knows the other's position. They take turns moving to an adjacent node, Alice first. Implement `int alice(int D, std::set<int> Adj, int p)` and `int bob(int D, std::set<int> Adj, int p)` in `solution.cpp`: Adj is the set of neighbours of the player's current node, and p is −1 on a player's first call, otherwise the distance between the two players after the other player's last move. Each call returns a node in Adj to move to, or −1 to end that player's movement (a player whose movement has ended is called again and must keep returning −1). The players must meet at the same node within 4N total moves.

Scoring: with K the total number of moves and D as below, s0 = 100 if K ≤ 6D; 97 if 6D < K ≤ 6D + 6; 450/(⌈K/D⌉ − 1) + 13 if 6D + 6 < K ≤ 30D; 25 if 30D < K ≤ 4N; 0 otherwise. The final score is 0.25 × s0 if either player failed to move on at least one turn, and s0 otherwise.

The page was observed in two versions. In one, the tree is general, N ≤ 10^5, and D is the tree's diameter; subtasks: (1) 5 pts, N ≤ 8; (2) 20 pts, N ≤ 64, D ≤ 5; (3) 35 pts, N ≤ 3000, D ≤ 5; (4) 40 pts, N ≤ 10^5. In the other (1.000 s / 1024 MB), the tree is binary, N ≤ 1000, Alice and Bob start at different leaves, and D is their initial distance; a single 100-point subtask. The interface, the worked example and the sample are the same in both.

## Sample grader

Input: a line with N and the two starting nodes, then the N−1 edges. Output: `Accepted: Number of moves: K, all rounds moving.` (or `... but some rounds not moving.`), or `Wrong Answer: Reason`.

## Samples

Input:
```
5 1 4
1 2
2 3
2 4
2 5
```
Output:
```
Accepted: Number of moves: 3, all rounds moving.
```

(The 3 moves are the sample solution's result; any meeting within 4N moves is accepted.)

## Answer

[solution.cpp](solution.cpp) — Alice moves once, to a neighbour, and then stays put (returning −1). With a stationary target, the distance p shown to Bob is exact, and Bob hunts by gradient: on a tree, stepping to a neighbour with smaller distance is always a step towards Alice, while a step that increases the distance is immediately undone and never repeated. Bob first identifies his starting node — he steps to a neighbour w1 and tries w1's neighbours until he stands on a node whose neighbour set equals his starting set (a twin leaf with the same neighbour set would be observationally identical) — then runs the pruned depth-first search. The total number of moves is at most about 3N, safely inside 4N, at the cost of the 0.25 factor because Alice stops moving. The strategy ignores D, so the same code serves both versions of the task. Verified with a local mock grader on 972 simulated games (paths, stars and random trees up to N = 400, all start pairs for small N, and both readings of the first call's p value): every game ended in a meeting, with at most 2.00 moves per node.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test cases) is available under a Creative Commons Attribution-ShareAlike 4.0 International licence.*
