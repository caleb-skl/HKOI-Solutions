# M2241 Cutting String

Source: [HKOI Online Judge — M2241](https://judge.hkoi.org/task/M2241) · Function task (C++17 only): implement `long long maximum_sum(int N, int H, int M, std::string S)`, called exactly once per test case. No stdin/stdout in the solution. Time limit 1.000 s, memory 256 MB.

## Problem

For a string x of length L whose letters have values v₀, …, v_{L−1} (a = 1, …, z = 26), the value of x is the base-H number formed by those values, taken mod M:

value(x) = (H^{L−1}·v₀ + H^{L−2}·v₁ + … + H·v_{L−2} + v_{L−1}) mod M.

Given a string S of length N (1 ≤ N ≤ 10⁵), integers H (1 ≤ H ≤ 10⁹) and M (27 ≤ M ≤ 400), cut S into one or more contiguous substrings so that the sum of the values of the pieces is as large as possible, and return that maximum sum.

## Sample

`maximum_sum(4, 2, 27, "dabb")` returns 22: cut into "dab" and "b", where value("dab") = 2²×4 + 2¹×1 + 2⁰×2 = 20 and value("b") = 2.

## Answer

[solution.cpp](solution.cpp) — The decisive constraint is that M ≤ 400, so a piece's value has only M possible outcomes and the whole partition can be tracked by the hash of its last, still-open piece. Let f[h] be the maximum total of the values of the pieces already closed within the processed prefix, given that the open piece has hash h. Initially f[0] = 0 (the empty piece) and all other states are −∞. For each next character with value c there are two moves:

- **Extend** the open piece: h ↦ (h·H + c) mod M, total unchanged. When gcd(H, M) > 1 this map is not injective, so colliding states keep the maximum.
- **Close** the open piece and start a new one with this character: the total grows by the old hash h and the new piece's hash is c mod M. Since the resulting state does not depend on which piece was closed, the best close move uses the single scalar max_h (f[h] + h).

After the last character, close the final piece: the answer is max_h (f[h] + h). Each position costs O(M) (one pass for the extensions and the close maximum), giving O(N·M) ≤ 4×10⁷ operations and O(M) memory — comfortably fast, and correct for every H, including H = 1 (where a piece's value is its letter sum mod M) and H ≡ 0 (mod M) (where only the last letter of a piece matters).

Testing: the sample run returns 22. A brute force enumerating all 2^(n−1) partitions agrees on 5,000 randomised cases (n ≤ 16; M ∈ [27, 400]; H drawn from 1, small values, multiples of M, values above M, and uniform up to 10⁹), plus edge cases (N = 1, all-equal letters, H = 1 with a hand-computed answer). A worst-case instance (N = 10⁵, M = 400) runs in about 0.4 s on a throttled VM.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding tests) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
