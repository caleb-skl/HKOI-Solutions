# PL19J — Just A $10 Note

Source: La Salle-Pui Ching P.C., Local Competitions (https://judge.hkoi.org/task/PL19J). Time limit 0.500 s, memory 256 MB. Standard input/output. (The problem statement is © La Salle-Pui Ching Programming Challenge.)

## Problem

N customers (1 ≤ N ≤ 50) each pay with a $10 note for a purchase of at most $10, so each needs change between $0 and $9. Coins come in $5, $2 and $1 only. Jane must decide in advance how many coins of each kind to carry, minimising the total number of coins, so that whatever the N change amounts turn out to be, she can form all of them exactly (the allocation is chosen after the amounts are known).

## Answer

`solution.cpp` (C++17) outputs ⌈7N/2⌉, achieved by carrying N coins of $5, ⌊3N/2⌋ coins of $2 (for odd N, (3N−1)/2) and N coins of $1 (for odd N, N+1).

How this was established. For a single change amount c, the feasibility of a coin vector A = (a5, a2, a1) for N copies has an exact interval characterisation: if x of the copies use a $5 coin (any x in [0, N] when c ≥ 5, else x = 0), the remaining value V = Nc − 5x is paid in $2/$1 coins, and the number of $2 coins can be any integer in an interval [0, Ymax(x)] (a sum of per-copy intervals), so feasibility reduces to an O(N) check. The binding demand vectors are the single-amount ones: in the LP relaxation, for any coin weights w ≥ 0 the adversary's best response puts all N customers on one amount (the worst-case value is N · max_c μ_c(w), where μ_c(w) is the cheapest representation of c under w), so no mixed vector is worse than the worst single amount. The minimum-total A was computed for every N ≤ 50 from the single-amount conditions alone — any A with a smaller total already fails some single amount, hence is genuinely infeasible — and the closed form above matches that computed table for all 50 values.

## Verification

Sample: N = 1 → 4. Exhaustive check for N ≤ 7: the stated coin vector forms **every** demand vector, and no vector with fewer coins does. Exact interval-based check of every two-amount demand vector for all N ≤ 50: 72,875 checks, 0 failures. 150 random full demand vectors for N ∈ {10, 20, 30, 40, 50} against a DP allocation check: 0 failures.
