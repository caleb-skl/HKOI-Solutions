# M1741 Fill in the Bag

Source: [HKOI Online Judge — M1741](https://judge.hkoi.org/task/M1741) · Standard I/O, 1.0 s, 256 MB.

## Problem

Alice puts items into a bag of capacity K kg. There are N kinds of item, kind i weighing w_i kg, with an unlimited supply of each. Count the ways to put items into the bag: she may put nothing, and the order in which items are put matters (putting a 1 kg item then a 2 kg item differs from the reverse). Output the count modulo 1e9+7. Constraints: 1 ≤ N ≤ 5×10^5, 1 ≤ K ≤ 10^9, 1 ≤ w_i ≤ 100.

Note: the statement never says explicitly that the total weight must be ≤ K rather than exactly K — the samples settle it: Sample 1 counts every sequence of total ≤ 3 including the empty one.

## Samples

```
3 3 / 1 2 3 -> 8
3 14 / 7 7 7 -> 13        (the three kinds are distinct despite equal weights)
5 1000000000 / 1 2 3 4 5 -> 995508087
```

## Answer

[solution.cpp](solution.cpp) — Let c[w] be the number of kinds of weight w and f[s] the number of sequences of total weight exactly s: f[0] = 1 and f[s] = Σ_w c[w]·f[s − w]; the answer is the prefix sum S_K = Σ_{s ≤ K} f[s]. For K ≤ 5×10^6 this is a direct DP. For larger K (up to 10^9), S satisfies an order-(W + 1) linear recurrence, where W is the largest relevant weight (≤ 100): S_s = S_{s−1} + Σ_w c[w]·(S_{s−w} − S_{s−w−1}), evaluated at s = K by Kitamasa's algorithm in O(W² log K) with initial values from the DP. Verified against all three samples (Sample 3 was additionally confirmed by an independent matrix-exponentiation computation), 300 random DP-vs-recurrence cross-checks, and 12 large-K checks against a separate implementation.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
