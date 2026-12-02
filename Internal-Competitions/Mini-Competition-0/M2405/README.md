# M2405 Bond Together

Source: [HKOI Online Judge — M2405](https://judge.hkoi.org/task/M2405) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · Mini Competition 0.

## Problem

Online: type-1 events add a clique on the interval [l, r]; type-2 events ask for the graph distance between two students (or −1). N, Q ≤ 3×10⁵.

Samples: two worked examples; the second's queries are between students 2 and 5 (answers −1, 2, 2).

## Answer

[solution.cpp](solution.cpp). The students within d friendships of x always form an interval, whose right end evolves independently by the greedy max-reach map F(p) = max(p, max{r_j : l_j ≤ p}); the distance is the number of F-iterations from x to reach y. Solved online by sqrt decomposition on time: past blocks' gatherings form a static set with binary lifting over gathering right ends (F evaluated by binary search plus prefix argmax), while the current block's gatherings (≤ 700) live in a Fenwick prefix-max structure; a query alternates lifted stretches of the old map with single combined steps whenever a block gathering can extend the reach. Verified against BFS brute force on random event sequences, including multi-block runs.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
