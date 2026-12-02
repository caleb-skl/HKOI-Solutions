# M0611 Relocation

Source: [HKOI Online Judge — M0611](https://judge.hkoi.org/task/M0611) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB.

## Problem

A library moves M metres east (old library at 0, new at M). N workers walk at 1 m/s; a worker carrying a book walks east, an empty-handed one west. When a carrier meets an empty-handed worker, the book is handed over and both turn. A worker reaching the old library picks up a book (while any of the B unpicked books remain) and walks east; reaching the new library he drops the book and walks west. Given each worker's starting position xᵢ and whether he starts carrying (bᵢ), print the time until every book — carried and unpicked — is at the new library. (1 ≤ N, M ≤ 1000, 1 ≤ B ≤ 1,000,000.)

Samples: N=3, M=10, B=5, all workers at 0 empty-handed → `30`; N=2, M=5, B=1 with workers (2, carrying) and (3, empty) → `8`.

## Answer

[solution.cpp](solution.cpp). By the ants-on-a-plank argument the set of worker positions is unchanged if workers pass through each other instead of turning — and the book flow is unchanged too, since the eastbound trajectory always carries the book. So in the pass-through picture each worker simply bounces between the libraries: a book picked up at 0 is delivered exactly M seconds later, and a book carried initially by a worker at x arrives at M − x. Pickups are exactly the worker arrivals at 0: a worker starting empty first arrives at xᵢ, one starting with a book at 2M − xᵢ, and every 2M after that. The answer is max(last initial delivery, (time of the B-th arrival at 0) + M), the B-th arrival found by binary search over the merged arithmetic sequences. Verified against a faithful event simulation of the real meeting/handover process (exact rational arithmetic) on 40 random instances (0 mismatches); both samples reproduce.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
