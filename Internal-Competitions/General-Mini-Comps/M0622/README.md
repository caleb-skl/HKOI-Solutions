# M0622 Tribes

Source: [HKOI Online Judge — M0622](https://judge.hkoi.org/task/M0622) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB.

## Problem

Each of N residents (1 ≤ N ≤ 50000) belongs to the Tribe of Truth (always truthful) or the Tribe of Falsity (always lying). Resident i states "resident Xᵢ belongs to tribe Zᵢ" (Zᵢ = 1 for Truth, 0 for Falsity). Print the maximum possible number of Truth-tribe residents over all assignments consistent with every statement, or −1 if no consistent assignment exists.

Samples: statements (2,0) (1,0) (3,1) (3,1) (4,0) for N = 5 → `3` (e.g. residents 1, 3, 4 truthful); N = 1 with the statement (1,0) → `-1`.

## Answer

[solution.cpp](solution.cpp). Writing tᵥ = 1 for Truth, resident i's statement is true iff t_{Xᵢ} = Zᵢ, and consistency requires tᵢ to equal that truth value, i.e. tᵢ ⊕ t_{Xᵢ} = 1 ⊕ Zᵢ — a parity constraint handled by a disjoint-set union with parity. A contradiction gives −1; otherwise each component has exactly two assignments (flip or not), and the answer sums the larger Truth count of the two over all components. Verified against exhaustive 2^N assignment search on 120 random instances (0 mismatches); both samples reproduce.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
