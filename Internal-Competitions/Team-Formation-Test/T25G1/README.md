# T25G1 Linear Zoo

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T25G1). Standard stdin/stdout task, special judge (any valid answer accepted); no template zip exists for this task.

## Problem

This archives **Variant B** of the page (see the variant note below): the "EGOI Zoo" record-recovery problem.

There are N display areas (1 ≤ N ≤ 200). A string T of length N records what is known: `S` snake, `L` lion, `P` parrot, `N` no animal, `?` unknown. M tourists (0 ≤ M ≤ 600) each report "in display area X_i there is NO animal of type Y_i" (Y_i ∈ {S, L, P}); all reports are true and all (X_i, Y_i) pairs are distinct. The zookeeper's records imply that with CS, CL, CP the numbers of snakes, lions and parrots, CS ≥ CL ≥ CP. Replace every `?` with one of S, L, P, N so that all fixed letters, all reports and the count ordering hold. A solution is guaranteed to exist; any valid string is accepted.

Samples: (N=1, T=`?`, report (1,S)) → `N`; (N=8, T=`SSSS?P??`, reports (6,S), (7,S), (8,S), (5,L)) → e.g. `SSSSNPLN`; (N=5, M=0, T=`P??L?`) → e.g. `PSSLL`.

**Variant note.** The judge page rotates statements for this group, and the two variants of T25G1 are entirely different problems. Variant A, seen on the first loads on 2026-11-30, is an array problem: given an array A (1 ≤ N, M ≤ 10^5, 1 ≤ A_i ≤ N), answer M range queries asking for the length of the longest "linear-zoo" subsequence of A[L_i..R_i]; its only sample (A = [1,2,3,4,5], queries [1,5], [2,4], [1,3]) gives 5, 3, 3. Variant A is only **partially observed**: the defining inequality of a "linear-zoo" subsequence was rendered as inline maths/images that text extraction dropped, and the constraints of its subtasks 5–6 could not be transcribed, so no solution for Variant A is archived. Variant B (above) appeared on all later loads, is fully transcribed and self-consistent, and is the variant archived here.

## Answer

Each position has an allowed letter set: the fixed letter if T_i ≠ `?`, otherwise {S, L, P, N} minus the types excluded by reports at that position (reports never exclude N). Only the final totals are ordered, so run a DP over positions: for each prefix and each pair (s, l) of snake/lion counts, keep a bitset of achievable parrot counts p. Placing S or L increments the corresponding index, placing P shifts the bitset left by 1, placing N copies it. All layers are kept (≈43 MB at N = 200) so that after choosing any reachable final state with s ≥ l ≥ p, a witness string is recovered by walking the layers backwards, at each step picking an allowed letter whose predecessor state is reachable. The DP has O(N^3) states with O(1) bitset work each, far inside the 1 s limit at N = 200.

Verified: all three samples produce valid strings (sample 1 gives exactly `N`; samples 2 and 3 give valid strings, not necessarily the printed ones, which the special judge accepts), and 300 randomised instances (random true string with CS ≥ CL ≥ CP, half its letters hidden, reports sampled from the true exclusions, N up to 200) all produce outputs passing an independent checker for fixed letters, reports and the count ordering.
