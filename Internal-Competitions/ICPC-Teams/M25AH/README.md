# M25AH Hop on all the Double-Deckers!

Source: [HKOI Online Judge — M25AH](https://judge.hkoi.org/task/M25AH) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · ICPC Mode (Teams).

## Problem

N stops (N ≤ 100), M routes (M ≤ 20); route i visits C_i distinct stops in order and runs both ways, each hop between adjacent stops taking 1 minute, with no waiting or transfer time. Route i is served by bus model D_i only (K ≤ 10 models, every model used by some route). Starting at stop 1, can you ride every model at least once (traverse at least one edge of a route of that model) and be back at stop 1 within T minutes (T ≤ 100)? Output `Yes` or `No`.

Samples: two routes over stops {1,2,3} and {1,2,4} with T=3 → Yes (1→2 on model 1, 2→1 on model 2, total 2). Routes 1–2 (model 1) and 1–3 (model 2) with T=3 → No (needs 4 minutes).

## Answer

[solution.cpp](solution.cpp). Breadth-first search over states (stop, bitmask of models ridden): at most 100 × 2¹⁰ states, edges from the route adjacencies (each route contributes its consecutive stop pairs in both directions, labelled with its model's bit). The answer is Yes iff (stop 1, full mask) is reached within T steps. Verified on the samples and 300 random small instances against an independent BFS.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
