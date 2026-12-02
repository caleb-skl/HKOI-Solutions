# J224 Digit Implant Strategy

Source: HKOI judge, Local Competitions — HKOI Junior (judge.hkoi.org/task/J224). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Given positive integers S and T as decimal strings of up to 10⁶ digits and a digit x (1–9), insert x into T at any one position (before, between or after the digits) to form T′, minimising |S − T′|. Output any optimal T′.

## Answer

Every T′ has length |T| + 1. If that is longer than |S|, every T′ exceeds S and the smallest insertion wins (x placed before the first larger digit of T, else appended); if shorter, every T′ is below S and the largest insertion wins (x before the first smaller digit, else appended). If the lengths are equal, the optimum is the largest insertion result ≤ S or the smallest ≥ S, whichever is closer. Insertion results are compared against S and each other with longest-common-prefix queries answered by double-mod rolling hashes over the virtual inserted strings (each substring hash is assembled from at most three pieces), giving an O(L log L) scan over all insertion positions; the two finalists' differences are compared by direct string subtraction.

Validation: all three samples reproduce, and 280 random cases (lengths up to 300) agree with brute-force minimisation over all insertion positions. Nothing was submitted to the judge; solutions are written and tested locally only.
