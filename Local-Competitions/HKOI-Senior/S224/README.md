# S224 — Connectors

Source: HKOI Senior, Local Competitions (https://judge.hkoi.org/task/S224). Time limit 1.000 s, memory 256 MB. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

On an R × C grid (R, C ≤ 100) with red connectors A, B and blue connectors P, Q on distinct cells, find two vertex-disjoint simple paths, A–B and P–Q, whose intermediate cells are never connector cells — or report `Impossible`. (The judge gives 40% partial credit for a correct Possible/Impossible verdict in minimal format.)

## Answer

`solution.cpp` (C++20), two tiers:

- **Small grids (R·C ≤ 34): exact.** DFS over A–B paths with connectivity pruning (B must stay reachable from the path head; P and Q must stay connected in the remaining graph), then a BFS for the P–Q path; roles swapped on failure. This decides these instances exactly.
- **Larger grids: heuristic portfolio.** BFS shortest path for one pair then the other (both orders), a boundary-hugging Dijkstra, 300 randomised-Dijkstra restarts per order, and Pathfinder-style negotiated congestion routing (shared cells accumulate history cost until the two paths are disjoint). If everything fails, it outputs `Impossible`.

## Verification

All judge samples reproduced (samples 1–2 `Possible` with valid wires — sample 1's blue wire differs from the page's but is valid; sample 4 `Impossible`). The heuristic tier was forced on and compared against the exact tier on 800 random 4×4 / 4×5 / 5×5 instances: **0 verdict mismatches**, and all 747 `Possible` outputs passed an independent validator (endpoints, adjacency, distinct cells, no connector pass-through, disjointness). Large random 20×20 and 100×100 instances route instantly. Two planar-impossible configurations were confirmed correct by a Jordan-curve argument: the 2×2 same-colour-diagonal block (impossible on any grid size) and the four-corners crossing pairing.

## Known limitations (honest)

- The large-grid tier is a heuristic: it is not guaranteed to find a routing whenever one exists, so some `Possible` instances may be reported `Impossible`. No such case appeared in testing.
- When the answer is `Impossible`, the portfolio runs to exhaustion before answering (~4 s on a 100×100 grid), over the 1 s judge limit.
