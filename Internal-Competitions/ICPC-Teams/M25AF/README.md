# M25AF To Sort, and Not to Sort

Source: [HKOI Online Judge — M25AF](https://judge.hkoi.org/task/M25AF) · Standard I/O · Time limit 2.000 s · Memory limit 256 MB · ICPC Mode (Teams).

## Problem

Two permutations A, B of 1…N are given (T test cases, ΣN ≤ 5000). One operation picks l ≤ r and sorts both A[l..r] and B[l..r] in non-decreasing order, simultaneously. Make A fully sorted while B is **not** sorted, in the minimum possible number of operations, and output the operations; output −1 if impossible.

Samples: five cases with answers 0 (A sorted, B not), 1 (operation `2 3`), 2 (operations `1 3`, `3 4`), −1, −1 (A = B = identity). Note: the printed explanation of sample case 3 gives a wrong final B (it claims `1 4 2 3`; the operations actually give `1 3 2 4`) — the output itself is valid and minimal; only the explanation's array is wrong.

## Answer

[solution.cpp](solution.cpp). The analysis rests on pair orders: an operation changes the relative order of a pair of values inside A (resp. B) only when the window covers both of their current positions, and then sets it to the correct order forever. So A ends sorted iff every initially A-inverted pair is covered at some point, and B ends unsorted iff some initially B-inverted pair is never covered. Consequences:

- Sorting a segment sorts a permutation iff the segment covers its misplaced range, and segment sorts never expand a misplaced range. So with [LA, RA], [LB, RB] the misplaced ranges of A and B, **one** operation suffices iff LB < LA or RB > RA (play [LA, RA]); zero iff A is sorted and B is not; and if B is sorted the task is impossible (sorts can never unsort B).
- If two operations are needed, the first can be taken as a prefix window [LA, r] or a suffix window [l, RA] of A's misplaced range (any other first window leaves both LA and RA misplaced in A and cannot set up the one-operation range condition), and the second is the canonical [LA₁, RA₁].
- If three are needed, the first can be taken as an adjacent window at an end of [LA, RA] ([LA, LA+1] or [RA−1, RA]; the filed solution also tries the length-3 end windows), after which the position is 2-solvable.
- Whenever a solution exists, one exists with at most 3 operations.

Every rule above was verified against exhaustive BFS over the full state space: all (A, B) pairs for N = 3 and N = 4 (612 cases, including minimality of the returned operation counts and validity of the emitted sequences) and 120 random pairs for N = 5, plus random N = 6 spot checks of the ≤ 3 claim.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
