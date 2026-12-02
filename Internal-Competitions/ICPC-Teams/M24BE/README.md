# M24BE Elegant Passes

Source: [HKOI Online Judge — M24BE](https://judge.hkoi.org/task/M24BE) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · ICPC Mode (Teams).

## Problem

There are M passing strategies among N classmates (1 ≤ N, M ≤ 2×10⁵). A type 1 strategy is a straight pass from U_i to V_i (a self-pass U_i = V_i is allowed). A type 2 strategy performs X_i given strategies in sequence (Σ X_i ≤ 2×10⁵; it never refers to itself directly, but may indirectly). A type 2 strategy has no starting point of its own: it starts where its first component starts and ends where its last component ends. It is invalid if it cannot be resolved into straight passes (in particular, an indirect self-reference can never be resolved), or if some component ends with a different classmate than the next component starts with. Type 1 strategies are always valid. Output the number of invalid strategies, then their indices in increasing order.

Samples: (N=4, M=6) strategies 1→2, 2→3, 3→4, [1,2,3], [4,6], 4→1 → 0 invalid. (N=4, M=5) 1→2, 2→3, [4,2], [1,2,5], 3→1 → strategy 3 invalid (strategy 4 resolves 1→1, so after it the ball is with classmate 1 but strategy 2 starts at 2) → `1 / 3`. (N=1, M=4) [2], [3], [1], 1→1 → the cycle 1→2→3→1 can never be resolved → `3 / 1 2 3`.

## Answer

[solution.cpp](solution.cpp) resolves every strategy once with a memoised iterative DFS over the reference graph: a type 2 strategy is valid iff all its components are valid and consecutive components join (end of one = start of the next); its start/end are its first component's start and its last component's end. Meeting a strategy that is still being resolved means a reference cycle — the strategy using it is invalid, and the failure propagates down the resolution stack, marking the whole cycle and everything depending on it. Total work O(M + Σ X_i). Verified on all three samples and against a naive recursive resolver on 300 random small cases.

Note: an earlier research pass transcribed this statement incorrectly (it gave type 2 strategies their own starting point X_i, read the input as starting with M alone, and garbled all three samples, making the samples look inconsistent). The statement above is from a focused re-read with character-level sample transcription; under it, rules and samples agree exactly.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
