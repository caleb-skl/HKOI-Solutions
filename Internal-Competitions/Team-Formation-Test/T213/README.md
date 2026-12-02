# T213 Game Developer

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T213). Standard stdin/stdout task. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Stages 0..N (N ≤ 10^6) form a rooted tree via parents P_i < i. Assign the given multiset of values V_1..N (each ≤ 10^9) as R_1..N, a permutation of the multiset, so that R_{P_i} ≤ R_i for all i (with R_0 = 0). Output the lexicographically greatest such sequence; one always exists.

Samples: V = 6 7 8 9, P = 0 1 1 2 → `6 8 7 9`; V = 5 5 6 6, P = 0 0 1 1 → `5 6 6 5`.

## Answer

Greedy left to right, with feasibility tracked by a "slack" function. For a threshold t let slack(t) = #{unused values > t} − #{unassigned stages whose lower bound exceeds t}, where a stage's lower bound is the largest value assigned to an ancestor so far. An assignment exists iff slack(t) ≥ 0 for all t (the threshold/Hall condition for these nested constraints). Two observations make this maintainable in O(log N) per stage:

- All unassigned descendants of stage i have the same lower bound, namely R_{P_i}: their deepest assigned ancestor is exactly P_i, because everything strictly between them and P_i is unassigned.
- Assigning R_i = v therefore changes slack only on the interval [R_{P_i}, v), decreasing it by D_i + 1, where D_i is the number of descendants of i (its subtree size minus 1): the pool loses one value above every t < v, and the D_i descendants' bounds jump from R_{P_i} to v.

So R_i is the largest unused value v ≥ R_{P_i} such that min slack over [R_{P_i}, v) is at least D_i + 1. A lazy segment tree over the compressed values maintains slack (range add, first-position-below-threshold search), subtree sizes come from one reverse pass (parents have smaller indices), and a path-compressed DSU finds the largest still-available value not past the barrier. Total O(N log N); the N = 10^6 case runs in about 1.6 s on a throttled VM.

Validation: both official samples reproduce exactly; 700 randomised small cases (N ≤ 8) match a brute force over all permutations of the multiset; an N = 10^6 random instance's output was verified to be a permutation of V satisfying every parent constraint. Nothing was submitted to the judge; solutions are written and tested locally only.
