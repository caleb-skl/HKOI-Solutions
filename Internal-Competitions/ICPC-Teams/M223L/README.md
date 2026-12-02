# M223L Lucky Pair

Source: [HKOI Online Judge — M223L](https://judge.hkoi.org/task/M223L) · Function task · Time limit 1.000 s · Memory limit 256 MB · ICPC Mode (Teams).

## Problem

A hidden array A of N integers (1 ≤ N ≤ 300, 1 ≤ A_i ≤ 10⁶) is accessible only through the oracle lucky(l, r) = gcd(A_l, …, A_r) for 0 ≤ l < r ≤ N − 1, which may be called at most 20 times. Implement answer(N) returning any pair (i, j), i < j, whose range gcd is 1 (a "lucky pair"). The statement's Implementation Details contain an indexing typo (1 ≤ i, j ≤ N against the 0-based definition and sample); the sample grader takes N followed by the array and reports the calls made and the gcd of the returned pair. Sample: A = [4, 1, 2, 3] → return {1, 2}.

## Answer

[solution.cpp](solution.cpp). One oracle call settles the task: let g = lucky(0, N − 1) be the gcd of the whole array. If g = 1, the pair (0, N − 1) is itself lucky. If g > 1, then g divides every A_i and therefore every subarray gcd, so no lucky pair exists at all — the statement never guarantees existence, and valid tests must have total gcd 1. The solution makes that single call and returns (0, N − 1). Validated against a mock grader built to the statement's sample-grader description on the sample array and 300 random arrays (plus structured cases), always using 1 of the 20 allowed calls.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
