# M0523 Matty's Blocks

Source: [HKOI Online Judge — M0523](https://judge.hkoi.org/task/M0523) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB.

## Problem

Stacks of blocks stand on a K×K table (K ≤ 8, stack heights ≤ 8). Given the front view (K column maxima) and the right-side view (K row maxima) of a building, and guaranteed that at least one building fits both views, print the fewest possible total number of blocks N and the most possible M, space-separated.

Samples: K=4, front `2 0 3 1`, side `1 1 2 3` → `7 17`; K=1, front `1`, side `1` → `1 1`.

## Answer

[solution.cpp](solution.cpp). Most: setting every stack to min(row max, column max) attains both views, so M = Σ min(Sᵢ, Fⱼ). Fewest: a stack covering row i's maximum has height exactly Sᵢ, one stack of height v can cover one row needing v and one column needing v, and heights never interact, so the minimum is Σ_v v · max(#rows with S = v, #columns with F = v). Verified against full enumeration of all height matrices for K ≤ 3 on 40 random instances; both samples reproduce.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
