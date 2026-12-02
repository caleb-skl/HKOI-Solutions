# M2401 Amicable Numbers

Source: [HKOI Online Judge — M2401](https://judge.hkoi.org/task/M2401) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · Mini Competition 0.

## Problem

Given N and M (1 ≤ N, M ≤ 10¹⁸), print `LOVE` if they are amicable — different positive integers, each equal to the sum of the proper divisors of the other — and `SAD` otherwise.

Samples: `220 284` → LOVE; `66992 66928` → LOVE; `1314 1572` → SAD (a one-way near-miss: the proper divisors of 1314 sum to 1572, but those of 1572 sum to 2124).

## Answer

[solution.cpp](solution.cpp). σ(n) − n for both numbers, with σ computed from a full factorisation: deterministic Miller–Rabin for 64-bit integers plus Pollard's rho. Verified on known amicable pairs, perfect numbers (SAD with themselves), the near-miss sample, and random small values against trial division.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
