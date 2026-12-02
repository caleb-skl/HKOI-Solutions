# S142 — Gene Mutation 2

Source: HKOI Senior, Local Competitions (https://judge.hkoi.org/task/S142). Time limit 2.000 s, memory 256 MB. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Genes 1..N sit on a circle in the given order. Breaking exactly two bonds splits the circle into two strands; each strand's genes may be rearranged arbitrarily before rejoining at the break points. Count the bond pairs for which the result can be the sorted circle. The page rotates subtask figures (one variant reaches N ≤ 200000, another N ≤ 5000); statement and samples are the same.

## Answer

`solution.cpp` (C++20). A break pair works iff each arc's value set is a cyclically consecutive block. Splitting by whether an arc's set is a line interval (max − min = length − 1) or a wrapping interval ([a..N] ∪ [1..b], whose complement is a line interval avoiding values 1 and N): with L = #{arcs with max − min = len − 1} and W = #{such arcs avoiding values 1 and N}, the answer is (L + W)/2. Both counts use one sweep: for a window [l, r], stored(l) = (max − min) + l equals r iff the window is good; the active l's split into segments of constant (max, min), each covering a consecutive range of stored values, and two Fenwick trees over segment starts/ends count segments covering r. W reuses the sweep on the two position segments between the positions of values 1 and N.

## Verification

Both judge samples give 7. 840 random permutations (N ≤ 8) match a brute-force check of all bond pairs against the cyclic-interval definition. N = 200000 runs in ~0.45 s.
