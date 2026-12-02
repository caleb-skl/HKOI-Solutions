# M0621 Kill Note

Source: [HKOI Online Judge — M0621](https://judge.hkoi.org/task/M0621) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB.

## Problem

Among M club members sit N Killers (1 ≤ N ≤ 1000, N ≤ M ≤ 1,000,000), Killer i at list position pᵢ (given in ascending order). Every Killer copies the member list at one name per second, starting from the name after his own, wrapping around and skipping his own name at no time cost, and copies only while alive. A Killer whose name is written in another Killer's note dies 0.5 seconds after it is written. (The sample confirms only Killers' notes kill — a non-Killer neighbour would otherwise kill trivially.) Print the Killers' labels in death order, one per line; simultaneous deaths by smaller label first; a surviving Killer goes last.

Sample: N=3, M=10, positions 1 4 5 → `3`, `2`, `1` (Killer 2 finishes writing Killer 3's name at t=1; Killer 1 finishes Killer 2's at t=3; Killer 1 survives).

## Answer

[solution.cpp](solution.cpp). Only each pair's first write matters: Killer j first writes Killer i's name at time δ = (pᵢ − pⱼ) mod M ∈ [1, M−1]; if j is alive then, i dies at δ + 0.5, and if j is already dead he never writes anything again. Processing all N(N−1) first-write events in increasing time order — with writes at the same second simultaneous, so a Killer written at time t still completes his own name at t — yields every death. At most one Killer can survive (two survivors would have written each other), matching the statement's output rule. The statement's "0.5 second" sentence admits a second reading (death waits for the victim's current copy to finish), but the two readings always coincide because names complete at integer times. Verified against a second-by-second simulation on 80 random instances (0 mismatches); the sample reproduces.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
