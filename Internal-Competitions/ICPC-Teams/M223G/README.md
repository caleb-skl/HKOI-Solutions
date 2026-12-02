# M223G Gimmicks

Source: [HKOI Online Judge — M223G](https://judge.hkoi.org/task/M223G) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · ICPC Mode (Teams).

## Problem

For each of T test cases (1 ≤ T ≤ 10⁵), given N_i (0 ≤ N_i ≤ 10¹⁸), output the number of trailing zeros in the decimal representation of N_i!.

Sample: N = 0..10 give 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 2, and N = 62661309187496683 gives 15665327296874158.

## Answer

[solution.cpp](solution.cpp). The trailing zeros of N! are the exponent of 5 in N! (factors of 2 are always more plentiful), computed by Legendre's formula Σ_k ⌊N / 5^k⌋; the answer stays below 2.5×10¹⁷ and fits in 64 bits. Verified on the full sample (including the large case) and against exact factorials for N ≤ 30.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
