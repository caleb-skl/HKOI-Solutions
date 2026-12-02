# M0531 Josephus II Redux

Source: [HKOI Online Judge — M0531](https://judge.hkoi.org/task/M0531) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB.

## Problem

The inverse of M0512: given N (2 ≤ N ≤ 40,000) and the sequence of the N−1 eliminators ("killers") produced by the Josephus II game on an unknown family tree, reconstruct the tree. Print its N−1 edges, one per line as "A B" — direction and order are free, since "fon" means both father and son.

Sample: N=5, killers `5 1 1 5` → edges `1 4`, `1 3`, `2 5`, `1 5`.

## Answer

[solution.cpp](solution.cpp). Play the game backwards from the survivor, who is the last killer k_{N−1}. Maintain the tree Aᵢ of men alive after round i and re-insert round i's victim vᵢ with an edge to kᵢ. Two rules pin down vᵢ: **forced** — if kᵢ₋₁ is not yet in Aᵢ, then vᵢ = kᵢ₋₁ (a man must die after his last kill, and this is the last chance to include him); **otherwise** — vᵢ was the smallest leaf of Aᵢ₋₁, so it must be smaller than every other leaf of Aᵢ₋₁, and we take the *largest* still-unused label below that bound (the bound is the smallest leaf of Aᵢ other than kᵢ, or kᵢ itself when |Aᵢ| = 1), saving small labels for earlier rounds. Verified on 80 random trees: the recovered edge set equals the original exactly, and re-running the forward game on it reproduces the killer sequence. The sample reproduces.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
