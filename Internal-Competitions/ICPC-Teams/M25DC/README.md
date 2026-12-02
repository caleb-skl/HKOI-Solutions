# M25DC Almost Equal Subarray

Source: [HKOI Online Judge — M25DC](https://judge.hkoi.org/task/M25DC) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · ICPC Mode (Teams).

## Problem

Two arrays of length L are "almost equal" if corresponding elements differ by one constant C. Given A (N, Q ≤ 2×10⁵), each query gives S, T, L and asks whether the subarrays A[S..S+L−1] and A[T..T+L−1] are almost equal; answer `Yes` or `No` per query.

Sample: A = 1 2 3 4 6; queries (1,2,3) → Yes, (2,4,2) → No, (1,3,2) → Yes. (The statement's formal definition uses X[j] − Y[j] = C while its explanations compute Y − X; the sign is irrelevant since C is arbitrary.)

## Answer

[solution.cpp](solution.cpp). The two subarrays differ by a constant iff their internal difference sequences agree: with D[i] = A[i+1] − A[i], the query is equality of the substrings D[S..S+L−2] and D[T..T+L−2] (empty, hence Yes, when L = 1). Substring equality is answered in O(1) with double rolling hashes over D. Verified on the sample and 200 random arrays × 30 queries against direct comparison.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
