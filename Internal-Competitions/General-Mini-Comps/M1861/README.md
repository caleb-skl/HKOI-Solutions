# M1861 Road Service

Source: [HKOI Online Judge — M1861](https://judge.hkoi.org/task/M1861) · Output-only (six downloadable input files).

## Problem

Given a tree, add exactly K extra edges (joining any pairs of vertices) so as to minimise W, the sum of shortest-path distances over all unordered pairs of vertices in the augmented graph. Each input file gives N, K, a target W0 and the N − 1 tree edges. The score for a case is min(10, 10 × 20^(1 − W/W0)).

## Answer

[solution.cpp](solution.cpp) is the heuristic solver used to produce the outputs: it starts from hub-style constructions and improves them by simulated annealing over portal swaps, endpoint relocations and endpoint slides, evaluating W exactly (all-pairs BFS sums) for each candidate move. The six output files are the best results found, each verified independently (exactly K edges, valid endpoints, W recomputed from scratch):

| Case | N | K | W0 | W achieved | Score |
|------|---|---|----|-----------|-------|
| road1 | 20 | 4 | 512 | 512 | 10.00 |
| road2 | 1000 | 100 | 2,650,000 | 2,780,535 | 8.63 |
| road3 | 1000 | 300 | 1,755,000 | 2,200,954 | 4.67 |
| road4 | 1000 | 100 | 2,900,000 | 3,135,165 | 7.84 |
| road5 | 1000 | 100 | 2,690,000 | 2,922,560 | 7.72 |
| road6 | 1000 | 300 | 1,745,000 | 2,230,499 | 4.35 |

Total ≈ 43.2 / 60. road1 reaches W = W0 exactly (full marks).

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
