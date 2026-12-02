# T132 A Game with Laura

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T132). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Given a sequence a of n integers (5 ≤ n ≤ 1000, |a_i| ≤ 10^9) and a permutation p of {1, 2, 3, 4, 5}, find a subsequence of exactly five elements a_{k0}, …, a_{k4} whose values are ordered exactly as p prescribes: a_{ki} < a_{kj} if and only if p_i < p_j. Output any such subsequence (the five values in subsequence order), or −1 if none exists. Sample: a = 10 6 8 −9 25 4 3 7 20, p = 4 1 3 2 5 → 6 −9 4 3 7 (the filed solution outputs a different, equally valid subsequence).

Note: an earlier research pass mis-described this task as an end-removal game; the statement above is the verified one (the "game" framing in the title refers to Milo and Laura's subsequence-search game in the story).

## Answer

Pivot on the positions j2 and j4 of the rank-2 and rank-4 elements, with a[j2] < a[j4] and the positions in the same order as their pattern slots. The other three elements then have pairwise disjoint value ranges — rank 1 below a[j2], rank 3 strictly between a[j2] and a[j4], rank 5 above a[j4] — so given the pivots they are independent: placed in slot order, each is a single query "first position inside a window whose value lies in an interval", answered in O(log² n) by a merge sort tree over a. Trying all O(n²) pivot pairs yields the algorithm; if no pair admits all three placements, the answer is −1.

Validation: on the sample the solution produces a subsequence that satisfies the pattern, and on 400 randomised small instances (n ≤ 11, values with many ties, random permutations) its existence verdict matches exhaustive enumeration of all 5-subsets and every produced output validates against the pattern. Nothing was submitted to the judge; solutions are written and tested locally only.
