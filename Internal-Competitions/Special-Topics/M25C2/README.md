# M25C2 Tasksauthor

Source: [HKOI Online Judge — M25C2](https://judge.hkoi.org/task/M25C2) · Output-only task · Special Topics (APIO 2013).

## Problem

The roles are reversed: instead of solving a problem, write test data that separates two given programs. For each of 8 subtasks an input file `tasksauthorX.out` is required on which code A does **not** exceed its iteration counter of 1,000,000 while code B **does**. The score for a subtask is ⌊0.5 + S × min(T/F, 1)⌋, where F is the number of integers in the file and T a target size. Subtasks 1–6 use a shortest-path problem (V ≤ 300, total edges ≤ 5000, Q ≤ 10 queries, |w| < 10⁶, no negative cycle reachable from a query source); subtasks 7–8 use graph colouring (70 < V < 1000, 1500 < E < 10⁶). The committee's six C++ codes (ModifiedDijkstra, FloydWarshall, OptimizedBellmanFord, Gamble1, Gamble2, RecursiveBacktracking) are linked from the task page.

## Answer

The eight files are in this folder, produced by [generate.py](generate.py) and verified by running the committee's own codes on them — **70 of 100 points**:

| Subtask | A must pass | B must TLE | Design | Score |
|---|---|---|---|---|
| 1 | ModifiedDijkstra | FloydWarshall | empty graph, V = 101: Floyd's counter is exactly V³ = 1,030,301 | 3/3 |
| 2 | FloydWarshall | OptimizedBellmanFord | path 99→…→0 plus inert fillers, V = 100, E = 1050: Bellman-Ford runs all 99 iterations × 10 queries = 1,039,500; Floyd stops at exactly 10⁶ | 7/7 |
| 3 | OptimizedBellmanFord | FloydWarshall | same empty graph as subtask 1 | 8/8 |
| 4 | FloydWarshall | ModifiedDijkstra | acyclic "skip chain" (correction edges i→i−1, i→i−2, i→i−3 with weights −20121, −39836, −50577): Dijkstra re-relaxes ≈ 117,849 times per query × 10 queries | 3/17 |
| 5 | ModifiedDijkstra | OptimizedBellmanFord | the path trick at V = 300 with only 347 edges: 299 × 347 × 10 = 1,037,530 | 10/10 |
| 6 | OptimizedBellmanFord | ModifiedDijkstra | the same skip chain (Bellman-Ford stays at 318,600) | 3/19 |
| 7 | Gamble1 | RecursiveBacktracking | 14 isolated vertices before a 100-vertex tripartite block (1501 edges, χ = 3): ruling out X = 2 is retried under all 2¹⁴ prefix labellings | 11/11 |
| 8 | RecursiveBacktracking | Gamble2 | K₃₉,₃₉ minus 20 edges: bipartite, coloured with X = 2 at once (counter 3,041); Gamble2 TLEs on any input | 25/25 |

Subtasks 4 and 6 lose points only on file size (F = 821 against targets 157 and 143): every simple construction tried either settles each vertex once (priority-queue order defeats subset-sum blow-ups), or needs a negative cycle, which the constraints forbid. All eight files were also checked against the printed input constraints.

---
*Statement summarised from the task page. Copyright APIO 2013 organizer / Hong Kong Olympiad in Informatics Organizing Committee.*
