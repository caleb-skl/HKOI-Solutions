# M0431 Simulators

Source: [HKOI Online Judge — M0431](https://judge.hkoi.org/task/M0431) · Interactive, standard I/O · Time limit 2.000 s · Memory limit 64 MB.

## Problem

N programs (1 ≤ N ≤ 20,000), exactly M of them correct, with N/2 < M ≤ N — the correct ones are a strict majority, but which is unknown. A command `T B A` lets program B test program A: a correct B answers truthfully (T if A is correct, F if not); a buggy B answers arbitrarily. After at most 4N tests, issue `R` followed by the M correct program IDs. Scoring by test count: ≤ 2N tests 100%, ≤ 2.5N 80%, ≤ 3N 60%, ≤ 4N 20%.

Sample run: N=4, M=3 — four tests suffice to report `R 1 2 4`.

## Answer

[solution.cpp](solution.cpp). Phase 1 finds one correct program by Boyer–Moore-style group cancellation. Programs form same-type groups with representatives and weights; matching two groups with both test directions gives: (T,T) — same type (a mixed pair forces an F from its correct side), merge; (F,T) — the second representative is certainly buggy (if it were correct its T would be truthful, contradicting the first's F unless both are buggy — either way its group is buggy), discard its group; (T,F) — symmetric; (F,F) — the groups are not both correct, cancel the smaller weight from both. The invariant (correct weight − buggy weight) ≥ 2M − N ≥ 1 is preserved throughout, so the last surviving group is correct. Phase 2: the champion tests everyone else (truthful verdicts) and the M correct programs are reported. At most 3N − 3 tests — inside the 60% band worst case, typically better. Verified *exhaustively* against every adversary strategy for all N ≤ 7 and all correct sets (the harness branches on every free buggy answer), plus 60 larger random games; the reported set is always exactly the correct set within the test bound.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
