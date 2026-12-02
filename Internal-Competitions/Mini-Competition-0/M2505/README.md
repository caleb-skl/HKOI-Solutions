# M2505 Valentine Express

Source: [HKOI Online Judge — M2505](https://judge.hkoi.org/task/M2505) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · Mini Competition 0.

## Problem

Single i has personality A_i and ideal type B_i. For a query [L, R], the singles L..R board a train in station order X_i; when x boards, if a waiting y matches (A_x = B_y and A_y = B_x) both leave together, otherwise x waits on the train. Output how many remain on the train. N ≤ 6×10⁵, Q ≤ 2×10⁵. (The statement does not say which y leaves if several match — the count is unaffected, since all matching y share the same (A, B) pair.)

Sample: 7 singles, queries (1,1) (2,2) (2,3) (4,4) (4,5) (6,6) (1,7) → 1, 1, 0, 1, 0, 1, 3.

## Answer

[solution.cpp](solution.cpp). Types split into independent complementary classes {(a,b), (b,a)}: within a class, if β = #(a,b) waiting − #(b,a) waiting, every arrival moves β by ±1 and exactly |β| singles wait (one side is always empty); a self type (a,a) contributes the parity of its arrivals. Boarding order inside a class is irrelevant — β is a plain signed count over the interval, so X does not matter at all. Each query is Σ |signed class counts in [L,R]| + Σ parities, answered offline with Hilbert-order Mo's algorithm in O(1) per add/remove. Verified against direct train simulation on random cases; the sample reproduces.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
