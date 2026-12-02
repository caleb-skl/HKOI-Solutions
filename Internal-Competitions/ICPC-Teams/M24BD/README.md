# M24BD Declaration Sorting

Source: [HKOI Online Judge — M24BD](https://judge.hkoi.org/task/M24BD) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · ICPC Mode (Teams).

## Problem

A "++++C" program consists of V variable declarations (numbered 1..V) and F function declarations (numbered V+1..V+F), with D dependencies "X depends on Y" (0 ≤ V, F ≤ 10⁵, 0 ≤ D ≤ 2×10⁵, X ≠ Y, duplicates allowed). Declarations may refer to each other in any order, but a program is impossible to evaluate if some variable's evaluation depends on itself: the program is invalid if and only if there is a cyclic dependency starting and ending at a variable declaration. A cycle consisting only of functions is fine (recursion). Print `Great` if the program is valid, otherwise `Please learn ++++C`.

Samples: `2 0 1 / 1 2` → Great; `1 2 3 / 1 2, 2 3, 3 2` → Great (the only cycle is function-only); `2 2 5 / 1 3, 3 4, 4 3, 4 2, 2 1` → Please learn ++++C.

## Answer

[solution.cpp](solution.cpp). A declaration lies on a directed cycle if and only if its strongly connected component has size at least 2 (self-dependencies are excluded by the input), so the program is invalid iff some SCC of size ≥ 2 contains a variable. Kosaraju's algorithm with iterative DFS finds the SCCs in O(V + F + D). Verified on all three samples, the empty program, and 300 random small graphs against per-variable reachability.

## Note on statement variants

This page does not always serve the same problem. On the first two loads of 30 Nov 2026 it instead showed a real-valued optimisation problem (sequences A and D, real numbers x₁ ≤ … ≤ xₙ, maximise a function f, print the maximum to 1e-6 or −1 if unbounded; recorded samples: A = −10 −1 0 5, D = 0 0 0 0 → −36, and A = 1 2 3, D = 0 1 2 → 0). That variant never reappeared in 18 further loads, and its defining formula for f was not captured, so it cannot be archived reliably; the solution above archives the Declaration Sorting variant, which was served on all subsequent loads and is self-consistent across its three samples.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
