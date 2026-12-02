# M2242 Natural Disaster

Source: [HKOI Online Judge — M2242](https://judge.hkoi.org/task/M2242) · Function task: implement `check_validity(N, M, Q, X, Y, W, U, V)`, which decides for each of Q rescue plans whether it can be carried out. No stdin/stdout in the solution. Time limit 1.000 s, memory 256 MB.

## Problem

Byteland has N cities (1 ≤ N ≤ 2×10⁵) joined by M roads (N−1 ≤ M ≤ 2×10⁵, no two roads joining the same pair of cities; the graph is connected). Road i connects cities X_i and Y_i and may be traversed at most W_i times (1 ≤ W_i ≤ 10⁹). There are Q plans (1 ≤ Q ≤ 2×10⁵); plan j asks the rescue team to start at U_j, travel by some roads to V_j, and then travel back to U_j (U_j ≠ V_j). Every traversal of a road consumes one of its W_i allowed traversals, and a road whose allowance is exhausted cannot be used. The roads are restored to their initial state at the start of every plan, so the plans are independent. Return a vector A with A[j] = 1 if plan j is possible, and 0 otherwise.

## Sample

N = 3, M = 2, Q = 2; X = [1, 2], Y = [2, 3], W = [1, 2]; U = [1, 2], V = [3, 3]. The answer is [0, 1]: for trip 0, going 1→3 uses road 0 (allowance 1) and road 1, leaving road 0 exhausted, so there is no way back to city 1; for trip 1, road 1 (allowance 2) can be used once in each direction between cities 2 and 3.

## Answer

[solution.cpp](solution.cpp) — A round trip is two U–V paths (outward and return) whose combined use of road i is at most W_i. Two paths use any single road at most twice, so only min(W_i, 2) matters, and feasibility is exactly a U–V flow of value 2 with capacities min(W_i, 2). By the max-flow/min-cut theorem, the plan fails iff some U–V cut has capacity < 2; since every capacity is at least 1 and the graph is connected, such a cut is a single road of capacity 1 whose removal separates U from V — a bridge with W_i = 1. The solution therefore finds all bridges with an iterative Tarjan lowlink DFS (an explicit stack, so a path graph of 2×10⁵ cities cannot overflow the call stack), builds a DSU over all roads except the W_i = 1 bridges, and answers A[j] = 1 iff U_j and V_j end up in the same component. Total time O(N + M + Q).

Testing: the sample returns [0, 1]. Against a Dinic max-flow ground truth (capacities min(W_i, 2), requiring flow 2) run for every ordered pair of cities, all answers match on 600 random connected graphs with N ≤ 12 and W_i ∈ {1, 2, 3, 10⁹} (30,566 plans checked). Edge cases behave as forced: a tree with all W_i = 1 makes every plan impossible, a tree with all W_i ≥ 2 makes every plan possible, and a cycle with all W_i = 1 has no bridges so every plan is possible. A path graph and a random graph at N = M = Q = 2×10⁵ are each answered in about 0.1 s.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
