# M1532 Inverse Problem 10

Source: [HKOI Online Judge — M1532](https://judge.hkoi.org/task/M1532) · Standard I/O.

## Problem

Given N and M (a solution is guaranteed to exist), output at most M positive integers, one per line, whose sum is N and whose total number of 1-bits in binary is exactly M. Full marks for a subtask require using the smallest possible number of integers (a correct non-minimal answer scores 80%). (N, M ≤ 200,000. The statement's input section says "10 decimal integers" — a typo on the page; the input is the two integers N and M.)

## Answer

[solution.cpp](solution.cpp) — always uses the smallest possible number of integers. Let the answer have c integers and let s_k be how many of them have bit k set. Then Σ s_k 2^k = N, Σ s_k = M and 0 ≤ s_k ≤ c. Writing the addition with carries (s_k + c_k = bit_k(N) + 2c_{k+1}) gives Σ s_k = popcount(N) + Σ_{k≥1} c_k, so for each c the maximum achievable popcount sum S_max(c) is a carry DP (sliding-window maxima over the previous carry); every value between popcount(N) and S_max(c) is achievable, so c is feasible iff S_max(c) ≥ M, and the minimal c is found by binary search. Construction backtracks the DP, merges digits (s_k −= 2, s_{k+1} += 1, at the highest possible position — always legal while the digit sum exceeds M) until the digit sum is exactly M, then distributes each column's bits over the c integers, filling empty integers first.

Verified for all (N, M) with N ≤ 14: outputs are valid and use the brute-force-minimal number of integers (91 pairs). Also valid on 60 large random instances. The extreme case N = M = 200,000 (answer: 200,000 ones) takes about 1.5 s. Samples: 6 5 → 3, 1, 1, 1 (4 numbers, minimal); 16 4 → 6, 10; 65536 2 → 32768, 32768.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
