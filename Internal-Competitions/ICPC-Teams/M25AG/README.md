# M25AG Lucky Red Packets

Source: [HKOI Online Judge — M25AG](https://judge.hkoi.org/task/M25AG) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · ICPC Mode (Teams).

## Problem

Distribute N one-dollar coins among M red packets (N even, 2M ≤ N ≤ 2×10⁹, M ≤ 10⁹), each packet receiving a positive integer amount summing to N. No amount may end in 1, 3, 4, 5, 7 or 9. Maximise the number of packets ending in a "lucky" digit 2, 6 or 8; output −1 if no valid distribution exists.

Samples: `8 4` → 4 (2+2+2+2); `24 5` → 5 (2, 6, 8, 6, 2).

## Answer

[solution.cpp](solution.cpp). Allowed amounts are even; a lucky amount with digit d is at least d (2, 6 or 8), and any other allowed amount ends in 0 and is at least 10. For exactly k lucky packets, the minimum total is V(k) = 10M − 8k + w(k), where w(k) fixes the digit sum modulo 10: starting from all 2s, a 6 costs +4 and an 8 costs +6, so for R = (N − 2k) mod 10 ∈ {0, 2, 4, 6, 8} the cheapest correction is w = 0, 12, 4, 6, 8 (R = 2 needs two 8s and R = 8 needs two 6s, so k ≥ 2 in those cases; k = 1 with R ∈ {2, 8} is impossible). The remaining slack is a multiple of 10 and can be added anywhere without changing last digits, so feasibility is exactly V(k) ≤ N. As k grows, R cycles 0 → 8 → 6 → 4 → 2 and V(k+1) − V(k) ∈ {0, −10, −20}: V is non-increasing, feasibility is monotone in k, and the optimum is therefore k = M whenever the all-lucky distribution is feasible — and if it is not, no smaller k is feasible either. The single exception is M = 1: when the one packet cannot be lucky (N ≡ 0 or 4 mod 10), a packet of N ending in 0 still works if N ≡ 0 (mod 10), giving answer 0; N ≡ 4 (mod 10) gives −1. Verified against a DP brute force for all even N ≤ 80 and M ≤ 6.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
