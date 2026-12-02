# T203 Entropy Maximizer

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T203). Standard stdin/stdout task with a special judge (any optimal sequence is accepted). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Given N ≤ 50 strings over {a, b} (each of length ≤ 50) and K ∈ {1, 2}, choose a nonempty subsequence of the strings, in any order, and concatenate them into T. The entropy of T is the sum of the (up to) K largest runs of consecutive a's in T. Output the maximum possible entropy and an achieving sequence (strings joined by '-').

Note: the judge page rotates. One variant defines entropy through a self-contradictory "minimum of i-th entropies" and has an inconsistent sample (it claims 6, the total number of a's, where the longest run is 3); the variant above — seen last, consistent with its worked example and all its samples — is the one solved here.

## Answer

Only four features of a string matter: its leading a-run (prefix), its trailing a-run (suffix), and its internal a-runs. Concatenation merges a suffix run with the next string's prefix run, and a string consisting only of a's merges with both neighbours — so all pure-a strings are best used as a single block in one gap, adding their total length to one (possibly merged) run. The top-K runs of any concatenation involve at most 2K non-pure strings (each merged run has two ends; each internal run belongs to one string), so enumerating all ordered tuples of up to 4 distinct non-pure strings, with the pure block inserted at each possible gap, and evaluating each candidate's run multiset from the precomputed features, covers every optimum. The all-pure concatenation is also considered; if no string contains an a, the answer is 0 with any single string.

Validation: all three samples of the consistent variant reproduce exactly, including the achieving sequences, and 500 randomised small cases (N ≤ 7, string length ≤ 6) match brute force over all ordered subsets — both the entropy values and the validity of the produced sequences. Nothing was submitted to the judge; solutions are written and tested locally only.
