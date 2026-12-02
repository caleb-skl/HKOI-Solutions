# PL17L — Let Me Count The Ways

Source: La Salle-Pui Ching P.C., Local Competitions (https://judge.hkoi.org/task/PL17L). Time limit 2.000 s, memory 256 MB. Standard input/output. (The problem statement is © La Salle-Pui Ching Programming Challenge.)

## Problem

A grid has two rows, of N and M cells (1 ≤ M ≤ N ≤ 10⁹), left-aligned. Fill it with the numbers 1..N+M, each once, so that entries strictly decrease to the right along each row and downwards along each column. Count the valid fillings modulo 1,000,000,007 (prime).

Samples: (5, 3) → 28; (2, 1) → 2; (4, 4) → 14; (10, 6) → 3640; (123456789, 23456890) → 484500998; (987654321, 896745320) → 0.

## Answer

`solution.cpp` (C++17). Reversing the values (x ↦ N+M+1−x) turns a valid filling into a standard Young tableau of the two-row shape (N, M), counted by the hook-length formula:

f = C(N+M, M) · (N−M+1) / (N+1) = (N−M+1) · Π_{i=2..M} (N+i) / M!

modulo p = 1,000,000,007. Two regimes:

- If N + M ≥ p: by Lucas's theorem C(N+M, M) ≡ 0 (mod p) — since M < p ≤ N+M < 2p and the low base-p digit of M exceeds that of N+M exactly because N < p — while N+1 is invertible mod p, so f ≡ 0. (Sample 6: N+M = 1,884,399,641 ≥ p → 0.)
- Otherwise all factors are < p; the numerator product and M! are evaluated directly with batched __int128 reduction, and one modular inverse finishes.

Caveat: in the second regime the cost is O(M); the worst case M ≈ 5×10⁸ (just under the modulus threshold) needs ~2×10⁹ modular multiplications — a few seconds on this shared VM, near the 2 s limit on judge hardware. Sample 5 (M ≈ 2.3×10⁷) runs in well under a second.

## Verification

All six samples reproduce, including 484500998 (verified computationally) and the Lucas zero case. Every (N, M) with N ≤ 12 checked against the exact hook-length value over the rationals: 0 mismatches.
