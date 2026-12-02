# M26CC Closest Pair

Source: [HKOI Online Judge — M26CC](https://judge.hkoi.org/task/M26CC) · Function task, C++20 only · Time limit 1.000 s · Memory limit 256 MB · ICPC Mode (Teams). The task page offers a downloadable template + sample grader + sample tests (zip); the signatures here follow the statement's description (`marathon(N, U, V)` returning a pair, `closest_pair(S)` provided by the grader) and may need adjusting to the template's exact spelling.

## Problem

A tree on N cities (3 ≤ N ≤ 500) has unknown positive road lengths (1 ≤ W ≤ 10⁶); the tree's edges (U, V) are given. Implement `marathon` to return any farthest pair of cities. Inside, `closest_pair(S)` may be called at most N−3 times: given a set S of ≥ 2 distinct cities it returns a closest pair within S under the true distances. The grader is not adaptive.

## Answer

[solution.cpp](solution.cpp). A farthest node from any node is a diameter endpoint, so run two "farthest leaf" tournaments over the leaf set. One comparison — which of x, y is farther from s — costs one query: with t = median(s, x, y) (computable from the topology alone), if t = x then y is farther and if t = y then x is farther (no query needed); otherwise query {t, x, y}: t lies on the x–y path, so d(x, y) = d(t, x) + d(t, y) and the returned closest pair is (t, the closer of x, y) — the other one is farther from s, since both distances share the prefix d(s, t). Ties are safe either way.

**Documented limitation:** the tournament uses at most 2(L−1) queries for L leaves, which can exceed the N−3 budget on leaf-heavy trees (a star is the worst case). The returned pair is always a true farthest pair — verified against a mock grader with adversarial tie-breaking on 300 random trees (worst excess over N−3 in those tests was 2) — but a budget-exact elimination rule was not found, so on the real judge this may be rejected for exceeding the query limit on some tests.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
