# M25DD Easy Decryption

Source: [HKOI Online Judge — M25DD](https://judge.hkoi.org/task/M25DD) · Function task (C++20) · Time limit 1.000 s · Memory limit 256 MB · ICPC Mode (Teams).

## Problem

An unknown permutation P of 0…N−1 (1 ≤ N ≤ 512) and an unknown boolean array X define the cipher C[i] = M[P[i]] ⊕ X[i]. Implement `recover(int N)`: you may call `encrypt(bool[] M)` at most 10 times and must then call `report(int[] P, bool[] X)` exactly once with the recovered P and X.

Worked example on the page: N=4, P = [2,0,1,3], X = [1,0,1,1] is recovered after two example encryptions.

## Answer

[solution.cpp](solution.cpp) uses exactly 10 calls, which always suffice:

1. Encrypt the all-zero message: the answer is X itself.
2. Nine further calls recover P in binary: in call k (k = 0…8), submit the message whose j-th bit is bit k of j. Then C[i] ⊕ X[i] = M[P[i]] is exactly bit k of P[i], so the nine answers spell out every P[i] (N ≤ 512 < 2⁹).

The filed code declares `encrypt` / `report` with `std::vector` types following the signatures printed in the statement and implements `recover`; the judge's template (offered on the page as a zip with the sample grader, not downloaded here) provides the matching definitions. The recovery logic was validated end-to-end against a mock grader implementing the statement's sample-grader specification: the worked example and 60 random instances (including N = 511 and 512) all recovered exactly within the 10-call limit.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
