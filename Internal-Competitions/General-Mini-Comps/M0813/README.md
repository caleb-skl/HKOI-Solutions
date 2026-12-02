# M0813 Breaking Metal Chains

Source: [HKOI Online Judge — M0813](https://judge.hkoi.org/task/M0813) · Standard I/O · Time limit 2.000 s · Memory limit 256 MB.

## Problem

**Warning — the judge page rotates between two different statements under this title.** This archive implements the "Alice" variant (the one served last in the research session and the only self-consistent one; see Notes). Given a chain of L rings and target chain lengths a₁ ≤ … ≤ a_N (with Σaᵢ ≤ L), opening a ring removes it from its chain, and an opened ring can later be closed into a chain; one open-and-close pair counts as one operation. An unjoined ring counts as a chain of length 1. Print the minimum number of operations needed to obtain chains of exactly the given lengths.

Samples: L = 10, lengths 2 3 4 → `2`. L = 8, lengths 2 2 2 2 → `2` (the statement's worked example: open rings 3 and 6, giving segments 2, 2, 2 and two loose rings that join into the fourth 2-chain).

## Answer

[solution.cpp](solution.cpp). Opening k rings leaves at most k + 1 unopened segments and a pool of k opened rings. Some chain using ≥ 2 segments glued by rings is never optimal (dropping a segment from it lowers both the segment count and the ring count), so every target chain is either one segment with r ≥ 0 opened rings attached (0 ≤ r ≤ aᵢ − 1), or built from rings alone (r = aᵢ). Take the t smallest chains to be rings-only; with J = N − t segment chains, the rings used R ranges over [a₁ + … + a_t, Σaᵢ − J]. Feasibility for given R: k ≥ R, the unopened leftover Λ = (L − Σaᵢ) + R − k must be ≥ 0, and the J segment chains must fit the pieces — J ≤ k when Λ > 0, J ≤ k + 1 when Λ = 0. The best k for a given t is therefore J − 1 when R = J − 1 − (L − Σaᵢ) lies in the range (the Λ = 0 case), and otherwise max(J, a₁ + … + a_t) when some R in range reaches J − (L − Σaᵢ); the answer is the minimum over t. (Two natural simpler formulas fail: ignoring ring attachments to segments overcounts on L = 4, lengths 2 2 — true answer 1 — and ignoring the leftover-piece condition undercounts on L = 2, length 1 — true answer 1, not 0.) Verified against an exhaustive physical search (0–1 BFS over chain configurations, all moves: open, attach, join, pair rings) for every target multiset with L ≤ 8 (153 cases, 0 mismatches); both samples reproduce.

## Notes

The other variant served ("Doraemon": opening a ring splits a chain into two chains plus the opened ring; closing joins two chains of the same original chain) is internally inconsistent — both its samples violate ring conservation (L = 10 with lengths 2 4 7 needs 13 rings; L = 8 with 1 2 4 6 9 needs 22) — so it cannot be the intended problem and is not implemented. Following this archive's policy for rotating pages, the live-last, self-consistent variant is archived and the other documented here.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
