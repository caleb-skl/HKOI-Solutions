# S044 — Set Intersection

Source: HKOI Senior, Local Competitions (https://judge.hkoi.org/task/S044). Time limit 1.000 s, memory 256 MB. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Set A is a union of N intervals, set B a union of M intervals (endpoints up to 10⁹, up to 10⁵ intervals per side across all test cases). For each test case, output the intersection of A and B as a union of disjoint intervals in ascending order.

## Answer

`solution.cpp` (C++20). Merge each side's intervals into a disjoint union (integer-adjacent intervals merge, since the sets are sets of integers), then intersect the two unions with a two-pointer sweep.

**Sample discrepancy (documented judgement call).** The statement's sample outputs K = 2 ([4,5], [7,7]), but the intersection as defined — "the set of integers that are in both A and B", also confirmed by the statement's own worked example (A = [1,2] ∪ [3,5] ∪ [7,7], B = [4,8] → [4,5] ∪ [7,7]) — additionally contains [9,9], from [9,10] ∩ [7,9], giving K = 3. The sample output coincides with intersecting the lists index-by-index (A_i ∩ B_i), a rule the statement never defines and which is meaningless when N ≠ M (as in its own worked example); the stated bound K ≤ N + M also matches set intersection, not index-wise pairing (which would give K ≤ min(N, M)). The sample is therefore treated as a setter slip that missed the boundary point, and the defined set intersection is implemented.

## Verification

150 random multi-case inputs match an integer-set brute force under the defined semantics. The solver's output on the statement's sample input is the K = 3 result above, differing from the printed sample for the documented reason.
