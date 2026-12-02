# T194 Roulette

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T194). Standard stdin/stdout task with a special judge (any optimal starting cell is accepted). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem — and a statement/sample conflict

A roulette wheel has C cells in a circle, divided into N groups: group i occupies A_i consecutive cells, each showing value B_i (C = ΣA_i ≤ 2·10^9, N, Q ≤ 2·10^5). For each of Q dealers with integers LOW_j ≤ UP_j, you choose a starting cell; the ball then rolls clockwise by k cells for some k in [LOW_j, UP_j] chosen by the dealer, and the payoff is the value of the landing cell.

The **printed statement** says the dealer minimises your payoff and you maximise the worst case (maximin). **The samples contradict this.** In sample 1 (groups 2, 2, 4 with values 2, 3, 5), dealer 1 has k = 4 only: the printed answer starts at cell 5 and lands on a 2-cell, but starting at cell 1 lands on a 5-cell — so under maximin the printed answer is the worst, not the best. The samples are exactly consistent with the **opposite** goal: the dealer maximises the payoff and you minimise the largest payoff over the landing arc [start + LOW, start + UP] (mod C). Dealer 2 of sample 1 (k ∈ {11, 12, 13}) confirms it: the best achievable maximum over any 3 consecutive landing cells is 3, attained by the printed start 7. Sample 2 fits both goals. Following the archive policy used for T234, the sample-consistent version — **minimise the maximum** — is the one implemented, and the conflict is documented here rather than silently resolved.

## Answer

Fix a threshold v and call a cell "free" if its value is ≤ v. A start is good for a query iff the whole landing arc of length len = UP − LOW lies inside one circular run of free cells. Sweep v over the distinct B values in decreasing order, inserting groups as they become free and maintaining the circular free runs in an ordered map plus a multiset of run lengths (with care for the run wrapping across the 0/C boundary — a bug there was caught by brute force during validation). In a first pass, record for each stage the largest free run R; each query's answer stage is the smallest v whose R ≥ len, found by binary search. A second pass replays the sweep and, at each query's stage, takes a witness run's start g and outputs the starting cell s0 = (g − LOW) mod C (printed 1-based).

Validation: on sample 1 the program outputs starts 5, 6, 8 and on sample 2 starts 2000000000, 1000000001 — different from the printed answers, but each is verified to attain the optimal min-max value (as do the printed ones). 500 randomised small cases against brute force: every output attains the optimum. Nothing was submitted to the judge; solutions are written and tested locally only.
