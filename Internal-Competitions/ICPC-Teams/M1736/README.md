# M1736 Palindromic Subsequences

Source: [HKOI Online Judge — M1736](https://judge.hkoi.org/task/M1736) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · ICPC Mode (Teams).

## Problem

For a string S of length up to 5000 over lowercase letters, count its palindromic subsequences — distinguished by index set, non-empty — split into odd-length and even-length counts, each modulo 1,000,000,007.

Samples: "baaba" → 10 5; three English-sentence strings → 449 94, 1716 375, 1571278 369975; 49 a's → 974740338 974740337 (i.e. 2⁴⁸ and 2⁴⁸ − 1).

## Answer

[solution.cpp](solution.cpp). Interval DP over (odd, even) counts: sets not using both ends follow inclusion–exclusion A[l][r] = A[l+1][r] + A[l][r−1] − A[l+1][r−1]; when S[l] = S[r] the sets using both ends are {l} + P + {r} for palindromic P inside (parity preserved, plus one even set for P empty), which exactly cancels the subtracted term, leaving A[l][r] = A[l+1][r] + A[l][r−1] + (0, 1). O(n²) time, O(n) memory over interval lengths. Verified on all five samples and 80 random small strings against subset enumeration.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
