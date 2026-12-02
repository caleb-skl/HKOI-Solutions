# NP2122 — 數列 (sequence)

Source: CSP-J/S & NOIP, Local Competitions (https://judge.hkoi.org/task/NP2122). Time limit 1.000 s, memory 512 MB. File I/O: read from sequence.in, write to sequence.out. (The problem statement is © China Computer Federation.)

## Problem

Given n ≤ 30, m ≤ 100, k ≤ n and weights v₀…v_m, consider all sequences a₁…a_n with each a_i ∈ [0, m]. The weight of a sequence is Π v_{a_i}. A sequence is legal if S = Σ 2^{a_i} has at most k ones in binary. Compute the total weight of all legal sequences modulo 998244353.

## Answer

`solution.cpp` (C++17). Process the bits of S from low to high with a DP over (used, carry, ones): at bit j choose c_j = #{i : a_i = j} (forced 0 for j > m). With the incoming carry, the bit of S at j is (c_j + carry) mod 2 and the outgoing carry is (c_j + carry) / 2. Choosing which of the remaining positions take value j contributes a factor C(rem, c_j) · v_j^{c_j}, so the DP accumulates exactly the multinomial-weighted sum over all count vectors. Bits are processed up to m + 10 so the final carry flushes to 0; the answer sums the states (used = n, carry = 0, ones ≤ k).

## Verification

The sample reproduces (40). Checked against brute-force enumeration of all sequences on 120 random small cases (n ≤ 7, m ≤ 3) — 0 mismatches. The maximal case (n = 30, m = 100, k = 30) runs in 0.02 s.
