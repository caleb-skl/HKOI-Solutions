# T113 Stones Rearrangement

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T113). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Interactive. A hidden permutation π of 1..N is fixed. The program repeatedly outputs a permutation and reads back A, the number of inversions between the guess and π (the Kendall-tau distance: pairs ordered differently in the guess and in π). It must terminate when A = 0. Scoring is by test sets with guess budgets M: N = 5 or 10 → M = 10,000; N = 20 or 30 → M = 1,000; N = 50 → M = 600, 300 or 100 depending on the set; N = 100 → M = 100. Time limit 1 s, memory 32 MB.

Sample session (N = 4, π = 3 4 1 2): the guesses 1 2 3 4, 2 3 4 1, 3 4 2 1 receive A = 4, 3, 1, and 3 4 1 2 receives 0.

## Answer

For k = 1..N − 1, let g_k be the identity permutation with element k moved to the end. Moving k to the end changes only the pairs (k, y) with y > k, so d(g_k) = d0 + (N − k) − 2·b_k, where d0 is the inversion count of π and b_k = #{y > k : y comes before k in π}. Since b_N = 0, summing the equations and using Σ b_k = d0 eliminates the unknowns one by one: d0 = (Σ_k d(g_k) − N(N−1)/2) / (N − 3) for N > 3, after which every b_k = ((N − k) + d0 − d(g_k))/2. The permutation is then rebuilt exactly by inserting k = N, N − 1, …, 1 at position b_k among the already-placed larger elements (exactly b_k of them stand before k in π). The final guess is π itself, for a total of exactly N guesses — inside every set's budget, including N = 100 with M = 100. For N ≤ 3 a direct search over permutations is used (its budget is ample).

Validation: against a local mock judge answering exact Kendall-tau distances, the solver recovered 80 random hidden permutations (N = 4, 5, 10, 20, 50, 100) using at most N guesses each. Nothing was submitted to the judge; solutions are written and tested locally only.
