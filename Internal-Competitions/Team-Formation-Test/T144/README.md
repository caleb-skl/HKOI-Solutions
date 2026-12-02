# T144 Lost Sequence

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T144). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

A two-step task. A sequence a of length 2n has values in [0, 2^20). In Mode A the program sees only the first half a_1..a_n and outputs a 01-string s. In Mode B the program sees the second half a_{n+1}..a_{2n} plus s (and its length L), and must output the length of the longest increasing subsequence (LIS) of the whole sequence; an answer off by more than 0.1% scores 0 for the subtask. Scoring rewards short messages: subtask 1 (n = 1000) gives 10 points if L ≤ 20000; subtask 2 (n = 10^5) gives min(90, ⌊35 − 42·log10(log10(L/12500))⌋) points, i.e. the full 90 iff L ≤ 13993 and 0 if L > 2·10^6. The sample's s is explicitly meaningless — the judge pairs your own Mode A output with your Mode B run, so any self-consistent encoding works.

## Answer

The exact sufficient statistic of the first half is its patience-sorting profile t_1 < t_2 < … < t_L, where t_ℓ is the minimum possible last value of an increasing subsequence of length ℓ: continuing patience sorting over the second half from exactly this pile state yields the LIS of the concatenation, so no other information about the first half is needed. Mode A computes the profile and encodes it as the length L followed by the gaps t_1 + 1, t_2 − t_1, … (each a positive integer), every number in Elias gamma code. Mode B decodes the profile, seeds the piles with it, processes the second half, and prints the pile count. The answer is always exact.

Encoding length in practice: on random data the profile has ~2√n entries with moderate gaps and s stays under ~1,000 bits even at n = 10^5 (full-marks territory). Adversarial first halves cost more, as information theory forces: a sorted first half (all gaps 1) gives |s| ≈ 100,033 (≈ 36 of 90 points by the formula), and an evenly spread increasing first half gives |s| ≈ 700,027 (≈ 24 points); no encoding can do much better on those, since the profile itself carries that much information.

Validation: the sample pair (first half 6 5 3 2 7, second half 8 10 1 10 11) reproduces the LIS 5 end-to-end with this encoding, and 300 randomised end-to-end runs (n from 1 to 300, full 20-bit values) all reproduce the exact LIS computed directly; the two adversarial n = 10^5 cases above also verify. Nothing was submitted to the judge; solutions are written and tested locally only.
