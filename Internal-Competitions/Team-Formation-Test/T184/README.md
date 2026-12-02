# T184 Hackerland's Got Talent

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T184). Standard stdin/stdout task. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

You have N acts with qualities Q_1..Q_N and perform each exactly once over N rounds. Performing act x in round i−1 and act y in round i scores W_i · max(0, Q_y − Q_x), where W_i is the given weight of round i (weights are attached to rounds, not acts). Output the maximum total score and a permutation achieving it. Constraints: 2 ≤ N ≤ 60, 1 ≤ Q_i, W_i ≤ 1000. Subtasks include N = 3, N ≤ 10, N ≤ 18, W_i = 1, N ≤ 36, N ≤ 50 and the full N ≤ 60.

Research note: the first research pass on this task produced an entirely different, fabricated statement (invented base scores s_i, an added score b_i, and N ≤ 3000) whose samples contradicted themselves under brute force. A verbatim re-read established the statement above; all three real samples check out by hand: (Q = 1 10 100, W = 2 1) → 198 via 1 3 2; (Q = 6 9 3 1, W = 10 1 10) → 110; (Q = 6 9 3 1, W = 1 10 1) → 80.

## Answer — exact for N ≤ 20, heuristic beyond (documented limitation)

The filed program has two paths:

- **N ≤ 20: exact Held–Karp DP over subsets** — dp[mask][last] = best score of an ordering of the acts in mask ending with act `last`; transitions append an unused act at the next round, adding W·(quality gain)⁺. The achieving permutation is reconstructed by walking predecessors. This covers the N = 3, N ≤ 10 and N ≤ 18 subtasks exactly.
- **N > 20: simulated annealing** over permutations (swap and relocation moves with O(1) delta evaluation, several restarts seeded from sorted orders), keeping the best permutation found.

Why no exact polynomial algorithm is claimed: writing the score as a sum over quality levels t of the weighted low→high transitions of the threshold pattern {positions with Q ≥ t} gives a clean upper bound (each level maximised independently by a small DP), but the bound is not always attainable — the per-level optima can demand inconsistent positions for the same act (verified on counterexamples, e.g. Q = 5 6 4 2, W = 4 5 3: bound 22, true optimum 20). Interval/contiguity decompositions of the permutation were also tested and fail on counterexamples, so the archive does not pretend the large subtasks are solved exactly.

Validation: all three samples reproduce the exact maxima (198, 110, 80) with verified permutations; the DP path matches brute force on 60 randomised small cases (scores and permutations both checked); the annealing path matched the exact DP optimum on 12/12 randomised cases with N = 12..16. Nothing was submitted to the judge; solutions are written and tested locally only.
